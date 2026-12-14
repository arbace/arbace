// Deep equality as Node's assert documents it (assert.md, "Comparison details"), and as Bun's tests of node:assert state it
// (test/js/node/assert/deep-equal.test.ts): strict mode (deepStrictEqual, util.isDeepStrictEqual: Object.is for
// primitives, type tags compared, own enumerable string and symbol keys, Map and Set entries unordered, boxed primitives,
// dates, regular expressions with their lastIndex, errors' name, message and cause, typed arrays and ArrayBuffers by their
// bytes, functions and promises by identity) and the legacy loose mode (deepEqual: == for primitives, NaN equal to NaN,
// prototypes ignored, enumerable string keys only).
//
// Strict mode's prototype step compares the inherited constructor, not the [[Prototype]] itself: two objects whose
// prototypes differ are equal when both inherit (or carry) the same well-known built-in constructor (Object, Array,
// the typed arrays, Buffer, DataView, Map, ...), and unequal when the constructors are not both such a built-in and their
// prototypes differ. `skipPrototype` (util.isDeepStrictEqual's third argument, Node 26) leaves that step out.
// Arbace's own, from the documentation.
import un from "arbace:native/util";

const tag = (v: any) => Object.prototype.toString.call(v);
const isPrim = (v: any) => v === null || (typeof v !== "object" && typeof v !== "function");
const isProxy = (v: any) => un.isProxy(v);

function isBoxed(v: any): boolean {
  for (const C of [Number, String, Boolean, BigInt, Symbol]) {
    try {
      (C.prototype as any).valueOf.call(v);
      return true;
    } catch {}
  }
  return false;
}

function boxedValue(v: any): any {
  for (const C of [Number, String, Boolean, BigInt, Symbol]) {
    try {
      return (C.prototype as any).valueOf.call(v);
    } catch {}
  }
  return undefined;
}

function brand(v: any, C: any, m: string): boolean {
  try {
    C.prototype[m].call(v);
    return true;
  } catch {
    return false;
  }
}

const abLength = Object.getOwnPropertyDescriptor(ArrayBuffer.prototype, "byteLength")!.get!;
const sabLength = Object.getOwnPropertyDescriptor(SharedArrayBuffer.prototype, "byteLength")!.get!;
const abDetached = Object.getOwnPropertyDescriptor(ArrayBuffer.prototype, "detached")?.get;
function isArrayBuffer(v: any): boolean {
  // the brand check that holds for a detached buffer too (its byteLength is 0, `detached` answers)
  try {
    (abDetached ?? abLength).call(v);
    return true;
  } catch {
    return false;
  }
}
function isSharedArrayBuffer(v: any): boolean {
  try {
    sabLength.call(v);
    return true;
  } catch {
    return false;
  }
}
const isDetached = (b: any) => abDetached !== undefined && isArrayBuffer(b) && abDetached.call(b) === true;

// the built-in constructors a strict comparison lets stand for the prototype: errors' are left out, their prototypes carry
// the name the comparison needs to see
const wellKnown: Set<any> = new Set<any>(
  [
    "Object", "Array", "Function", "String", "Number", "Boolean", "BigInt", "Symbol", "Date", "RegExp", "Promise", "Map", "Set",
    "WeakMap", "WeakSet", "WeakRef", "ArrayBuffer", "SharedArrayBuffer", "DataView", "Int8Array", "Uint8Array", "Uint8ClampedArray",
    "Int16Array", "Uint16Array", "Int32Array", "Uint32Array", "Float16Array", "Float32Array", "Float64Array", "BigInt64Array",
    "BigUint64Array", "Buffer",
  ]
    .map((n) => (n === "Buffer" ? (globalThis as any).Buffer : (globalThis as any)[n]))
    .filter((c) => typeof c === "function"),
);

function ctorOf(o: any): any {
  try {
    return o.constructor;
  } catch {
    return undefined;
  }
}

function sameClass(a: any, b: any): boolean {
  const ca = ctorOf(a), cb = ctorOf(b);
  const ka = wellKnown.has(ca) ? ca : null, kb = wellKnown.has(cb) ? cb : null;
  if (ka !== kb) return false;
  if (ka !== null) return true;
  if (isProxy(a) || isProxy(b)) return ca === cb;
  return Object.getPrototypeOf(a) === Object.getPrototypeOf(b);
}

function keysOf(o: any, strict: boolean): any[] {
  const ks: any[] = Object.keys(o);
  if (strict) for (const s of Object.getOwnPropertySymbols(o)) if (Object.prototype.propertyIsEnumerable.call(o, s)) ks.push(s);
  return ks;
}

interface Ctx {
  strict: boolean;
  skipProto: boolean;
  memo: Map<any, Set<any>>;
}

export function deepEqual(a: any, b: any, strict: boolean, skipPrototype = false): boolean {
  return eq(a, b, { strict, skipProto: skipPrototype, memo: new Map() });
}

function eq(a: any, b: any, c: Ctx): boolean {
  const strict = c.strict;
  if (a === b) return a !== 0 || !strict || Object.is(a, b);
  if (typeof a === "function" || typeof b === "function") return false;
  if (strict) {
    if (isPrim(a) || isPrim(b)) return Object.is(a, b);
  } else if (isPrim(a) || isPrim(b)) {
    if (a !== null && typeof a === "object") return false;
    if (b !== null && typeof b === "object") return false;
    // eslint-disable-next-line eqeqeq
    return a == b || (Number.isNaN(a) && Number.isNaN(b));
  }
  if (tag(a) !== tag(b)) return false;
  if (strict && !c.skipProto && !sameClass(a, b)) return false;
  const seen = c.memo.get(a);
  if (seen && seen.has(b)) return true;
  if (!seen) c.memo.set(a, new Set([b]));
  else seen.add(b);
  if (Array.isArray(a)) {
    if (!Array.isArray(b) || a.length !== b.length) return false;
  } else if (Array.isArray(b)) return false;
  if (brand(a, Date, "getTime")) {
    if (!brand(b, Date, "getTime") || Date.prototype.getTime.call(a) !== Date.prototype.getTime.call(b)) return false;
  } else if (brand(b, Date, "getTime")) return false;
  else if (tag(a) === "[object RegExp]" && a instanceof RegExp) {
    if (!(b instanceof RegExp) || a.source !== b.source || a.flags !== b.flags || a.lastIndex !== b.lastIndex) return false;
  } else if (a instanceof Error || b instanceof Error) {
    if (!(a instanceof Error) || !(b instanceof Error) || a.message !== b.message || a.name !== b.name) return false;
    if (("cause" in a || "cause" in b) && !eq(a.cause, b.cause, c)) return false;
    if (("errors" in a || "errors" in b) && !eq(a.errors, b.errors, c)) return false;
  } else if (ArrayBuffer.isView(a)) {
    if (!ArrayBuffer.isView(b)) return false;
    if (tag(a) !== tag(b)) return false;
    if (tag(a) === "[object DataView]") {
      for (const v of [a, b]) {
        if (isDetached(v.buffer)) throw new TypeError("Cannot perform get DataView.prototype.byteLength on a detached or out-of-bounds ArrayBuffer");
      }
    }
    if (!sameViewBytes(a, b, strict)) return false;
    const ka = keysOf(a, strict).filter((k) => typeof k !== "string" || !/^\d+$/.test(k));
    const kb = keysOf(b, strict).filter((k) => typeof k !== "string" || !/^\d+$/.test(k));
    return sameKeys(a, b, ka, kb, c);
  } else if (isArrayBuffer(a) || isSharedArrayBuffer(a)) {
    if (!(isArrayBuffer(b) || isSharedArrayBuffer(b)) || !sameBuffers(a, b)) return false;
  } else if (isBoxed(a)) {
    if (!isBoxed(b) || !Object.is(boxedValue(a), boxedValue(b))) return false;
  } else if (un.promiseState(a) !== undefined || tag(a) === "[object WeakMap]" || tag(a) === "[object WeakSet]") {
    // not compared structurally: equal only when the same object
    return false;
  }
  if (brand(a, Map, "has")) {
    if (!brand(b, Map, "has") || a.size !== b.size) return false;
    if (!mapEq(a, b, c)) return false;
  } else if (brand(a, Set, "has")) {
    if (!brand(b, Set, "has") || a.size !== b.size) return false;
    if (!setEq(a, b, c)) return false;
  }
  const ka = keysOf(a, strict), kb = keysOf(b, strict);
  return sameKeys(a, b, ka, kb, c);
}

function viewLength(v: any): number {
  // a typed array or DataView over a detached buffer reads as zero-length (Node 26 passes the views to Buffer.compare)
  try {
    return v.byteLength;
  } catch {
    return 0;
  }
}

function sameViewBytes(a: any, b: any, strict: boolean): boolean {
  const la = viewLength(a), lb = viewLength(b);
  if (la !== lb) return false;
  if (la === 0) return true;
  const fl = /Float/.test(tag(a));
  if (!strict && fl) {
    for (let i = 0; i < a.length; i++) if (a[i] != b[i]) return false;
    return true;
  }
  const x = new Uint8Array(a.buffer, a.byteOffset, la), y = new Uint8Array(b.buffer, b.byteOffset, lb);
  for (let i = 0; i < x.length; i++) if (x[i] !== y[i]) return false;
  return true;
}

function sameBuffers(a: any, b: any): boolean {
  const la = isArrayBuffer(a) ? abLength.call(a) : sabLength.call(a);
  const lb = isArrayBuffer(b) ? abLength.call(b) : sabLength.call(b);
  if (la !== lb) return false;
  if (isDetached(a) || isDetached(b)) throw new TypeError("Cannot perform Construct on a detached ArrayBuffer");
  const x = new Uint8Array(a), y = new Uint8Array(b);
  for (let i = 0; i < x.length; i++) if (x[i] !== y[i]) return false;
  return true;
}

function sameKeys(a: any, b: any, ka: any[], kb: any[], c: Ctx): boolean {
  if (ka.length !== kb.length) return false;
  for (const k of ka) {
    if (!Object.prototype.propertyIsEnumerable.call(b, k)) return false;
  }
  for (const k of ka) if (!eq(a[k], b[k], c)) return false;
  return true;
}

function setEq(a: Set<any>, b: Set<any>, c: Ctx): boolean {
  let rest: any[] | null = null;
  for (const v of a) {
    if (!b.has(v)) {
      if (isPrim(v) && c.strict) return false;
      (rest ??= []).push(v);
    }
  }
  if (rest === null) return true;
  const others: any[] = [];
  for (const v of b) if (!a.has(v)) others.push(v);
  for (const v of rest) {
    const i = others.findIndex((w) => eq(v, w, c));
    if (i < 0) return false;
    others.splice(i, 1);
  }
  return others.length === 0;
}

function mapEq(a: Map<any, any>, b: Map<any, any>, c: Ctx): boolean {
  let rest: any[] | null = null;
  for (const [k, v] of a) {
    if (b.has(k)) {
      if (!eq(v, b.get(k), c)) return false;
    } else {
      if (isPrim(k) && c.strict) return false;
      (rest ??= []).push([k, v]);
    }
  }
  if (rest === null) return true;
  const others: any[] = [];
  for (const [k, v] of b) if (!a.has(k)) others.push([k, v]);
  for (const [k, v] of rest) {
    const i = others.findIndex(([k2, v2]) => eq(k, k2, c) && eq(v, v2, c));
    if (i < 0) return false;
    others.splice(i, 1);
  }
  return others.length === 0;
}
