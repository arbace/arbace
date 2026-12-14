// The scripts' shared helpers: the intrinsics they keep (a program that patches Promise.prototype.then does not reach the
// streams' internals: the Streams standard's "react to a promise" uses the original then), Web IDL's conversions, the
// buffer sources' bytes, and the exports. This file and the ones after it are one function's body:
// (function (native, host) { ... }), native the Go half (natives.go), host the install's options.

const $Promise = Promise;
const $then = Promise.prototype.then;
const $promiseResolve = Promise.resolve;
const $promiseReject = Promise.reject;
const $apply = Reflect.apply;
const $Uint8Array = Uint8Array;
const $ArrayBuffer = ArrayBuffer;
const $Error = Error;
const $captureStackTrace = (Error as any).captureStackTrace;
const $TypeError = TypeError;
const $RangeError = RangeError;
const $String = String;
const $Symbol = Symbol;
const $defineProperty = Object.defineProperty;
const $setPrototypeOf = Object.setPrototypeOf;
const $isView = ArrayBuffer.isView;
const $abByteLength = Object.getOwnPropertyDescriptor(ArrayBuffer.prototype, "byteLength").get;
const $abDetached = Object.getOwnPropertyDescriptor(ArrayBuffer.prototype, "detached").get;
const $abTransfer = ArrayBuffer.prototype.transfer;
const $abTransferFixed = ArrayBuffer.prototype.transferToFixedLength;
const $abSlice = ArrayBuffer.prototype.slice;
const $taBuffer = Object.getOwnPropertyDescriptor(Object.getPrototypeOf(Uint8Array.prototype), "buffer").get;
const $taLength = Object.getOwnPropertyDescriptor(Object.getPrototypeOf(Uint8Array.prototype), "length").get;
const $taByteOffset = Object.getOwnPropertyDescriptor(Object.getPrototypeOf(Uint8Array.prototype), "byteOffset").get;
const $taByteLength = Object.getOwnPropertyDescriptor(Object.getPrototypeOf(Uint8Array.prototype), "byteLength").get;
const $taTag = Object.getOwnPropertyDescriptor(Object.getPrototypeOf(Uint8Array.prototype), Symbol.toStringTag).get;
const $dvBuffer = Object.getOwnPropertyDescriptor(DataView.prototype, "buffer").get;
const $dvByteOffset = Object.getOwnPropertyDescriptor(DataView.prototype, "byteOffset").get;
const $dvByteLength = Object.getOwnPropertyDescriptor(DataView.prototype, "byteLength").get;
const $setTimeout = (host.global as any).setTimeout;
const $clearTimeout = (host.global as any).clearTimeout;
// the host's own way to set a timer (whatwg.go's Options.Timer), undefined where it has none
const $timer = (host as any).timer;
// a weak reference that does not keep its target until the job ends, as a WeakRef does (whatwg.go)
const $weak = (host as any).weak, $target = (host as any).target;

const exportsObject: any = Object.create(null);

// exported(name, value): one of the classes, a global unless the host keeps its own (host.skip)
function exported(name: string, value: any) {
  exportsObject[name] = value;
}

function then(p: any, onFulfilled?: any, onRejected?: any): any {
  return $apply($then, p, [onFulfilled, onRejected]);
}

function newPromise(): { promise: any; resolve: (v?: any) => void; reject: (e: any) => void } {
  let resolve: any, reject: any;
  const promise = new $Promise((res, rej) => {
    resolve = res;
    reject = rej;
  });
  return { promise, resolve, reject };
}

// resolvedWith and rejectedWith make their promise without an executor of their own: a call at the stack's limit (a body read
// in a recursion that overflows, response.test.ts's "handle stack overflow") throws its RangeError to its caller, as Bun's
// native methods do, not into a rejected promise nobody handles. A promise given is not returned as itself: a new one
// resolved with it
function resolvedWith(v?: any): any {
  const p = $apply($promiseResolve, $Promise, [v]);
  return p === v ? new $Promise((res) => res(v)) : p;
}

function rejectedWith(e: any): any {
  return $apply($promiseReject, $Promise, [e]);
}

function markHandled(p: any) {
  then(p, undefined, () => {});
}

// uponPromise: react to the promise with the original then, the result marked handled
function upon(p: any, f?: any, r?: any) {
  markHandled(then(p, f, r));
}

function queueTask(f: () => void) {
  then(resolvedWith(), f);
}

// a macrotask (the host's timer queue, at the clock's present)
function queueMacrotask(f: () => void) {
  if ($timer) {
    $timer(0, f, true);
  } else if (typeof $setTimeout === "function") {
    $setTimeout(f, 0);
  } else {
    queueTask(f);
  }
}

// report: HTML's "report an exception": the error out of the current task, uncaught (the host prints it)
function report(e: any) {
  queueMacrotask(() => {
    throw e;
  });
}

function isObject(v: any): boolean {
  return (typeof v === "object" && v !== null) || typeof v === "function";
}

// Web IDL's conversions
function toUSVString(v: any): string {
  if (typeof v === "symbol") {
    throw new $TypeError("Cannot convert a Symbol value to a string");
  }
  return $String(v).toWellFormed();
}

function toDOMString(v: any): string {
  if (typeof v === "symbol") {
    throw new $TypeError("Cannot convert a Symbol value to a string");
  }
  return $String(v);
}

function toByteString(v: any): string {
  const s = toDOMString(v);
  for (let i = 0; i < s.length; i++) {
    if (s.charCodeAt(i) > 255) {
      throw new $TypeError("Cannot convert argument to a ByteString because the character at index " + i + " has a value of " + s.charCodeAt(i) + " which is greater than 255.");
    }
  }
  return s;
}

// enforceRange-free unsigned long long, as [EnforceRange] does not apply
function toUnsignedLongLong(v: any, clamp?: boolean): number {
  let x = Number(v);
  if (!Number.isFinite(x)) {
    return 0;
  }
  x = Math.trunc(x);
  if (clamp) {
    return Math.max(0, x);
  }
  return x < 0 ? 0 : x;
}

function enforceRange(v: any, max: number, what: string): number {
  const x = Number(v);
  if (!Number.isFinite(x)) {
    throw new $TypeError(what + " is not a finite number");
  }
  const t = Math.trunc(x);
  if (t < 0 || t > max) {
    throw new $TypeError(what + " is outside the accepted range of 0 to " + max + ", inclusive");
  }
  return t;
}

function isArrayBuffer(v: any): boolean {
  if (!isObject(v)) {
    return false;
  }
  try {
    $apply($abByteLength, v, []);
    return true;
  } catch {
    return false;
  }
}

// a view that is not a typed array (no exception thrown and caught: the buffer sources' paths are hot)
function isDataView(v: any): boolean {
  return $isView(v) && $apply($taTag, v, []) === undefined;
}

function isTypedArray(v: any): boolean {
  return isObject(v) && $apply($taTag, v, []) !== undefined;
}

function isBufferSource(v: any): boolean {
  return $isView(v) || isArrayBuffer(v);
}

function viewBuffer(v: any): ArrayBuffer {
  return isDataView(v) ? $apply($dvBuffer, v, []) : $apply($taBuffer, v, []);
}

function viewByteOffset(v: any): number {
  return isDataView(v) ? $apply($dvByteOffset, v, []) : $apply($taByteOffset, v, []);
}

function viewByteLength(v: any): number {
  return isDataView(v) ? $apply($dvByteLength, v, []) : $apply($taByteLength, v, []);
}

function isDetached(ab: any): boolean {
  return $apply($abDetached, ab, []);
}

// bytesCopy: a copy of a buffer source's bytes (Web IDL's "get a copy of the bytes held by the buffer source")
function bytesCopy(v: any): Uint8Array {
  if (isArrayBuffer(v)) {
    return new $Uint8Array($apply($abSlice, v, []));
  }
  if ($isView(v)) {
    const b = viewBuffer(v);
    return new $Uint8Array($apply($abSlice, b, [viewByteOffset(v), viewByteOffset(v) + viewByteLength(v)]));
  }
  throw new $TypeError("The argument is not an ArrayBuffer or an ArrayBufferView");
}

// bytesView: a Uint8Array over a buffer source's bytes (not copied)
function bytesView(v: any): Uint8Array {
  // a detached buffer holds no bytes (Web IDL's "get a copy of the bytes held by the buffer source")
  const held = $isView(v) ? viewBuffer(v) : v;
  if (isArrayBuffer(held) && isDetached(held)) {
    return new $Uint8Array(0);
  }
  if (isArrayBuffer(v)) {
    return new $Uint8Array(v);
  }
  if ($isView(v)) {
    return new $Uint8Array(viewBuffer(v), viewByteOffset(v), viewByteLength(v));
  }
  throw new $TypeError("The argument is not an ArrayBuffer or an ArrayBufferView");
}

function concatBytes(parts: Uint8Array[]): Uint8Array {
  let n = 0;
  for (const p of parts) {
    n += p.length;
  }
  const out = new $Uint8Array(n);
  let o = 0;
  for (const p of parts) {
    out.set(p, o);
    o += p.length;
  }
  return out;
}

// the UTF-8 encoder and decoder the classes share (the Encoding standard's)
function utf8Encode(s: string): Uint8Array {
  // the host's encoder (TextEncoder's): a lone surrogate it writes as U+FFFD, as a USVString's conversion makes it (a copy of the
  // string made well-formed first is 4 MiB of work for a 4 MiB body: fetch-args.test.ts)
  return host.encoding.encode(s);
}

// Utf8State: the Encoding standard's UTF-8 decoder as a state; decode(bytes, flush) is the text (U+FFFD for errors, fatal: a
// TypeError instead), by the host's decoder, TextDecoder's (JS11.4 QB1: this file's own, a byte at a time, took seconds over the
// 8 MiB bodies of bun-serve-file.test.ts)
class Utf8State {
  dec: any;
  constructor(fatal: boolean) {
    this.dec = host.encoding.decoder("utf-8", fatal, false);
  }
  decode(b: Uint8Array, flush: boolean): string {
    const s = this.dec(viewBuffer(b), viewByteOffset(b), viewByteLength(b), flush, false);
    if (s === null) {
      const e: any = new $TypeError("The encoded data was not valid for encoding utf-8");
      e.code = "ERR_ENCODING_INVALID_ENCODED_DATA";
      throw e;
    }
    return s;
  }
}

function utf8Decode(b: Uint8Array): string {
  if (b.length >= 3 && b[0] === 0xef && b[1] === 0xbb && b[2] === 0xbf) {
    b = b.subarray(3);
  }
  return new Utf8State(false).decode(b, true);
}

function setToStringTag(c: any, name: string) {
  $defineProperty(c.prototype, $Symbol.toStringTag, { value: name, configurable: true });
}

// Web IDL's interface members are enumerable: the classes' accessors and methods made so
// the interfaces' prototypes, whose attributes the Bun host's inspection reads ($isInterfacePrototype, 99-install.ts)
const interfacePrototypes = new WeakSet<object>();
function idlEnumerable(c: any) {
  interfacePrototypes.add(c.prototype);
  for (const k of Reflect.ownKeys(c.prototype)) {
    if (k === "constructor" || typeof k === "symbol") {
      continue;
    }
    const d = Object.getOwnPropertyDescriptor(c.prototype, k);
    if (d && d.configurable) {
      d.enumerable = true;
      $defineProperty(c.prototype, k, d);
    }
  }
}

function illegal(name: string): never {
  throw new $TypeError("Illegal invocation: not a " + name);
}
