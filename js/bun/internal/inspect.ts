// the column grouping of long arrays below (groupArrayElements), the stack's marks (markCwd, markNodeModules), the colours, the class
// and constructor labels, the property lines, the prototypes' entries, formatWithOptions and the width of a character are derived from
// Node's lib/internal/util/inspect.js (nodejs/node), whose notice follows (LICENSE.md, "Node.js").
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
// util.inspect and util.format (doc/js/SPEC.md §17.2's JS10.4) as Node's util documentation states them (util.md:
// util.inspect's options depth, colors, showHidden, breakLength, compact, sorted, maxArrayLength, maxStringLength,
// getters, numericSeparator; util.inspect.custom; util.format's %s %d %i %f %j %o %O %c %%): the walk is Arbace's own but for the functions named above.
// A value's text follows Node's documented shapes ("{ a: 1 }", "[ 1, 2 ]", "Map(1) { 'a' => 1 }", "[Function: f]",
// "<ref *1>" and "[Circular *1]"); the layout is the one-line-or-one-entry-a-line rule (breakLength 80, compact 3), and, for
// arrays of more than six entries, Node's column grouping (groupArrayElements below, after lib/internal/util/inspect.js of
// nodejs/node; its notice is the one this file starts with).
import un from "arbace:native/util";
import { validateObject, kValidateObjectAllowArray } from "arbace:layer/internal/validators";

export const custom = Symbol.for("nodejs.util.inspect.custom");

export const defaultOptions: any = {
  showHidden: false, depth: 2, colors: false, customInspect: true, showProxy: false, maxArrayLength: 100,
  maxStringLength: 10000, breakLength: 80, compact: 3, sorted: false, getters: false, numericSeparator: false,
};

const styles: any = {
  special: "cyan", number: "yellow", bigint: "yellow", boolean: "yellow", undefined: "grey", null: "bold",
  string: "green", symbol: "green", date: "magenta", regexp: "red", module: "underline",
};
// Node's inspect.colors: the codes of the styles, the colors and their backgrounds, the aliases (grey, blackBright, faint, ...)
// accessors that Object.keys does not list
const colorCodes: any = Object.create(null);
{
  const base: [string, number, number][] = [
    ["reset", 0, 0], ["bold", 1, 22], ["dim", 2, 22], ["italic", 3, 23], ["underline", 4, 24], ["blink", 5, 25], ["inverse", 7, 27],
    ["hidden", 8, 28], ["strikethrough", 9, 29], ["doubleunderline", 21, 24],
  ];
  for (const [k, a, b] of base) colorCodes[k] = [a, b];
  const names = ["black", "red", "green", "yellow", "blue", "magenta", "cyan", "white"];
  names.forEach((c, i) => (colorCodes[c] = [30 + i, 39]));
  names.forEach((c, i) => (colorCodes["bg" + c[0].toUpperCase() + c.slice(1)] = [40 + i, 49]));
  colorCodes.framed = [51, 54];
  colorCodes.overlined = [53, 55];
  colorCodes.gray = [90, 39];
  names.slice(1).forEach((c, i) => (colorCodes[c + "Bright"] = [91 + i, 39]));
  colorCodes.bgGray = [100, 49];
  names.slice(1).forEach((c, i) => (colorCodes["bg" + c[0].toUpperCase() + c.slice(1) + "Bright"] = [101 + i, 49]));
  const alias = (to: string, from: string) =>
    Object.defineProperty(colorCodes, from, {
      get() { return this[to]; },
      set(v: any) { this[to] = v; },
      configurable: true, enumerable: false,
    });
  alias("gray", "grey"); alias("gray", "blackBright"); alias("bgGray", "bgGrey"); alias("bgGray", "bgBlackBright");
  alias("dim", "faint"); alias("strikethrough", "crossedout"); alias("strikethrough", "strikeThrough"); alias("strikethrough", "crossedOut");
  alias("hidden", "conceal"); alias("inverse", "swapColors"); alias("inverse", "swapcolors"); alias("doubleunderline", "doubleUnderline");
}

function stylize(ctx: any, s: string, kind: string): string {
  if (!ctx.colors) return s;
  const c = colorCodes[styles[kind]];
  return c ? "\x1b[" + c[0] + "m" + s + "\x1b[" + c[1] + "m" : s;
}

const strEscapes: any = { "\n": "\\n", "\t": "\\t", "\r": "\\r", "\b": "\\b", "\f": "\\f", "\v": "\\v", "\\": "\\\\" };

export function quote(s: string): string {
  let q = "'";
  if (s.includes("'")) {
    if (!s.includes('"')) q = '"';
    else if (!s.includes("`") && !s.includes("${")) q = "`";
  }
  let out = "";
  for (let i = 0; i < s.length; i++) {
    const c = s[i];
    const code = s.charCodeAt(i);
    if (c === q) out += "\\" + c;
    else if (strEscapes[c]) out += strEscapes[c];
    else if (code < 32 || (code >= 127 && code <= 159)) out += "\\x" + code.toString(16).toUpperCase().padStart(2, "0");
    else if (code >= 0xd800 && code <= 0xdfff) {
      const next = s.charCodeAt(i + 1);
      if (code <= 0xdbff && next >= 0xdc00 && next <= 0xdfff) {
        out += c + s[i + 1];
        i++;
      } else out += "\\u" + code.toString(16).padStart(4, "0");
    } else out += c;
  }
  return q + out + q;
}

function isIdent(k: string): boolean {
  return /^[a-zA-Z_][a-zA-Z_0-9]*$/.test(k);
}

function keyText(ctx: any, k: any): string {
  if (typeof k === "symbol") return stylize(ctx, symText(k), "symbol");
  if (k === "__proto__") return "['__proto__']";
  if (isIdent(k)) return k;
  return stylize(ctx, quote(k), "string");
}

// a symbol's text with the escapes a string's has (a newline as \\n)
function symText(k: symbol): string {
  return k.toString().replace(/[\x00-\x1f\x7f\\]/g, (c) => strEscapes[c] ?? "\\x" + c.charCodeAt(0).toString(16).toUpperCase().padStart(2, "0"));
}

function sepStr(s: string): string {
  const [i, f] = s.split(".");
  const g = (x: string) => x.replace(/\B(?=(\d{3})+(?!\d))/g, "_");
  return f !== undefined ? g(i) + "." + f.replace(/(\d{3})(?=\d)/g, "$1_") : g(i);
}

// a Number's text with its digits in groups of three, as Node's numericSeparator (an exponent form or a non-finite value as it is)
function sep(n: number): string {
  const s = String(n);
  if (!Number.isFinite(n) || s.includes("e")) return s;
  return (n < 0 || Object.is(n, -0) ? "-" : "") + sepStr(s.replace("-", ""));
}

function prim(ctx: any, v: any): string {
  switch (typeof v) {
    case "string": {
      let s = v;
      let more = "";
      if (s.length > ctx.maxStringLength) {
        more = "... " + (s.length - ctx.maxStringLength) + " more character" + (s.length - ctx.maxStringLength > 1 ? "s" : "");
        s = s.slice(0, ctx.maxStringLength);
      }
      // a long string with newlines is split after each, joined by " +" and the indentation (Node's formatPrimitive)
      if (ctx.compact !== true && s.length > 16 && s.length > ctx.breakLength - ctx.indent.length - 4) {
        const parts = s.split(/(?<=\n)/);
        if (parts.length > 1) return parts.map((x) => stylize(ctx, quote(x), "string")).join(" +\n" + " ".repeat(ctx.indent.length + 2)) + more;
      }
      return stylize(ctx, quote(s), "string") + more;
    }
    case "number":
      return stylize(ctx, Object.is(v, -0) ? "-0" : ctx.numericSeparator ? sep(v) : String(v), "number");
    case "bigint":
      return stylize(ctx, (ctx.numericSeparator ? (v < 0n ? "-" : "") + sepStr(String(v < 0n ? -v : v)) : String(v)) + "n", "bigint");
    case "boolean":
      return stylize(ctx, String(v), "boolean");
    case "undefined":
      return stylize(ctx, "undefined", "undefined");
    case "symbol":
      return stylize(ctx, v.toString(), "symbol");
  }
  return stylize(ctx, "null", "null");
}

function ctorName(o: any): string | null {
  let p = o;
  while (p !== null) {
    const d = Object.getOwnPropertyDescriptor(p, "constructor");
    if (d && typeof d.value === "function" && typeof d.value.name === "string" && d.value.name !== "") {
      let inst = false;
      try {
        inst = o instanceof d.value;
      } catch {}
      if (inst) return d.value.name;
    }
    p = Object.getPrototypeOf(p);
  }
  return null;
}

// Node's getConstructorName beyond ctorName: an object with no constructor of its class in its chain is named by its kind and
// what its prototype is, "Object <[Object: null prototype] {}>" (a prototype chain of objects of a kind, "Object <Foo>"; deeper
// than the depth option, "Object <Complex prototype>"); null when the chain ends in null at once
function ctorLabel(ctx: any, o: any, depth: number): string | null {
  const name = ctorName(o);
  if (name !== null) return name;
  const firstProto = Object.getPrototypeOf(o);
  if (firstProto === null) return null;
  const res = typeof o === "function" ? "Function" : Array.isArray(o) ? "Array" : kindOf(o);
  if (depth > ctx.depth) return res + " <Complex prototype>";
  const protoConstr = ctorLabel(ctx, firstProto, depth + 1);
  if (protoConstr === null) {
    return res + " <" + inspect(firstProto, { colors: ctx.colors, showHidden: ctx.showHidden, breakLength: ctx.breakLength, compact: ctx.compact, customInspect: false, depth: -1 }) + ">";
  }
  return res + " <" + protoConstr + ">";
}

// Node's check that a function's source is a class: it starts with "class" and ends with "}", and what is before the first "{"
// holds no "(" or, once comments are stripped, is a class head (whitespace first: a method named class is no class)
function isClassSource(src: string): boolean {
  if (!(src.startsWith("class") && src.endsWith("}"))) return false;
  const slice = src.slice(5, -1);
  const bracket = slice.indexOf("{");
  if (bracket === -1) return false;
  return !slice.slice(0, bracket).includes("(") || /^(\s+[^(]*?)\s*{/.exec(slice.replace(/(\/\/.*?\n)|(\/\*(.|\n)*?\*\/)/g, "")) !== null;
}

function fnBase(f: any): string {
  let src = "";
  try {
    src = Function.prototype.toString.call(f);
  } catch {}
  const name = f.name === undefined ? "" : f.name;
  if (isClassSource(src)) {
    // Node's getClassBase: the own name, the constructor beyond Function and the tag in brackets, then what it extends
    const hasName = Object.prototype.hasOwnProperty.call(f, "name");
    const cctor = ctorName(f);
    let ctag: any;
    try {
      ctag = f[Symbol.toStringTag];
    } catch {}
    if (typeof ctag !== "string" || (ctag !== "" && Object.prototype.propertyIsEnumerable.call(f, Symbol.toStringTag))) ctag = "";
    let s = "[class " + ((hasName && f.name) || "(anonymous)");
    if (cctor !== "Function" && cctor !== null) s += " [" + cctor + "]";
    if (ctag !== "" && cctor !== ctag) s += " [" + ctag + "]";
    if (cctor !== null) {
      const sup = Object.getPrototypeOf(f);
      if (sup && sup.name) s += " extends " + sup.name;
    } else s += " extends [null prototype]";
    return s + "]";
  }
  // the kind is the function's own (its source), not what its prototype says; the constructor and tag follow as Node's getFunctionBase
  let kind = "Function";
  if (fnIsGenerator(src)) kind = "Generator" + kind;
  if (fnIsAsync(src)) kind = "Async" + kind;
  const ctor = ctorName(f);
  let base = "[" + kind;
  if (ctor === null) base += " (null prototype)";
  base += name === "" ? " (anonymous)" : ": " + name;
  base += "]";
  if (ctor !== kind && ctor !== null) base += " " + ctor;
  let tag: any;
  try {
    tag = f[Symbol.toStringTag];
  } catch {}
  if (typeof tag === "string" && tag !== "" && ctor !== tag) base += " [" + tag + "]";
  return base;
}

export function fnIsAsync(src: string): boolean {
  return /^async[\s*]/.test(src);
}

export function fnIsGenerator(src: string): boolean {
  return /^(async\s+)?function\s*\*/.test(src) || /^(async\s*)?\*/.test(src);
}

// an object with [[ErrorData]], whatever its prototype (Error.isError)
function isErr(v: any): boolean {
  // Node's isError: [[ErrorData]], or an instance of Error (an object that never called Error)
  if (v instanceof Error) return true;
  return (Error as any).isError(v);
}

// an object's own enumerable keys, strings then symbols (Node's getKeys without showHidden)
function shownKeys(o: any): any[] {
  return Object.keys(o).concat(Object.getOwnPropertySymbols(o).filter((s) => Object.prototype.propertyIsEnumerable.call(o, s)));
}

function errText(e: any, nullProto = false): string {
  let stack = typeof e.stack === "string" && e.stack ? e.stack : "";
  // JSC makes the stack's header when the stack is first read, from the error as it is then: no prototype, no name, "Error"
  if (stack && nullProto && e.name == null) stack = stack.replace(/^[A-Za-z_$][\w$]*Error(?=: |\n|$)/, "Error");
  const name = e.name != null ? String(e.name) : "Error";
  const msg = e.message ?? "";
  let head = msg ? String(name) + ": " + msg : String(name);
  if (stack && nullProto) {
    // Node's improveStack for an error without a constructor: "[Error: null prototype]" (and its toStringTag) names it
    let tag: any;
    try {
      tag = e[Symbol.toStringTag];
    } catch {}
    if (typeof tag !== "string" || (tag !== "" && Object.prototype.propertyIsEnumerable.call(e, Symbol.toStringTag))) tag = "";
    const m = /^([A-Z][a-z_ A-Z0-9[\]()-]+)(?::|\n\s+at)/.exec(stack) || /^([a-z_A-Z0-9-]*Error)$/.exec(stack);
    const fallback = (m && m[1]) || "";
    const len = fallback.length;
    const label = fallback || "Error";
    const prefix = "[" + label + ": null prototype]" + (tag !== "" && label !== tag ? " [" + tag + "]" : "");
    if (name !== prefix) {
      if (prefix.includes(name)) stack = len === 0 ? prefix + ": " + stack : prefix + stack.slice(len);
      else stack = prefix + " [" + name + "]" + stack.slice(len);
    }
  }
  if (stack) return stack.includes("\n    at") ? stack : "[" + stack + "]";
  return "[" + head + "]";
}

// Node's colored stack (formatError with colors): a frame of a core module grayed, a node_modules package underlined and the
// working directory (and its file: URL form) grayed; the header and the extra properties as they are
function colorStack(ctx: any, stack: string): string {
  const at = stack.indexOf("\n    at");
  if (at === -1) return stack;
  let cwd: string | undefined;
  try {
    cwd = (globalThis as any).process.cwd();
  } catch {}
  const markNodeModules = (line: string): string => {
    let temp = "";
    let pos = 0;
    const re = /[/\\]node_modules[/\\]([^/\\]+)/g;
    for (let m = re.exec(line); m !== null; m = re.exec(line)) {
      temp += line.slice(pos, m.index + 14);
      temp += stylize(ctx, m[1], "module");
      pos = m.index + m[0].length;
    }
    return pos !== 0 ? temp + line.slice(pos) : line;
  };
  const markCwd = (line: string, dir: string): string => {
    let cwdStartPos = line.indexOf(dir);
    if (cwdStartPos === -1) return line;
    let cwdLength = dir.length;
    if (line.slice(cwdStartPos - 7, cwdStartPos) === "file://") {
      cwdLength += 7;
      cwdStartPos -= 7;
    }
    const start = line[cwdStartPos - 1] === "(" ? cwdStartPos - 1 : cwdStartPos;
    const end = start !== cwdStartPos && line.endsWith(")") ? -1 : line.length;
    const endPos = cwdStartPos + cwdLength + 1;
    let temp = line.slice(0, start) + stylize(ctx, line.slice(start, endPos), "undefined") + line.slice(endPos, end);
    if (end === -1) temp += stylize(ctx, ")", "undefined");
    return temp;
  };
  const out: string[] = [];
  for (let line of stack.slice(at + 1).split("\n")) {
    if (/^ {4}at (?:[^/\\(]+ \(|)node:(.+):\d+:\d+\)?$/.test(line)) {
      out.push(stylize(ctx, line, "undefined"));
      continue;
    }
    line = markNodeModules(line);
    if (cwd !== undefined) {
      const m = markCwd(line, cwd);
      line = m !== line ? m : markCwd(line, "file://" + encodeURI(cwd));
    }
    out.push(line);
  }
  return stack.slice(0, at + 1) + out.join("\n");
}

// an error's own cause and errors, which are not enumerable and shown as [cause] and [errors] all the same
function errorHidden(e: any): string[] {
  const out: string[] = [];
  for (const k of ["cause", "errors"]) {
    const d = Object.getOwnPropertyDescriptor(e, k);
    if (d !== undefined && !d.enumerable) out.push(k);
  }
  return out;
}

// the built-in kind of an object by its internal slots, whatever its prototype (an object whose prototype is null has no
// @@toStringTag to tell: Node's isRegExp, isDate, isMap, ... of util.types)
const taTagGetter: (this: any) => any = Object.getOwnPropertyDescriptor(Object.getPrototypeOf(Uint8Array.prototype), Symbol.toStringTag)!.get!;
const abLenGetter = Object.getOwnPropertyDescriptor(ArrayBuffer.prototype, "byteLength")!.get!;
const sabLenGetter = Object.getOwnPropertyDescriptor(SharedArrayBuffer.prototype, "byteLength")!.get!;
const reSourceGetter = Object.getOwnPropertyDescriptor(RegExp.prototype, "source")!.get!;
const taLenGetter = Object.getOwnPropertyDescriptor(Object.getPrototypeOf(Uint8Array.prototype), "length")!.get!;
const mapSizeGetter = Object.getOwnPropertyDescriptor(Map.prototype, "size")!.get!;
const setSizeGetter = Object.getOwnPropertyDescriptor(Set.prototype, "size")!.get!;
const reFlagGetters: [string, string][] = ["hasIndices", "global", "ignoreCase", "multiline", "dotAll", "unicode", "unicodeSets", "sticky"].map((n, i) => [n, "dgimsuvy"[i]]);
function reText(o: any): string {
  let flags = "";
  for (const [n, c] of reFlagGetters) if (Object.getOwnPropertyDescriptor(RegExp.prototype, n)!.get!.call(o)) flags += c;
  return "/" + reSourceGetter.call(o) + "/" + flags;
}
function brandOf(o: any): string | null {
  const probe = (f: () => unknown): boolean => {
    try {
      f();
      return true;
    } catch {
      return false;
    }
  };
  const ta = taTagGetter.call(o);
  if (typeof ta === "string") return ta;
  if (probe(() => abLenGetter.call(o))) return "ArrayBuffer";
  if (probe(() => sabLenGetter.call(o))) return "SharedArrayBuffer";
  if (ArrayBuffer.isView(o)) return "DataView";
  if (probe(() => reSourceGetter.call(o)) && o !== RegExp.prototype) return "RegExp";
  if (probe(() => Date.prototype.getTime.call(o))) return "Date";
  if (probe(() => Map.prototype.has.call(o, 0))) return "Map";
  if (probe(() => Set.prototype.has.call(o, 0))) return "Set";
  if (probe(() => WeakMap.prototype.has.call(o, {}))) return "WeakMap";
  if (probe(() => WeakSet.prototype.has.call(o, {}))) return "WeakSet";
  if (un.promiseState(o) !== undefined) return "Promise";
  return null;
}
function kindOf(o: any): string {
  const t = Object.prototype.toString.call(o).slice(8, -1);
  if (t !== "Object") return t;
  return brandOf(o) ?? t;
}

function typedName(v: any): string | null {
  const t = kindOf(v);
  return /Array$/.test(t) && ArrayBuffer.isView(v) && t !== "DataView" ? t : null;
}

export function inspect(v: any, opts?: any): string {
  const ctx: any = Object.assign({}, defaultOptions);
  if (typeof opts === "boolean") ctx.showHidden = opts;
  else if (opts) for (const k of Object.keys(opts)) if (opts[k] !== undefined || k === "depth") ctx[k] = opts[k];
  if (arguments.length > 2 && arguments[2] !== undefined) ctx.depth = arguments[2];
  if (arguments.length > 3 && arguments[3] !== undefined) ctx.colors = arguments[3];
  if (ctx.depth === null) ctx.depth = Infinity;
  // null is no limit (Node's maxArrayLength and maxStringLength)
  if (ctx.maxArrayLength === null) ctx.maxArrayLength = Infinity;
  if (ctx.maxStringLength === null) ctx.maxStringLength = Infinity;
  ctx.seen = [];
  ctx.circular = new Map();
  ctx.indent = "";
  ctx.level = 0;
  return fmt(ctx, v, 0, true);
}
inspect.custom = custom;
// Node's accessor: the setter validates and merges into the one object every inspect reads
Object.defineProperty(inspect, "defaultOptions", {
  get() { return defaultOptions; },
  set(options: any) {
    validateObject(options, "options");
    Object.assign(defaultOptions, options);
  },
  enumerable: true, configurable: true,
});
inspect.styles = styles;
inspect.colors = colorCodes;

function fmt(ctx: any, v: any, depth: number, top = false): string {
  if (v === null || (typeof v !== "object" && typeof v !== "function")) return prim(ctx, v);
  // a proxy is shown as its target (no trap runs), or as Proxy [ target, handler ] with showProxy
  const receiver = v;
  for (let px = un.proxyDetails(v); px !== undefined; px = un.proxyDetails(v)) {
    if (px[0] === null) return stylize(ctx, "<Revoked Proxy>", "special");
    if (ctx.showProxy) {
      if (depth > ctx.depth) return stylize(ctx, "Proxy [Array]", "special");
      ctx.indent += "  ";
      const items = [fmt(ctx, px[0], depth + 1), fmt(ctx, px[1], depth + 1)];
      ctx.indent = ctx.indent.slice(2);
      return reduce(ctx, "Proxy [", items, "]", (ctx.nest ?? 0) + 1);
    }
    v = px[0];
    if (v === null || (typeof v !== "object" && typeof v !== "function")) return prim(ctx, v);
  }
  if (ctx.customInspect) {
    let f: any;
    try {
      f = v[custom];
    } catch {}
    let isProto = false;
    try {
      isProto = v.constructor !== undefined && v.constructor !== null && v.constructor.prototype === v;
    } catch {}
    if (typeof f === "function" && f !== inspect && !isProto) {
      let opts = Object.assign({}, ctx, { stylize: (s: string, k: string) => stylize(ctx, s, k) });
      delete opts.seen;
      delete opts.circular;
      let cross = false;
      try {
        cross = !(receiver instanceof Object);
      } catch {}
      if (cross) {
        // an object of another realm gets none of this realm's objects (Node's getUserOptions): a null-prototype record of
        // the plain options and a stylize that passes a string alone
        const plain: any = { stylize: undefined, showHidden: ctx.showHidden, depth: ctx.depth, colors: ctx.colors, customInspect: ctx.customInspect,
          showProxy: ctx.showProxy, maxArrayLength: ctx.maxArrayLength, maxStringLength: ctx.maxStringLength, breakLength: ctx.breakLength,
          compact: ctx.compact, sorted: ctx.sorted, getters: ctx.getters, numericSeparator: ctx.numericSeparator };
        Object.setPrototypeOf(plain, null);
        for (const key of Object.keys(plain)) {
          if ((typeof plain[key] === "object" || typeof plain[key] === "function") && plain[key] !== null) delete plain[key];
        }
        plain.stylize = Object.setPrototypeOf((value: any, flavour: string) => {
          let stylized: any;
          try {
            stylized = `${stylize(ctx, value, flavour)}`;
          } catch {}
          return typeof stylized === "string" ? stylized : value;
        }, null);
        opts = plain;
      }
      const r = f.call(receiver, ctx.depth - depth, opts, inspect);
      if (r !== v && r !== receiver) return typeof r === "string" ? r.split("\n").join("\n" + ctx.indent) : fmt(ctx, r, depth);
    }
  }
  if (ctx.seen.includes(v)) {
    let n = ctx.circular.get(v);
    if (n === undefined) {
      n = ctx.circular.size + 1;
      ctx.circular.set(v, n);
    }
    return stylize(ctx, "[Circular *" + n + "]", "special");
  }
  const s = fmtObject(ctx, v, depth);
  const n = ctx.circular.get(v);
  if (n !== undefined) return "<ref *" + n + "> " + s;
  return s;
}

function entriesOf(ctx: any, o: any, skip: (k: any) => boolean, depth: number, arrayLike: boolean): string[] {
  // an array or typed array: the keys that are not indices come from the engine, without a walk of the elements
  const named = arrayLike ? un.nonIndexKeys(o) : undefined;
  if (named !== undefined) {
    const ks = (Array.isArray(o) && ctx.showHidden ? ["length"] : []).concat(named).filter((k) => !skip(k) && (ctx.showHidden || Object.prototype.propertyIsEnumerable.call(o, k)));
    // Node sorts the entries' text (a symbol key among them), the comparator gets two entries
    const lines = ks.map((k) => prop(ctx, o, k, depth, arrayLike));
    if (ctx.sorted) lines.sort(typeof ctx.sorted === "function" ? ctx.sorted : undefined);
    return lines;
  }
  let keys: any[] = ctx.showHidden ? Reflect.ownKeys(o) : Object.keys(o).concat(Object.getOwnPropertySymbols(o).filter((s) => Object.prototype.propertyIsEnumerable.call(o, s)));
  keys = keys.filter((k) => !skip(k));
  const out: string[] = [];
  for (const k of keys) out.push(prop(ctx, o, k, depth, arrayLike));
  if (ctx.sorted) out.sort(typeof ctx.sorted === "function" ? ctx.sorted : undefined);
  return out;
}

function prop(ctx: any, o: any, k: any, depth: number, arrayLike = false, desc?: any, receiver: any = o): string {
  const d = desc || Object.getOwnPropertyDescriptor(o, k) || { value: o[k], enumerable: true };
  let val: string;
  if ("value" in d) {
    ctx.indent += "  ";
    val = fmt(ctx, d.value, depth + 1);
    ctx.indent = ctx.indent.slice(2);
  } else if (d.get) {
    const label = d.set ? "Getter/Setter" : "Getter";
    if (ctx.getters && (ctx.getters === true || (ctx.getters === "get" && !d.set) || (ctx.getters === "set" && d.set))) {
      try {
        const tmp = d.get.call(receiver);
        // Node's: the indentation is raised for the value and lowered after it, a throw in between (formatPrimitive's, on a
        // function, SymbolPrototypeToString's) leaves it raised for the rest of the output
        ctx.indent += "  ";
        if (tmp === null) val = stylize(ctx, "[" + label + ":", "special") + " " + stylize(ctx, "null", "null") + stylize(ctx, "]", "special");
        else if (typeof tmp === "object") val = stylize(ctx, "[" + label + "]", "special") + " " + fmt(ctx, tmp, depth + 1);
        else if (typeof tmp === "function") throw new TypeError("Symbol.prototype.toString requires that |this| be a symbol or a symbol object"); // JSC's words
        else val = stylize(ctx, "[" + label + ":", "special") + " " + prim(ctx, tmp) + stylize(ctx, "]", "special");
        ctx.indent = ctx.indent.slice(2);
      } catch (e: any) {
        val = stylize(ctx, "[" + label + ":", "special") + " <Inspection threw (" + (e && e.message) + ")>" + stylize(ctx, "]", "special");
      }
    } else val = stylize(ctx, "[" + label + "]", "special");
  } else val = stylize(ctx, d.set ? "[Setter]" : "undefined", d.set ? "special" : "undefined");
  const name = d.enumerable === false ? "[" + (typeof k === "symbol" ? symText(k) : /^[^\x00-\x1f\x7f'\\]*$/.test(k) ? k : quote(k)) + "]" : keyText(ctx, k);
  return name + ": " + val;
}

// the built-in constructors' names: a prototype chain stops there when showHidden collects a class's inherited properties
const builtIns = new Set(Object.getOwnPropertyNames(globalThis).filter((n) => /^[A-Z][a-zA-Z0-9]+$/.test(n)).concat(["Buffer", "URL", "URLSearchParams"]).filter((n) => n !== "Float16Array")); // Node's list predates Float16Array, so its prototype's accessors show
// ECMAScript's own classes: the ones whose toString makes %s inspect the value (Buffer, URL ... are not: their text is the point)
const esBuiltIns = new Set(["Object", "Array", "Function", "Date", "RegExp", "Map", "Set", "WeakMap", "WeakSet", "WeakRef", "Promise", "Number", "String", "Boolean", "Symbol", "BigInt", "ArrayBuffer", "SharedArrayBuffer", "DataView", "Error", "EvalError", "RangeError", "ReferenceError", "SyntaxError", "TypeError", "URIError", "AggregateError", "FinalizationRegistry", "Proxy"]);

// showHidden: the properties a class's prototypes hold (accessors and data, not functions), as `[name]: value`, three levels up
// to a built-in prototype (Node's addPrototypeProperties)
function protoEntries(ctx: any, o: any, depth: number): string[] {
  const out: string[] = [];
  let obj: any = o;
  let firstProto: any;
  while (obj !== null && obj !== undefined) {
    const d = Object.getOwnPropertyDescriptor(obj, "constructor");
    if (d !== undefined && typeof d.value === "function" && d.value.name !== "") {
      let inst = false;
      try {
        inst = o instanceof d.value;
      } catch {}
      if (inst) {
        if (firstProto !== obj || !builtIns.has(d.value.name)) addProtoProps(ctx, o, firstProto || o, depth, out);
        return out;
      }
    }
    obj = Object.getPrototypeOf(obj);
    if (firstProto === undefined) firstProto = obj;
  }
  return out;
}

function addProtoProps(ctx: any, main: any, obj: any, depth: number, out: string[]): void {
  let level = 0;
  let keys: any[] = [];
  let keySet = new Set<any>();
  do {
    if (level !== 0 || main === obj) {
      obj = Object.getPrototypeOf(obj);
      if (obj === null) return;
      const d = Object.getOwnPropertyDescriptor(obj, "constructor");
      if (d !== undefined && typeof d.value === "function" && builtIns.has(d.value.name)) return;
    }
    if (level === 0) keySet = new Set();
    else for (const k of keys) keySet.add(k);
    keys = Reflect.ownKeys(obj);
    ctx.seen.push(main);
    for (const key of keys) {
      if (key === "constructor" || Object.prototype.hasOwnProperty.call(main, key) || (level !== 0 && keySet.has(key))) continue;
      const desc = Object.getOwnPropertyDescriptor(obj, key)!;
      if (typeof desc.value === "function") continue;
      const text = prop(ctx, obj, key, depth, false, desc, main);
      // a property of a prototype is faint when colored
      out.push(ctx.colors ? "\x1b[2m" + text + "\x1b[22m" : text);
    }
    ctx.seen.pop();
  } while (++level !== 3);
}

function fmtObject(ctx: any, o: any, depth: number): string {
  const saved = ctx.nest ?? 0;
  ctx.nest = 0;
  try {
    ctx.leaf = false;
    const s = fmtObjectIn(ctx, o, depth);
    ctx.levels = ctx.leaf ? 0 : ctx.nest + 1;
    ctx.leaf = false;
    return s;
  } catch (e: any) {
    // Node's: a stack that runs out inside one object's formatting is shown where it ran out, the rest goes on
    if (e instanceof RangeError && /call stack/i.test(String(e.message))) {
      const seenAt = ctx.seen.indexOf(o);
      if (seenAt >= 0) ctx.seen.length = seenAt;
      ctx.leaf = true;
      return stylize(ctx, "[" + (ctorName(o) ?? "Object") + ": Inspection interrupted prematurely. Maximum call stack size exceeded.]", "special");
    }
    throw e;
  } finally {
    ctx.nest = Math.max(saved, (ctx.levels ?? 0));
    ctx.levels = 0;
  }
}

function isBare(o: any, skip: (k: any) => boolean, arrayLike: boolean): boolean {
  if (arrayLike && o.length !== 0) return false;
  return Reflect.ownKeys(o).filter((k) => !skip(k) && !(arrayLike && k === "length")).length === 0;
}

function fmtObjectIn(ctx: any, o: any, depth: number): string {
  const name = ctorLabel(ctx, o, depth);
  const tag = kindOf(o);
  let prefix = "";
  let braces = ["{", "}"];
  let items: string[] = [];
  let skip = (_k: any) => false;
  let arrayLike = false;
  let base = "";
  const nullProto = Object.getPrototypeOf(o) === null;
  const label = (fallback: string, size?: number) => {
    let n = name ?? fallback;
    if (nullProto) n = "[" + fallback + (size !== undefined ? "(" + size + ")" : "") + ": null prototype]";
    else if (size !== undefined) n += "(" + size + ")";
    const t = o[Symbol.toStringTag];
    if (typeof t === "string" && t !== "" && t !== (name ?? fallback) && !nullProto) n += " [" + t + "]";
    return n + " ";
  };
  if (Array.isArray(o) && (nullProto || o instanceof Array)) {
    braces = ["[", "]"];
    if (name !== "Array" || nullProto) prefix = label("Array", o.length);
    arrayLike = true;
    skip = (k) => typeof k === "string" && (/^(0|[1-9]\d*)$/.test(k) && Number(k) < 4294967295 || k === "length" && !ctx.showHidden);
  } else if (typeof o === "function") {
    base = fnBase(o);
    skip = ctx.showHidden ? () => false : (k) => k === "prototype" || k === "length" || k === "name";
    const ks = (ctx.showHidden ? Reflect.ownKeys(o) : Object.keys(o)).filter((k) => !skip(k));
    if (ks.length === 0 && (ctx.showHidden || Object.getOwnPropertySymbols(o).length === 0)) return stylize(ctx, base, "special");
    base = stylize(ctx, base, "special");
  } else if (tag === "RegExp" && brandOf(o) === "RegExp") {
    base = stylize(ctx, nullProto ? reText(o) : RegExp.prototype.toString.call(o), "regexp");
    if (label("RegExp") !== "RegExp ") base = label("RegExp") + base;
    if (shownKeys(o).length === 0) return base;
  } else if (tag === "Date" && brandOf(o) === "Date") {
    const t = Date.prototype.getTime.call(o);
    base = stylize(ctx, Number.isNaN(t) ? "Invalid Date" : Date.prototype.toISOString.call(o), "date");
    if (label("Date") !== "Date ") base = label("Date") + base;
    if (shownKeys(o).length === 0) return base;
  } else if (isErr(o)) {
    base = errText(o, nullProto);
    if (ctx.colors) base = colorStack(ctx, base);
    skip = (k) => k === "stack" || k === "message";
    const ks = shownKeys(o).filter((k) => !skip(k));
    if (ks.length === 0 && errorHidden(o).length === 0) return base;
  } else if (brandOf(o) === "Map") {
    prefix = label("Map", mapSizeGetter.call(o));
    if (depth > ctx.depth) {
      ctx.leaf = true;
      return stylize(ctx, "[Map]", "special");
    }
    ctx.seen.push(o);
    for (const [k, v] of Map.prototype.entries.call(o)) {
      ctx.indent += "  ";
      items.push(fmt(ctx, k, depth + 1) + " => " + fmt(ctx, v, depth + 1));
      ctx.indent = ctx.indent.slice(2);
    }
    ctx.seen.pop();
  } else if (brandOf(o) === "Set") {
    prefix = label("Set", setSizeGetter.call(o));
    if (depth > ctx.depth) {
      ctx.leaf = true;
      return stylize(ctx, "[Set]", "special");
    }
    ctx.seen.push(o);
    for (const v of Set.prototype.values.call(o)) {
      ctx.indent += "  ";
      items.push(fmt(ctx, v, depth + 1));
      ctx.indent = ctx.indent.slice(2);
    }
    ctx.seen.pop();
  } else if (typedName(o)) {
    braces = ["[", "]"];
    // Node's getPrefix(constructor, tag, fallback, "(size)"): a subclass shows the base's tag, Foo(10) [BigInt64Array] [...]
    prefix = label(typedName(o)!, taLenGetter.call(o));
    arrayLike = true;
    skip = (k) => typeof k === "string" && /^(0|[1-9]\d*)$/.test(k);
  } else if ((tag === "ArrayBuffer" || tag === "SharedArrayBuffer") && o.detached === true) {
    prefix = (name ?? tag) + " ";
    items.push("(detached)", "[byteLength]: " + fmt(ctx, 0, depth + 1));
  } else if (tag === "ArrayBuffer" || tag === "SharedArrayBuffer") {
    const b = new Uint8Array(o);
    // Bun shows 50 bytes where Node's default maxArrayLength shows 100; an option set to another number is the limit
    const lim = ctx.maxArrayLength === 100 ? 50 : Math.max(0, Number(ctx.maxArrayLength));
    const hex = Array.from(b.slice(0, lim), (x) => x.toString(16).padStart(2, "0")).join(" ") + (b.length > lim ? " ... " + (b.length - lim) + " more byte" + (b.length - lim > 1 ? "s" : "") : "");
    prefix = nullProto ? label(tag) : (name ?? tag) + " ";
    items.push("[Uint8Contents]: <" + hex + ">", "[byteLength]: " + fmt(ctx, o.byteLength, depth + 1));
  } else if (tag === "DataView") {
    prefix = nullProto ? label("DataView") : "DataView ";
    items.push("[byteLength]: " + fmt(ctx, o.byteLength, depth + 1), "[byteOffset]: " + fmt(ctx, o.byteOffset, depth + 1), "[buffer]: " + fmt(ctx, o.buffer, depth + 1));
  } else if (tag === "Promise" || o instanceof Promise) {
    prefix = label("Promise");
    const st = un.promiseState(o);
    if (st) {
      if (st[0] === "pending") items.push(stylize(ctx, "<pending>", "special"));
      else {
        ctx.indent += "  ";
        const t = fmt(ctx, st[1], depth + 1);
        ctx.indent = ctx.indent.slice(2);
        items.push(st[0] === "rejected" ? stylize(ctx, "<rejected>", "special") + " " + t : t);
      }
    }
  } else if ((tag === "Map Iterator" || tag === "Set Iterator") && un.iterRemaining(o) !== undefined) {
    // Node's formatIterator: the entries the iterator has left, no step taken (rt's CollectionIterator.Remaining); an entries
    // iterator makes a fresh [key, value] array each call, a keys or values one hands out the stored values
    const rest: any[] = un.iterRemaining(o);
    const again: any[] = un.iterRemaining(o);
    const isEntries = rest.length > 0 && Array.isArray(rest[0]) && rest[0] !== again[0];
    const kind = tag.slice(0, 3);
    braces = ["[" + (isEntries ? kind + " Entries" : tag) + "] {", "}"];
    prefix = "";
    if (depth > ctx.depth) {
      ctx.leaf = true;
      return stylize(ctx, "[" + kind + " Iterator]", "special");
    }
    ctx.seen.push(o);
    for (const v of rest) {
      ctx.indent += "  ";
      items.push(fmt(ctx, v, depth + 1));
      ctx.indent = ctx.indent.slice(2);
    }
    ctx.seen.pop();
    if (items.length === 0) return braces[0] + "  " + braces[1];
  } else if (tag === "WeakMap" || tag === "WeakSet" || tag === "WeakRef") {
    prefix = label(tag);
    items.push(stylize(ctx, "<items unknown>", "special"));
  } else if (un.isModuleNamespaceObject(o)) {
    prefix = "[Module: null prototype] ";
  } else if (un.isArgumentsObject(o)) {
    braces = ["[", "]"];
    prefix = "[Arguments] ";
    arrayLike = true;
    skip = (k) => typeof k === "string" && /^(0|[1-9]\d*)$/.test(k);
  } else {
    let boxed: any = null;
    let boxedKind = "";
    for (const [C, n] of [[Number, "Number"], [String, "String"], [Boolean, "Boolean"], [BigInt, "BigInt"], [Symbol, "Symbol"]] as any[]) {
      try {
        const pv = C.prototype.valueOf.call(o);
        boxed = "[" + n + (nullProto ? " (null prototype)" : name && name !== n ? " (" + name + ")" : "") + ": " + prim(Object.assign({}, ctx, { colors: false }), pv) + "]";
        boxedKind = typeof pv;
        if (n === "String") skip = (k) => typeof k === "string" && (/^\d+$/.test(k) || (k === "length" && !ctx.showHidden));
        break;
      } catch {}
    }
    if (boxed !== null) {
      base = stylize(ctx, boxed, boxedKind);
      if ((ctx.showHidden ? Reflect.ownKeys(o) : shownKeys(o)).filter((k) => !skip(k)).length === 0) return base;
    } else if (nullProto) prefix = "[Object: null prototype] ";
    else if (name !== "Object") prefix = label(name === null ? "Object" : name, undefined);
    else {
      const t = o[Symbol.toStringTag];
      if (typeof t === "string" && t !== "") prefix = "Object [" + t + "] ";
    }
    if (tag === "Generator" || tag === "AsyncGenerator") prefix = "Object [" + tag + "] ";
  }
  // an object with nothing to show is shown as it is, however deep (Node returns it before its depth check)
  if (depth > ctx.depth && !(base === "" && items.length === 0 && isBare(o, skip, arrayLike))) {
    ctx.leaf = true;
    if ((tag === "RegExp" || tag === "Date") && base !== "") return base; // Bun shows its text, whatever it holds besides
    if (arrayLike && Array.isArray(o)) return stylize(ctx, "[Array]", "special");
    return stylize(ctx, "[" + (base ? "Function" : (nullProto ? "Object: null prototype" : name ?? "Object")) + "]", "special");
  }
  ctx.seen.push(o);
  if (arrayLike) {
    const n = typedName(o) ? taLenGetter.call(o) : o.length;
    const max = Math.min(n, ctx.maxArrayLength);
    let holes = 0;
    const flush = () => {
      if (holes) items.push(stylize(ctx, "<" + holes + " empty item" + (holes > 1 ? "s" : "") + ">", "undefined"));
      holes = 0;
    };
    for (let i = 0; i < max; i++) {
      if (!Object.prototype.hasOwnProperty.call(o, i)) {
        holes++;
        continue;
      }
      flush();
      ctx.indent += "  ";
      items.push(fmt(ctx, o[i], depth + 1));
      ctx.indent = ctx.indent.slice(2);
    }
    flush();
    if (n > max) items.push("... " + (n - max) + " more item" + (n - max > 1 ? "s" : ""));
    if (ctx.showHidden && typedName(o)) {
      const num = (x: number) => stylize(ctx, String(x), "number");
      items.push("[BYTES_PER_ELEMENT]: " + num(o.BYTES_PER_ELEMENT), "[length]: " + num(n), "[byteLength]: " + num(o.byteLength), "[byteOffset]: " + num(o.byteOffset));
      items.push("[buffer]: " + (Object.prototype.toString.call(o.buffer).slice(8, -1) + " { [byteLength]: " + num(o.buffer.byteLength) + " }"));
    }
  }
  items = items.concat(entriesOf(ctx, o, skip, depth, arrayLike));
  if (isErr(o) && !ctx.showHidden) for (const k of errorHidden(o)) items.push(prop(ctx, o, k, depth));
  ctx.seen.pop();
  if (ctx.showHidden && depth <= ctx.depth) items = items.concat(protoEntries(ctx, o, depth));
  if (base) {
    if (items.length === 0) return base;
    prefix = base + " ";
  }
  if (items.length === 0) {
    if (prefix && braces[0] === "{" && !arrayLike) return prefix + "{}";
    return prefix + braces[0] + braces[1];
  }
  return reduce(ctx, prefix + braces[0], items, braces[1], ctx.nest + 1, arrayLike ? o : undefined);
}

function stripColors(s: string): string {
  return s.replace(/\u001b\[\d\d?m/g, "");
}

// Node's getStringWidth (its fallback without ICU): the columns a text takes, a wide code point two, a combining or control one none
function isFullWidthCodePoint(code: number): boolean {
  return code >= 0x1100 && (
    code <= 0x115f || code === 0x2329 || code === 0x232a ||
    (code >= 0x2e80 && code <= 0x3247 && code !== 0x303f) || (code >= 0x3250 && code <= 0x4dbf) ||
    (code >= 0x4e00 && code <= 0xa4c6) || (code >= 0xa960 && code <= 0xa97c) || (code >= 0xac00 && code <= 0xd7a3) ||
    (code >= 0xf900 && code <= 0xfaff) || (code >= 0xfe10 && code <= 0xfe19) || (code >= 0xfe30 && code <= 0xfe6b) ||
    (code >= 0xff01 && code <= 0xff60) || (code >= 0xffe0 && code <= 0xffe6) || (code >= 0x1b000 && code <= 0x1b001) ||
    (code >= 0x1f200 && code <= 0x1f251) || (code >= 0x1f300 && code <= 0x1f64f) || (code >= 0x20000 && code <= 0x3fffd));
}
function isZeroWidthCodePoint(code: number): boolean {
  return code <= 0x1f || (code >= 0x7f && code <= 0x9f) || (code >= 0x300 && code <= 0x36f) || (code >= 0x200b && code <= 0x200f) ||
    (code >= 0x20d0 && code <= 0x20ff) || (code >= 0xfe00 && code <= 0xfe0f) || (code >= 0xfe20 && code <= 0xfe2f) || (code >= 0xe0100 && code <= 0xe01ef);
}
function stringWidth(str: string, removeColors: boolean): number {
  let width = 0;
  if (removeColors) str = stripColors(str);
  str = str.normalize("NFC");
  for (const ch of str) {
    const code = ch.codePointAt(0)!;
    if (isFullWidthCodePoint(code)) width += 2;
    else if (!isZeroWidthCodePoint(code)) width++;
  }
  return width;
}

// Node's groupArrayElements: the entries of an array of more than six are set in columns (numbers and bigints right-aligned)
function groupArrayElements(ctx: any, output: string[], value: any): string[] {
  let totalLength = 0;
  let maxLength = 0;
  let outputLength = output.length;
  if (ctx.maxArrayLength < output.length) outputLength--; // the "... n more items" entry is no column
  const separatorSpace = 2; // a space and the separator
  const dataLen: number[] = new Array(outputLength);
  for (let i = 0; i < outputLength; i++) {
    const len = stringWidth(output[i], ctx.colors);
    dataLen[i] = len;
    totalLength += len + separatorSpace;
    if (maxLength < len) maxLength = len;
  }
  const actualMax = maxLength + separatorSpace;
  const indentationLvl = ctx.indent.length;
  if (actualMax * 3 + indentationLvl < ctx.breakLength && (totalLength / actualMax > 5 || maxLength <= 6)) {
    const approxCharHeights = 2.5;
    const averageBias = Math.sqrt(actualMax - totalLength / output.length);
    const biasedMax = Math.max(actualMax - 3 - averageBias, 1);
    const columns = Math.min(
      Math.round(Math.sqrt(approxCharHeights * biasedMax * outputLength) / biasedMax),
      Math.floor((ctx.breakLength - indentationLvl) / actualMax),
      ctx.compact * 4,
      15,
    );
    if (columns <= 1) return output;
    const tmp: string[] = [];
    const maxLineLength: number[] = [];
    for (let i = 0; i < columns; i++) {
      let lineLength = 0;
      for (let j = i; j < output.length; j += columns) {
        if (dataLen[j] > lineLength) lineLength = dataLen[j];
      }
      maxLineLength.push(lineLength + separatorSpace);
    }
    let padStart = true;
    if (value !== undefined) {
      for (let i = 0; i < output.length; i++) {
        if (typeof value[i] !== "number" && typeof value[i] !== "bigint") {
          padStart = false;
          break;
        }
      }
    }
    const order = (str: string, width: number) => (padStart ? str.padStart(width, " ") : str.padEnd(width, " "));
    for (let i = 0; i < outputLength; i += columns) {
      const max = Math.min(i + columns, outputLength);
      let str = "";
      let j = i;
      for (; j < max - 1; j++) {
        const padding = maxLineLength[j - i] + output[j].length - dataLen[j];
        str += order(output[j] + ", ", padding);
      }
      if (padStart) {
        const padding = maxLineLength[j - i] + output[j].length - dataLen[j] - separatorSpace;
        str += output[j].padStart(padding, " ");
      } else str += output[j];
      tmp.push(str);
    }
    if (ctx.maxArrayLength < output.length) tmp.push(output[outputLength]);
    output = tmp;
  }
  return output;
}

function reduce(ctx: any, start: string, items: string[], end: string, levels: number, value?: any): string {
  const compact = ctx.compact;
  if (compact !== false) {
    const entries = items.length;
    if (value !== undefined && typeof compact === "number" && compact >= 1 && entries > 6) items = groupArrayElements(ctx, items, value);
    if (entries !== items.length) {
      // grouped: never lined up on one line
      const ind = "\n" + ctx.indent + "  ";
      return start + ind + items.join("," + ind) + "\n" + ctx.indent + end;
    }
    const total = items.reduce((n, s) => n + (ctx.colors ? stripColors(s) : s).length, 0) + 2 * items.length + ctx.indent.length + start.length + 10;
    if (!items.some((s) => s.includes("\n")) && total <= ctx.breakLength && (compact === true || levels <= compact)) {
      return start + " " + items.join(", ") + " " + end;
    }
  }
  const ind = "\n" + ctx.indent + "  ";
  return start + ind + items.join("," + ind) + "\n" + ctx.indent + end;
}


// Node's hasBuiltInToString: no toString at all, or the one a built-in class's prototype holds (not an own or a user class's)
function hasBuiltInToString(v: any): boolean {
  const px = un.proxyDetails(v);
  if (px !== undefined) {
    if (px[0] === null) return true;
    v = px[0];
  }
  if (typeof v.toString !== "function") return true;
  if (Object.prototype.hasOwnProperty.call(v, "toString")) return false;
  let p = v;
  do p = Object.getPrototypeOf(p);
  while (p !== null && !Object.prototype.hasOwnProperty.call(p, "toString"));
  if (p === null) return true;
  const d = Object.getOwnPropertyDescriptor(p, "constructor");
  return d !== undefined && typeof d.value === "function" && esBuiltIns.has(d.value.name);
}

export function formatWithOptions(opts: any, ...args: any[]): string {
  validateObject(opts, "inspectOptions", kValidateObjectAllowArray);
  return formatInner(opts, ...args);
}

function formatInner(opts: any, ...args: any[]): string {
  const first = args[0];
  const sepOn = !!(opts && opts.numericSeparator !== undefined ? opts.numericSeparator : defaultOptions.numericSeparator);
  const num = (n: number) => (Object.is(n, -0) ? "-0" : sepOn ? sep(n) : String(n));
  const big = (b: bigint) => (sepOn ? (b < 0n ? "-" : "") + sepStr(String(b < 0n ? -b : b)) : String(b)) + "n";
  let out = "";
  let i = 1;
  if (typeof first === "string") {
    if (args.length === 1) return first;
    let last = 0;
    for (let j = 0; j < first.length - 1; j++) {
      if (first.charCodeAt(j) !== 37) continue;
      const c = first[j + 1];
      let rep: string | null = null;
      if (c === "%") {
        out += first.slice(last, j) + "%";
        last = j + 2;
        j++;
        continue;
      }
      if (i >= args.length) {
        if ("sdifjoOc".includes(c)) continue;
        continue;
      }
      const a = args[i];
      switch (c) {
        case "s":
          if (typeof a === "number") rep = num(a);
          else if (typeof a === "bigint") rep = big(a);
          else if (typeof a === "symbol") rep = a.toString();
          else if (typeof a !== "object" || a === null) rep = String(a);
          else if (un.proxyDetails(a) === undefined && (a instanceof Error || !hasBuiltInToString(a))) rep = String(a);
          else if (un.proxyDetails(a) !== undefined && !hasBuiltInToString(a)) rep = String(a);
          else rep = inspect(a, Object.assign({}, opts, { depth: 0, colors: false, compact: 3 }));
          break;
        case "d":
          rep = typeof a === "bigint" ? big(a) : typeof a === "symbol" ? "NaN" : num(Number(a));
          break;
        case "i":
          rep = typeof a === "bigint" ? big(a) : typeof a === "symbol" ? "NaN" : num(parseInt(a as any));
          break;
        case "f":
          rep = typeof a === "symbol" ? "NaN" : num(parseFloat(a as any));
          break;
        case "j":
          try {
            rep = JSON.stringify(a);
          } catch (e: any) {
            if (e instanceof TypeError && /circular structure/i.test(String(e.message))) rep = "[Circular]";
            else throw e;
          }
          break;
        case "o":
          rep = inspect(a, Object.assign({}, opts, { showHidden: true, showProxy: true, depth: 4 }));
          break;
        case "O":
          rep = inspect(a, opts);
          break;
        case "c":
          rep = "";
          break;
        default:
          continue;
      }
      out += first.slice(last, j) + rep;
      last = j + 2;
      j++;
      i++;
    }
    out += first.slice(last);
  } else i = 0;
  for (; i < args.length; i++) {
    const a = args[i];
    if (out !== "" || (i > 0 && typeof first === "string")) out += " ";
    else if (i > 0) out += " ";
    out += typeof a === "string" ? a : inspect(a, opts);
  }
  return out;
}

export function format(...args: any[]): string {
  return formatInner(undefined, ...args);
}
