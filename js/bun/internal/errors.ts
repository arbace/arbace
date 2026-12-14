// validateNumber below follows Node's lib/internal/validators.js, AbortError and the description of a received value
// lib/internal/errors.js (nodejs/node), whose notice follows (LICENSE.md, "Node.js").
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
// The layer's errors (doc/js/SPEC.md §17.2's JS10.4): Node's error codes as its documentation lists them (errors.md), each
// an error of the documented class with its code property; the argument checks Node's modules share. The rest
// is Arbace's own, written from Node's documented API.

export function describe(v: any): string {
  if (v === null) return "Received null";
  if (v === undefined) return "Received undefined";
  if (typeof v === "function") return "Received function " + (v.name || "<anonymous>");
  if (typeof v === "object") {
    const c = v.constructor;
    if (c && c.name) return "Received an instance of " + c.name;
    return "Received " + String(Object.prototype.toString.call(v));
  }
  let s = typeof v === "string" ? JSON.stringify(v).replace(/^"|"$/g, "'") : String(v);
  if (typeof v === "bigint") s += "n";
  if (s.length > 28) s = s.slice(0, 25) + "...";
  return "Received type " + typeof v + " (" + s + ")";
}

export function nodeError(Ctor: any, code: string, message: string): any {
  const e = new Ctor(message);
  Object.defineProperty(e, "code", { value: code, writable: true, enumerable: true, configurable: true });
  return e;
}

export function argType(name: string, expected: string, v: any): any {
  const what = name.endsWith(" argument") ? "The " + name : name.includes(".") ? name : 'The "' + name + '" argument';
  const head = name.includes(".") ? 'The "' + name + '" property' : what;
  return nodeError(TypeError, "ERR_INVALID_ARG_TYPE", head + " must be " + expected + ". " + describe(v));
}

export function argValue(name: string, v: any, reason = "is invalid"): any {
  let s: string;
  try { s = typeof v === "string" ? "'" + v + "'" : typeof v === "object" && v !== null ? JSON.stringify(v) : String(v); } catch { s = String(v); }
  return nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The argument '" + name + "' " + reason + ". Received " + s);
}

export function outOfRange(name: string, range: string, v: any): any {
  let s = String(v);
  if (typeof v === "number" && Number.isInteger(v) && Math.abs(v) > 2 ** 32) {
    s = String(v).replace(/(\d)(?=(\d{3})+$)/g, "$1_");
  } else if (typeof v === "bigint") s += "n";
  return nodeError(RangeError, "ERR_OUT_OF_RANGE", 'The value of "' + name + '" is out of range. It must be ' + range + ". Received " + s);
}

export function validateString(v: any, name: string): void {
  if (typeof v !== "string") throw argType(name, "of type string", v);
}

export function validateFunction(v: any, name: string): void {
  if (typeof v !== "function") throw argType(name, "of type function", v);
}

export function validateObject(v: any, name: string): void {
  if (v === null || typeof v !== "object" || Array.isArray(v)) throw argType(name, "of type object", v);
}

export function validateNumber(v: any, name: string, min?: number, max?: number): void {
  if (typeof v !== "number") throw argType(name, "of type number", v);
  if ((min != null && v < min) || (max != null && v > max) || ((min != null || max != null) && Number.isNaN(v))) {
    throw outOfRange(name, (min != null ? ">= " + min : "") + (min != null && max != null ? " && " : "") + (max != null ? "<= " + max : ""), v);
  }
}

export function validateInteger(v: any, name: string, min = Number.MIN_SAFE_INTEGER, max = Number.MAX_SAFE_INTEGER): void {
  if (typeof v !== "number") throw argType(name, "of type number", v);
  if (!Number.isInteger(v)) throw outOfRange(name, "an integer", v);
  if (v < min || v > max) throw outOfRange(name, ">= " + min + " && <= " + max, v);
}

export function validateBoolean(v: any, name: string): void {
  if (typeof v !== "boolean") throw argType(name, "of type boolean", v);
}

// nextTick is process.nextTick (JS10.3's: its queue runs before the promise jobs); a microtask when there is no process.
export function nextTick(fn: Function, ...args: any[]): void {
  const p = (globalThis as any).process;
  if (p && typeof p.nextTick === "function") {
    p.nextTick(fn, ...args);
    return;
  }
  Promise.resolve().then(() => fn(...args));
}

export class AbortError extends Error {
  code: string;
  constructor(message = "The operation was aborted", options?: any) {
    super(message, options);
    this.code = "ABORT_ERR";
    this.name = "AbortError";
    if (options !== undefined && options !== null && "cause" in options) this.cause = options.cause;
  }
}

// Bun's synthetic allocation limit (bun:internal-for-testing's setSyntheticAllocationLimitForTesting): an allocation of more
// than the limit's bytes fails as Bun's allocator fails, a RangeError "Out of memory"; the limit unset, none fails
const kSyntheticLimit = Symbol.for("arbace.syntheticAllocationLimit");
export function getSyntheticLimit(): number {
  const v = (globalThis as any)[kSyntheticLimit];
  if (typeof v === "number") return v;
  // BUN_FEATURE_FLAG_SYNTHETIC_MEMORY_LIMIT, Bun's test flag, sets it from the environment
  const e = Number((globalThis as any).process?.env?.BUN_FEATURE_FLAG_SYNTHETIC_MEMORY_LIMIT);
  return e > 0 ? e : 2 ** 32 - 1;
}
export function setSyntheticLimit(n: number): void {
  Object.defineProperty(globalThis, kSyntheticLimit, { value: n, writable: true, configurable: true, enumerable: false });
}
export function checkAllocation(bytes: number): void {
  if (bytes > getSyntheticLimit()) throw new RangeError("Out of memory");
}
