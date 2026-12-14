// the checks of throws, rejects, doesNotThrow, ifError and match below (getActual, checkError, expectsError, expectsNoError,
// ifError) follow Node's lib/assert.js (nodejs/node), whose notice follows (LICENSE.md, "Node.js").
/*
 * Copyright Joyent, Inc. and other Node contributors.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a
 * copy of this software and associated documentation files (the
 * "Software"), to deal in the Software without restriction, including
 * without limitation the rights to use, copy, modify, merge, publish,
 * distribute, sublicense, and/or sell copies of the Software, and to permit
 * persons to whom the Software is furnished to do so, subject to the
 * following conditions:
 *
 * The above copyright notice and this permission notice shall be included
 * in all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
 * OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN
 * NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
 * DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
 * OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
 * USE OR OTHER DEALINGS IN THE SOFTWARE.
 */
// node:assert (doc/js/SPEC.md §17.2's JS10.4) as Node's documentation states it (assert.md): assert and ok, equal,
// notEqual, strictEqual, notStrictEqual, deepEqual, notDeepEqual, deepStrictEqual, notDeepStrictEqual,
// partialDeepStrictEqual, throws, doesNotThrow, rejects, doesNotReject, match, doesNotMatch, ifError, fail; AssertionError
// (code ERR_ASSERTION, actual, expected, operator, generatedMessage); assert.strict, whose equal and deepEqual are the
// strict ones. The generated messages take Node's documented heads ("Expected values to be strictly equal:") with the values
// as util.inspect shows them, a line diff ("+ actual - expected") when they span lines; the source text of a failing
// assert.ok's argument is not read (its inspected value stands in). AssertionError and the diff are Arbace's
// own, from the documentation.
import { inspect } from "arbace:layer/internal/inspect";
import { deepEqual as compareDeep } from "arbace:layer/internal/compare";
import { argType, nodeError } from "arbace:layer/internal/errors";

const opts = { depth: 1000, compact: false, sorted: true, customInspect: false, getters: true, breakLength: Infinity };

function show(v: any): string {
  return inspect(v, opts);
}

// colors as Node's assertion error takes them: on when stderr is a terminal or FORCE_COLOR asks, never under NO_COLOR
function hasColors(): boolean {
  const env: any = (globalThis as any).process?.env ?? {};
  if (env.FORCE_COLOR !== undefined && env.FORCE_COLOR !== "" && env.FORCE_COLOR !== "0" && env.FORCE_COLOR !== "false") return true;
  if (env.NO_COLOR !== undefined && env.NO_COLOR !== "") return false;
  if (env.FORCE_COLOR === "0" || env.FORCE_COLOR === "false") return false;
  return !!(globalThis as any).process?.stderr?.isTTY;
}
const GREEN = "\x1b[32m", RED = "\x1b[31m", WHITE = "\x1b[39m";

// the edit script between two line lists: [op, line] forward, op 0 kept, 1 only in `a` (actual: "+"), 2 only in `b` (expected:
// "-"); null when the lists are too long to diff. A kept line is one that is equal or differs by a trailing comma only
// (commaDisparity), the way Node compares the lines of inspected objects. Each changed run lists its "+" lines before its "-".
function lineDiff(a: string[], b: string[], commaDisparity = false): [number, string][] | null {
  const same = (x: string, y: string) => x === y || (commaDisparity && (x + "," === y || x === y + ","));
  let lo = 0;
  while (lo < a.length && lo < b.length && same(a[lo], b[lo])) lo++;
  let ha = a.length, hb = b.length;
  while (ha > lo && hb > lo && same(a[ha - 1], b[hb - 1])) {
    ha--;
    hb--;
  }
  const n = ha - lo, m = hb - lo;
  if (n * m > 4_000_000 || n + m > 20000) return null;
  const w = m + 1;
  const dp = new Uint32Array((n + 1) * w);
  for (let i = n - 1; i >= 0; i--) {
    for (let j = m - 1; j >= 0; j--) {
      dp[i * w + j] = same(a[lo + i], b[lo + j]) ? dp[(i + 1) * w + j + 1] + 1 : Math.max(dp[(i + 1) * w + j], dp[i * w + j + 1]);
    }
  }
  const out: [number, string][] = [];
  for (let i = 0; i < lo; i++) out.push([0, a[i]]);
  let i = 0, j = 0, ins: string[] = [], del: string[] = [];
  const flush = () => {
    for (const x of ins) out.push([1, x]);
    for (const x of del) out.push([2, x]);
    ins = [];
    del = [];
  };
  while (i < n || j < m) {
    if (i < n && j < m && same(a[lo + i], b[lo + j])) {
      flush();
      out.push([0, a[lo + i]]);
      i++;
      j++;
    } else if (i < n && (j === m || dp[(i + 1) * w + j] >= dp[i * w + j + 1])) {
      ins.push(a[lo + i]);
      i++;
    } else {
      del.push(b[lo + j]);
      j++;
    }
  }
  flush();
  for (let k = ha; k < a.length; k++) out.push([0, a[k]]);
  return out;
}

// the diff as Node prints it: a kept run longer than Node's window (five lines kept, then "...", then the line before the next
// change) collapsed; `skipped` says one was
function printDiff(ops: [number, string][], colors: boolean): { message: string; skipped: boolean } {
  const lines: string[] = [];
  let skipped = false;
  let i = 0;
  const put = (op: number, v: string) => {
    if (op === 0) lines.push("  " + v);
    else if (op === 1) lines.push(colors ? GREEN + "+ " + v + WHITE : "+ " + v);
    else lines.push(colors ? RED + "- " + v + WHITE : "- " + v);
  };
  while (i < ops.length) {
    if (ops[i][0] !== 0) {
      put(ops[i][0], ops[i][1]);
      i++;
      continue;
    }
    let j = i;
    while (j < ops.length && ops[j][0] === 0) j++;
    const run = j - i;
    if (run >= 8) {
      for (let k = i; k < i + 5; k++) put(0, ops[k][1]);
      lines.push(colors ? "\x1b[34m...\x1b[39m" : "...");
      put(0, ops[j - 1][1]);
      skipped = true;
    } else for (let k = i; k < j; k++) put(0, ops[k][1]);
    i = j;
  }
  return { message: lines.join("\n"), skipped };
}

// the bounded preview of two values too long to diff: the first lines of each, the rest left out
function preview(a: string[], b: string[], colors: boolean): string {
  const lines: string[] = [];
  for (const l of a.slice(0, 20)) lines.push(colors ? GREEN + "+ " + l + WHITE : "+ " + l);
  if (a.length > 20) lines.push("...");
  for (const l of b.slice(0, 20)) lines.push(colors ? RED + "- " + l + WHITE : "- " + l);
  if (b.length > 20) lines.push("...");
  return lines.join("\n");
}

// the character diff of two single-line strings, every UTF-16 code unit in the color of its change
function charDiff(a: string, b: string): string {
  const ops = lineDiff(a.split(""), b.split(""));
  if (ops === null) return GREEN + a + WHITE + "\n" + RED + b + WHITE;
  let out = "";
  for (const [op, c] of ops) out += (op === 1 ? GREEN : op === 2 ? RED : WHITE) + c + WHITE;
  return out;
}

const heads: any = {
  deepStrictEqual: "Expected values to be strictly deep-equal:",
  strictEqual: "Expected values to be strictly equal:",
  partialDeepStrictEqual: "Expected values to be partially and strictly deep-equal:",
  deepEqual: "Expected values to be loosely deep-equal:",
  notDeepStrictEqual: 'Expected "actual" not to be strictly deep-equal to:',
  notStrictEqual: 'Expected "actual" to be strictly unequal to:',
  notDeepEqual: 'Expected "actual" not to be loosely deep-equal to:',
};

function generated(actual: any, expected: any, operator: string): string {
  const a = show(actual), e = show(expected);
  const head = heads[operator];
  if (operator === "strictEqual" || operator === "deepStrictEqual" || operator === "partialDeepStrictEqual") {
    const colors = hasColors();
    const prim = (v: any) => typeof v !== "object" || v === null;
    if (!a.includes("\n") && !e.includes("\n") && prim(actual) && prim(expected)) {
      if (operator === "strictEqual" && a === e) return "Values have same structure but are not reference-equal:\n\n" + a + "\n";
      const len = a.length + e.length - (typeof actual === "string" ? 2 : 0) - (typeof expected === "string" ? 2 : 0);
      if (colors && typeof actual === "string" && typeof expected === "string" && len > 12) {
        return head + "\n" + GREEN + "actual" + WHITE + " " + RED + "expected" + WHITE + "\n\n" + charDiff(a, e) + "\n";
      }
      return head + "\n\n" + a + " !== " + e + "\n";
    }
    if (a === e) return "Values have same structure but are not reference-equal:\n\n" + a + "\n";
    const as = a.split("\n"), es = e.split("\n");
    const ops = lineDiff(as, es, actual !== null && typeof actual === "object");
    const header = colors ? GREEN + "+ actual" + WHITE + " " + RED + "- expected" + WHITE : "+ actual - expected";
    if (ops === null) return head + "\n" + header + "\n\n" + preview(as, es, colors) + "\n";
    const { message, skipped } = printDiff(ops, colors);
    return head + "\n" + header + (skipped ? "\n... Skipped lines" : "") + "\n\n" + message + "\n";
  }
  if (operator === "deepEqual") return head + "\n\n" + a + "\n\nshould loosely deep-equal\n\n" + e;
  if (head) {
    if (a.includes("\n")) return head + "\n\n" + a + "\n";
    return head + " " + a;
  }
  if (operator === "==") return a + " == " + e;
  if (operator === "!=") return a + " != " + e;
  return a + " " + operator + " " + e;
}

export class AssertionError extends Error {
  actual: any;
  expected: any;
  operator: any;
  generatedMessage: boolean;
  code: string;
  constructor(options: any) {
    if (options === null || typeof options !== "object") throw argType("options", "of type object", options);
    const { message, actual, expected, operator } = options;
    const gen = message === undefined || message === null;
    super(gen ? generated(actual, expected, operator) : String(message));
    this.generatedMessage = gen;
    this.code = "ERR_ASSERTION";
    this.actual = actual;
    this.expected = expected;
    this.operator = operator;
    Object.defineProperty(this, "name", { value: "AssertionError", enumerable: false, writable: true, configurable: true });
  }
  toString(): string {
    return this.name + " [" + this.code + "]: " + this.message;
  }
}

function fail_(actual: any, expected: any, message: any, operator: string, _fn: any): never {
  if (message instanceof Error) throw message;
  throw new AssertionError({ actual, expected, message, operator, stackStartFn: _fn });
}

function okImpl(fn: any, argc: number, value: any, message: any): void {
  if (argc === 0) {
    throw new AssertionError({ message: "No value argument passed to `assert.ok()`", actual: undefined, expected: true, operator: "==" });
  }
  if (!value) {
    if (message instanceof Error) throw message;
    const e = new AssertionError({
      actual: value, expected: true, operator: "==",
      message: message ?? "The expression evaluated to a falsy value:\n\n  assert.ok(" + show(value) + ")\n",
    });
    e.generatedMessage = message === undefined;
    throw e;
  }
  void fn;
}

export function ok(...args: any[]): void {
  okImpl(ok, args.length, args[0], args[1]);
}

export function equal(actual: any, expected: any, message?: any): void {
  if (arguments.length < 2) throw argType("actual", "", undefined);
  if (!(actual == expected || (Number.isNaN(actual) && Number.isNaN(expected)))) fail_(actual, expected, message, "==", equal);
}
export function notEqual(actual: any, expected: any, message?: any): void {
  if (actual == expected || (Number.isNaN(actual) && Number.isNaN(expected))) fail_(actual, expected, message, "!=", notEqual);
}
export function strictEqual(actual: any, expected: any, message?: any): void {
  if (!Object.is(actual, expected)) fail_(actual, expected, message, "strictEqual", strictEqual);
}
export function notStrictEqual(actual: any, expected: any, message?: any): void {
  if (Object.is(actual, expected)) fail_(actual, expected, message, "notStrictEqual", notStrictEqual);
}
export function deepEqual(actual: any, expected: any, message?: any): void {
  if (!deepEq(actual, expected, false)) fail_(actual, expected, message, "deepEqual", deepEqual);
}
export function notDeepEqual(actual: any, expected: any, message?: any): void {
  if (deepEq(actual, expected, false)) fail_(actual, expected, message, "notDeepEqual", notDeepEqual);
}
export function deepStrictEqual(actual: any, expected: any, message?: any): void {
  if (!deepEq(actual, expected, true)) fail_(actual, expected, message, "deepStrictEqual", deepStrictEqual);
}
export function notDeepStrictEqual(actual: any, expected: any, message?: any): void {
  if (deepEq(actual, expected, true)) fail_(actual, expected, message, "notDeepStrictEqual", notDeepStrictEqual);
}

function deepEq(a: any, b: any, strict: boolean): boolean {
  return compareDeep(a, b, strict);
}

// partialDeepStrictEqual: every property of expected in actual, strictly deep-equal; arrays and sets as subsets in order.
// `open` holds the (actual, expected) pairs being compared: reaching one again is a cycle that agrees so far.
function partial(a: any, e: any, open: Map<any, Set<any>> = new Map()): boolean {
  if (e === null || typeof e !== "object") return Object.is(a, e);
  if (a === null || typeof a !== "object") return false;
  if (a === e) return true;
  const seen = open.get(a);
  if (seen !== undefined && seen.has(e)) return true;
  if (seen === undefined) open.set(a, new Set([e]));
  else seen.add(e);
  try {
    return partialIn(a, e, open);
  } finally {
    const s = open.get(a)!;
    s.delete(e);
    if (s.size === 0) open.delete(a);
  }
}
function partialIn(a: any, e: any, open: Map<any, Set<any>>): boolean {
  if (Object.getPrototypeOf(a) !== Object.getPrototypeOf(e)) return false;
  if (Array.isArray(e)) {
    let i = 0;
    for (const x of e) {
      while (i < a.length && !partial(a[i], x, open)) i++;
      if (i >= a.length) return false;
      i++;
    }
    return true;
  }
  if (e instanceof Map) {
    for (const [k, v] of e) if (!a.has(k) || !partial(a.get(k), v, open)) return false;
    return true;
  }
  if (e instanceof Set) {
    for (const v of e) if (!a.has(v) && ![...a].some((x: any) => partial(x, v, open))) return false;
    return true;
  }
  if (e instanceof Date || e instanceof RegExp || ArrayBuffer.isView(e) || e instanceof ArrayBuffer || e instanceof SharedArrayBuffer || e instanceof Error) {
    if (!compareDeep(a, e, true)) return false;
    if (!(e instanceof Error)) return true;
  }
  for (const k of Reflect.ownKeys(e)) {
    if (!Object.prototype.propertyIsEnumerable.call(e, k)) continue;
    if (!(k in a) || !partial(a[k], e[k], open)) return false;
  }
  return true;
}
export function partialDeepStrictEqual(actual: any, expected: any, message?: any): void {
  if (!partial(actual, expected)) fail_(actual, expected, message, "partialDeepStrictEqual", partialDeepStrictEqual);
}

export function fail(message?: any): never {
  if (arguments.length >= 2) {
    const [a, e, m, op] = arguments as any;
    fail_(a, e, m ?? show(a) + " " + (op ?? "!=") + " " + show(e), op ?? "!=", fail);
  }
  if (message instanceof Error) throw message;
  const e = new AssertionError({ message: message ?? "Failed", operator: "fail" });
  e.generatedMessage = message === undefined;
  throw e;
}

export function match(s: any, re: any, message?: any): void {
  if (!(re instanceof RegExp)) throw argType("regexp", "an instance of RegExp", re);
  if (typeof s !== "string" || !re.test(s)) {
    if (message instanceof Error) throw message;
    const gen = message === undefined;
    const msg = gen
      ? typeof s !== "string"
        ? 'The "string" argument must be of type string. Received type ' + typeof s + " (" + show(s) + ")"
        : "The input did not match the regular expression " + show(re) + ". Input:\n\n" + show(s) + "\n"
      : message;
    const e = new AssertionError({ actual: s, expected: re, message: msg, operator: "match" });
    e.generatedMessage = gen;
    throw e;
  }
}
export function doesNotMatch(s: any, re: any, message?: any): void {
  if (!(re instanceof RegExp)) throw argType("regexp", "an instance of RegExp", re);
  if (typeof s !== "string" || re.test(s)) {
    if (message instanceof Error) throw message;
    const gen = message === undefined;
    const msg = gen
      ? typeof s !== "string"
        ? 'The "string" argument must be of type string. Received type ' + typeof s + " (" + show(s) + ")"
        : "The input was expected to not match the regular expression " + show(re) + ". Input:\n\n" + show(s) + "\n"
      : message;
    const e = new AssertionError({ actual: s, expected: re, message: msg, operator: "doesNotMatch" });
    e.generatedMessage = gen;
    throw e;
  }
}

export function ifError(err: any): void {
  if (err === null || err === undefined) return;
  let m = "ifError got unwanted exception: ";
  m += typeof err === "object" && typeof err.message === "string" ? (err.message.length === 0 && err.constructor ? err.constructor.name : err.message) : show(err);
  const e: any = new AssertionError({ actual: err, expected: null, operator: "ifError", message: m });
  e.generatedMessage = false;
  throw e;
}

const NO_EXCEPTION = Symbol("no exception");

function getActual(fn: any): any {
  if (typeof fn !== "function") throw argType("fn", "of type function", fn);
  try {
    fn();
  } catch (e) {
    return e;
  }
  return NO_EXCEPTION;
}

async function waitActual(p: any): Promise<any> {
  let promise: any;
  if (typeof p === "function") {
    promise = p();
    if (!promise || typeof promise.then !== "function") {
      throw argType("promiseFn", "", promise);
    }
  } else if (p && typeof p.then === "function" && typeof p.catch === "function") promise = p;
  else throw argType("promiseFn", "of type function or an instance of Promise", p);
  try {
    await promise;
  } catch (e) {
    return e;
  }
  return NO_EXCEPTION;
}

function expectedName(error: any): string {
  return typeof error === "function" && error.name ? " (" + error.name + ")" : "";
}

function checkError(actual: any, expected: any, message: any, fn: string): void {
  if (expected === undefined) return;
  if (expected instanceof RegExp) {
    const s = String(actual);
    if (expected.test(s)) return;
    if (message instanceof Error) throw message;
    const e = new AssertionError({
      actual, expected, operator: fn,
      message: message ?? "The input did not match the regular expression " + show(expected) + ". Input:\n\n" + show(s) + "\n",
    });
    e.generatedMessage = message === undefined;
    throw e;
  }
  if (typeof expected === "function") {
    if (expected.prototype !== undefined && actual instanceof expected) return;
    if (Error.isPrototypeOf(expected) || expected === Error) {
      if (message instanceof Error) throw message;
      const e = new AssertionError({
        actual, expected, operator: fn,
        message: message ?? "The error is expected to be an instance of \"" + expected.name + "\". Received \"" + (actual?.constructor?.name ?? typeof actual) + "\"\n\nError message:\n\n" + (actual?.message ?? show(actual)),
      });
      e.generatedMessage = message === undefined;
      throw e;
    }
    const r = expected.call({}, actual);
    if (r !== true) {
      if (message instanceof Error) throw message;
      const e = new AssertionError({
        actual, expected, operator: fn,
        message: message ?? "The " + (expected.name ? '"' + expected.name + '" validation function' : "validation function") + " is expected to return \"true\". Received " + show(r) + "\n\nCaught error:\n\n" + show(actual),
      });
      e.generatedMessage = message === undefined;
      throw e;
    }
    return;
  }
  if (typeof expected === "object" && expected !== null) {
    if (typeof actual !== "object" || actual === null) {
      const e = new AssertionError({ actual, expected, operator: "deepStrictEqual", message });
      throw e;
    }
    const keys = Object.keys(expected);
    if (expected instanceof Error) keys.push("name", "message");
    else if (keys.length === 0) throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The argument 'error' may not be an empty object. Received {}");
    for (const k of keys) {
      const ev = expected[k], av = actual[k];
      if (typeof av === "string" && ev instanceof RegExp && ev.test(av)) continue;
      if (!(k in actual) || !compareDeep(av, ev, true)) {
        if (message instanceof Error) throw message;
        const a: any = {}, x: any = {};
        for (const kk of keys) {
          if (kk in actual) a[kk] = actual[kk];
          x[kk] = expected[kk];
        }
        const e = new AssertionError({ actual: a, expected: x, operator: "deepStrictEqual", message });
        e.actual = actual;
        e.expected = expected;
        e.operator = fn;
        throw e;
      }
    }
    return;
  }
  throw argType("expected", "of type function or an instance of Error, RegExp, or Object", expected);
}

function expectsError(fn: string, actual: any, error: any, message: any): void {
  if (typeof error === "string") {
    if (message !== undefined) throw argType("error", "of type function or an instance of Error, RegExp, or Object", error);
    if (typeof actual === "object" && actual !== null && actual.message === error) {
      throw nodeError(TypeError, "ERR_AMBIGUOUS_ARGUMENT", 'The "error/message" argument is ambiguous. The error message "' + error + '" is identical to the message.');
    }
    message = error;
    error = undefined;
  }
  if (actual === NO_EXCEPTION) {
    let details = "";
    if (error && error.name) details += " (" + error.name + ")";
    details += message ? ": " + message : ".";
    const what = fn === "rejects" ? "rejection" : "exception";
    const e = new AssertionError({ actual: undefined, expected: error, operator: fn, message: "Missing expected " + what + details });
    e.generatedMessage = !message;
    throw e;
  }
  checkError(actual, error, message, fn);
}

function expectsNoError(fn: string, actual: any, error: any, message: any): void {
  if (actual === NO_EXCEPTION) return;
  if (typeof error === "string") {
    message = error;
    error = undefined;
  }
  if (!error || (typeof error === "function" && actual instanceof error) || (error instanceof RegExp && error.test(String(actual)))) {
    const details = message ? ": " + message : ".";
    const what = fn === "doesNotReject" ? "rejection" : "exception";
    const e = new AssertionError({
      actual, expected: error, operator: fn,
      message: "Got unwanted " + what + details + "\nActual message: \"" + (actual && actual.message) + "\"",
    });
    e.generatedMessage = !message;
    throw e;
  }
  throw actual;
}

export function throws(fn: any, error?: any, message?: any): void {
  expectsError("throws", getActual(fn), error, message);
}
export async function rejects(p: any, error?: any, message?: any): Promise<void> {
  expectsError("rejects", await waitActual(p), error, message);
}
export function doesNotThrow(fn: any, error?: any, message?: any): void {
  expectsNoError("doesNotThrow", getActual(fn), error, message);
}
export async function doesNotReject(p: any, error?: any, message?: any): Promise<void> {
  expectsNoError("doesNotReject", await waitActual(p), error, message);
}

export class CallTracker {
  constructor() {
    throw nodeError(Error, "ERR_METHOD_NOT_IMPLEMENTED", "The CallTracker method is not implemented (deprecated in Node, not in Arbace's Bun layer)");
  }
}

function makeAssert(strict: boolean): any {
  const a: any = function assert(...args: any[]) {
    okImpl(a, args.length, args[0], args[1]);
  };
  Object.assign(a, {
    ok, fail, equal: strict ? strictEqual : equal, notEqual: strict ? notStrictEqual : notEqual, strictEqual, notStrictEqual,
    deepEqual: strict ? deepStrictEqual : deepEqual, notDeepEqual: strict ? notDeepStrictEqual : notDeepEqual,
    deepStrictEqual, notDeepStrictEqual, partialDeepStrictEqual, throws, doesNotThrow, rejects, doesNotReject, match,
    doesNotMatch, ifError, AssertionError, CallTracker,
  });
  return a;
}

const assert = makeAssert(false);
export const strict = makeAssert(true);
strict.strict = strict;
assert.strict = strict;
export default assert;
