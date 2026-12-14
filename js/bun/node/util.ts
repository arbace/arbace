// promisify, callbackify, inherits, _extend, deprecate and aborted below follow Node's lib/util.js and lib/internal/util.js, and
// shouldColorize lib/internal/util/colors.js (nodejs/node), whose notice follows (LICENSE.md, "Node.js").
// stripVTControlCharacters' regular expression is ansi-regex's, as Node's lib/internal/util/inspect.js carries it (MIT, Sindre
// Sorhus; LICENSE.md, "Third-party code of the Bun layer").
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
// node:util (doc/js/SPEC.md §17.2's JS10.4) as Node's documentation states it (util.md): inspect and format
// (internal/inspect), promisify and callbackify, types, isDeepStrictEqual, inherits, deprecate, debuglog, TextEncoder and
// TextDecoder, getSystemErrorName, stripVTControlCharacters, toUSVString, styleText, aborted, parseArgs' common part.
// The rest is Arbace's own, from the documentation.
import { inspect, format, formatWithOptions } from "arbace:layer/internal/inspect";
import { fnIsAsync, fnIsGenerator } from "arbace:layer/internal/inspect";
import { deepEqual } from "arbace:layer/internal/compare";
import { argType, validateFunction, validateString, validateBoolean, nodeError } from "arbace:layer/internal/errors";
import { validateObject } from "arbace:layer/internal/validators";
import { Buffer } from "node:buffer";
import un from "arbace:native/util";
import bn from "arbace:native/buffer";
import { parseArgs } from "arbace:layer/internal/parse_args";
import { MIMEType, MIMEParams } from "arbace:layer/internal/mime";

const kCustomPromisify = Symbol.for("nodejs.util.promisify.custom");

export function promisify(original: any): any {
  validateFunction(original, "original");
  const c = original[kCustomPromisify];
  if (c !== undefined) {
    validateFunction(c, "util.promisify.custom");
    return Object.defineProperty(c, kCustomPromisify, { value: c, enumerable: false, writable: false, configurable: true });
  }
  function fn(this: any, ...args: any[]) {
    return new Promise((resolve, reject) => {
      Reflect.apply(original, this, [...args, (err: any, ...values: any[]) => {
        if (err) return reject(err);
        resolve(values[0]);
      }]);
    });
  }
  Object.setPrototypeOf(fn, Object.getPrototypeOf(original));
  Object.defineProperty(fn, kCustomPromisify, { value: fn, enumerable: false, writable: false, configurable: true });
  return Object.defineProperties(fn, Object.getOwnPropertyDescriptors(original));
}
promisify.custom = kCustomPromisify;

export function callbackify(original: any): any {
  validateFunction(original, "original");
  function fn(this: any, ...args: any[]) {
    const cb = args.pop();
    validateFunction(cb, "last argument");
    Reflect.apply(original, this, args).then(
      (v: any) => Promise.resolve().then(() => Reflect.apply(cb, this, [null, v])),
      (e: any) => {
        if (!e) {
          const w: any = nodeError(Error, "ERR_FALSY_VALUE_REJECTION", "Promise was rejected with falsy value");
          w.reason = e;
          e = w;
        }
        Promise.resolve().then(() => Reflect.apply(cb, this, [e]));
      },
    );
  }
  Object.defineProperties(fn, Object.getOwnPropertyDescriptors(original));
  return fn;
}

export function inherits(ctor: any, superCtor: any): void {
  if (ctor === undefined || ctor === null) throw argType("ctor", "of type function", ctor);
  if (superCtor === undefined || superCtor === null) throw argType("superCtor", "of type function", superCtor);
  if (superCtor.prototype === undefined) throw argType("superCtor.prototype", "of type object", superCtor.prototype);
  Object.defineProperty(ctor, "super_", { value: superCtor, writable: true, configurable: true });
  Object.setPrototypeOf(ctor.prototype, superCtor.prototype);
}

const warned = new Set<string>();
export function deprecate(fn: any, msg: string, code?: string): any {
  validateFunction(fn, "fn");
  let done = false;
  function deprecated(this: any, ...args: any[]) {
    if (!done && !(code && warned.has(code))) {
      done = true;
      if (code) warned.add(code);
      console.error("[" + (code ? code + "] " : "DeprecationWarning] ") + "DeprecationWarning: " + msg);
    }
    return new.target ? Reflect.construct(fn, args, new.target) : Reflect.apply(fn, this, args);
  }
  Object.setPrototypeOf(deprecated, fn);
  if (fn.prototype) deprecated.prototype = fn.prototype;
  return deprecated;
}

export function debuglog(_section: string, cb?: any): any {
  const f: any = () => {};
  f.enabled = false;
  if (typeof cb === "function") cb(f);
  return f;
}
export const debug = debuglog;

export function isDeepStrictEqual(a: any, b: any, skipPrototype?: boolean): boolean {
  return deepEqual(a, b, true, skipPrototype === true);
}

const tagOf = (v: any) => Object.prototype.toString.call(v).slice(8, -1);
const brand = (C: any, m: string) => (v: any) => {
  if (v === null || typeof v !== "object") return false;
  try {
    C.prototype[m].call(v);
    return true;
  } catch {
    return false;
  }
};
const boxed = (C: any) => (v: any) => {
  if (v === null || typeof v !== "object") return false;
  try {
    C.prototype.valueOf.call(v);
    return true;
  } catch {
    return false;
  }
};
const sabLength = Object.getOwnPropertyDescriptor(SharedArrayBuffer.prototype, "byteLength")!.get!;
const abLength = Object.getOwnPropertyDescriptor(ArrayBuffer.prototype, "byteLength")!.get!;
const taTag = Object.getOwnPropertyDescriptor(Object.getPrototypeOf(Uint8Array.prototype), Symbol.toStringTag)!.get!;
// a typed array's name by its internal slot (undefined for a DataView or a value that is none), not by the @@toStringTag it may inherit
const typedOf = (n: string) => (v: any) => ArrayBuffer.isView(v) && taTag.call(v) === n;
const fnSource = (f: any) => {
  try {
    return Function.prototype.toString.call(f);
  } catch {
    return "";
  }
};
const nativeCode = (f: any) => {
  try {
    return /\[native code\]\s*\}\s*$/.test(Function.prototype.toString.call(f));
  } catch {
    return true;
  }
};
const getterBrand = (g: any) => (v: any) => {
  if (v === null || typeof v !== "object") return false;
  try {
    g.call(v);
    return true;
  } catch {
    return false;
  }
};

export const types: any = {
  isAnyArrayBuffer: (v: any) => getterBrand(abLength)(v) || getterBrand(sabLength)(v),
  isArrayBuffer: getterBrand(abLength),
  isSharedArrayBuffer: getterBrand(sabLength),
  isArrayBufferView: (v: any) => ArrayBuffer.isView(v),
  isTypedArray: (v: any) => taTag.call(v) !== undefined,
  isUint8Array: typedOf("Uint8Array"), isUint8ClampedArray: typedOf("Uint8ClampedArray"), isUint16Array: typedOf("Uint16Array"),
  isUint32Array: typedOf("Uint32Array"), isInt8Array: typedOf("Int8Array"), isInt16Array: typedOf("Int16Array"),
  isInt32Array: typedOf("Int32Array"), isFloat16Array: typedOf("Float16Array"), isFloat32Array: typedOf("Float32Array"),
  isFloat64Array: typedOf("Float64Array"), isBigInt64Array: typedOf("BigInt64Array"), isBigUint64Array: typedOf("BigUint64Array"),
  isDataView: (v: any) => ArrayBuffer.isView(v) && taTag.call(v) === undefined,
  isDate: brand(Date, "getTime"),
  isRegExp: (v: any) => {
    if (v === null || typeof v !== "object") return false;
    try {
      Object.getOwnPropertyDescriptor(RegExp.prototype, "source")!.get!.call(v);
      return v !== RegExp.prototype;
    } catch {
      return false;
    }
  },
  isMap: brand(Map, "has"), isSet: brand(Set, "has"), isWeakMap: brand(WeakMap, "has"), isWeakSet: brand(WeakSet, "has"),
  isMapIterator: (v: any) => tagOf(v) === "Map Iterator",
  isSetIterator: (v: any) => tagOf(v) === "Set Iterator",
  isPromise: (v: any) => un.promiseState(v) !== undefined,
  isProxy: (v: any) => un.isProxy(v),
  isNativeError: (v: any) => (Error as any).isError(v),
  // by the function's kind, not by what a bound function inherits: a bound or built-in function is none of them (Node's too)
  isAsyncFunction: (v: any) => typeof v === "function" && fnIsAsync(fnSource(v)),
  isGeneratorFunction: (v: any) => typeof v === "function" && fnIsGenerator(fnSource(v)),
  isGeneratorObject: (v: any) => un.isGeneratorObject(v),
  isArgumentsObject: (v: any) =>
    un.isArgumentsObject(v) || (v !== null && typeof v === "object" && tagOf(v) === "Arguments" && !(Symbol.toStringTag in v) && Object.prototype.hasOwnProperty.call(v, "length") && !Array.isArray(v)),
  isEventTarget: (v: any) => typeof (globalThis as any).EventTarget === "function" && v instanceof (globalThis as any).EventTarget,
  isModuleNamespaceObject: (v: any) => un.isModuleNamespaceObject(v),
  isBoxedPrimitive: (v: any) => [Number, String, Boolean, BigInt, Symbol].some((C) => boxed(C)(v)),
  isNumberObject: boxed(Number), isStringObject: boxed(String), isBooleanObject: boxed(Boolean),
  isBigIntObject: boxed(BigInt), isSymbolObject: boxed(Symbol),
  isWeakRef: brand(WeakRef, "deref"),
  isExternal: (_v: any) => false,
  // node:crypto, once loaded, names its KeyObject class on the global registry (a KeyObject exists only after that)
  isKeyObject: (v: any) => {
    const K = (globalThis as any)[Symbol.for("arbace.keyObjectClass")];
    return typeof K === "function" && v instanceof K;
  },
  isCryptoKey: (v: any) => typeof (globalThis as any).CryptoKey === "function" && v instanceof (globalThis as any).CryptoKey,
};

// the checks are named functions, as Node's (util.types.isDate.name)
for (const k of Object.keys(types)) {
  if (typeof types[k] === "function" && types[k].name !== k) Object.defineProperty(types[k], "name", { value: k, configurable: true });
}

// TextEncoder and TextDecoder: the realm's when it has them (the WHATWG classes, JS10.6's), else UTF-8 ones of the layer's.
class LayerTextEncoder {
  get encoding() {
    return "utf-8";
  }
  encode(s = ""): Uint8Array {
    return new Uint8Array(bn.encode(String(s), "utf8"));
  }
  encodeInto(s: string, dest: Uint8Array): any {
    const b = new Uint8Array(bn.encode(String(s), "utf8"));
    let n = Math.min(b.length, dest.length);
    while (n > 0 && n < b.length && (b[n] & 0xc0) === 0x80) n--;
    dest.set(b.subarray(0, n));
    const read = (bn.decode(b.subarray(0, n), "utf8") as string).length;
    return { read, written: n };
  }
}
class LayerTextDecoder {
  #fatal: boolean;
  #bom: boolean;
  constructor(label = "utf-8", opts: any = {}) {
    if (!/^(utf-?8|unicode-1-1-utf-8)$/i.test(String(label).trim())) {
      throw nodeError(RangeError, "ERR_ENCODING_NOT_SUPPORTED", 'The "' + label + '" encoding is not supported');
    }
    this.#fatal = !!opts.fatal;
    this.#bom = !!opts.ignoreBOM;
  }
  get encoding() {
    return "utf-8";
  }
  get fatal() {
    return this.#fatal;
  }
  get ignoreBOM() {
    return this.#bom;
  }
  decode(input?: any): string {
    if (input === undefined) return "";
    const v = ArrayBuffer.isView(input) ? input : new Uint8Array(input);
    if (this.#fatal && !bn.isUtf8(v)) throw nodeError(TypeError, "ERR_ENCODING_INVALID_ENCODED_DATA", "The encoded data was not valid for encoding utf-8");
    let s = bn.decode(v, "utf8") as string;
    if (!this.#bom && s.charCodeAt(0) === 0xfeff) s = s.slice(1);
    return s;
  }
}
export const TextEncoder: any = (globalThis as any).TextEncoder ?? LayerTextEncoder;
export const TextDecoder: any = (globalThis as any).TextDecoder ?? LayerTextDecoder;

// libuv's error table as Node's getSystemErrorMap lists it on Linux: [name, message] by negative code
const uvErrors: [number, string, string][] = [
  [-7, "E2BIG", "argument list too long"], [-13, "EACCES", "permission denied"], [-98, "EADDRINUSE", "address already in use"],
  [-99, "EADDRNOTAVAIL", "address not available"], [-97, "EAFNOSUPPORT", "address family not supported"],
  [-11, "EAGAIN", "resource temporarily unavailable"], [-3000, "EAI_ADDRFAMILY", "address family not supported"],
  [-3001, "EAI_AGAIN", "temporary failure"], [-3002, "EAI_BADFLAGS", "bad ai_flags value"],
  [-3013, "EAI_BADHINTS", "invalid value for hints"], [-3003, "EAI_CANCELED", "request canceled"],
  [-3004, "EAI_FAIL", "permanent failure"], [-3005, "EAI_FAMILY", "ai_family not supported"], [-3006, "EAI_MEMORY", "out of memory"],
  [-3007, "EAI_NODATA", "no address"], [-3008, "EAI_NONAME", "unknown node or service"],
  [-3009, "EAI_OVERFLOW", "argument buffer overflow"], [-3014, "EAI_PROTOCOL", "resolved protocol is unknown"],
  [-3010, "EAI_SERVICE", "service not available for socket type"], [-3011, "EAI_SOCKTYPE", "socket type not supported"],
  [-114, "EALREADY", "connection already in progress"], [-9, "EBADF", "bad file descriptor"], [-16, "EBUSY", "resource busy or locked"],
  [-125, "ECANCELED", "operation canceled"], [-4080, "ECHARSET", "invalid Unicode character"],
  [-103, "ECONNABORTED", "software caused connection abort"], [-111, "ECONNREFUSED", "connection refused"],
  [-104, "ECONNRESET", "connection reset by peer"], [-89, "EDESTADDRREQ", "destination address required"],
  [-17, "EEXIST", "file already exists"], [-14, "EFAULT", "bad address in system call argument"], [-27, "EFBIG", "file too large"],
  [-113, "EHOSTUNREACH", "host is unreachable"], [-4, "EINTR", "interrupted system call"], [-22, "EINVAL", "invalid argument"],
  [-5, "EIO", "i/o error"], [-106, "EISCONN", "socket is already connected"], [-21, "EISDIR", "illegal operation on a directory"],
  [-40, "ELOOP", "too many symbolic links encountered"], [-24, "EMFILE", "too many open files"], [-90, "EMSGSIZE", "message too long"],
  [-36, "ENAMETOOLONG", "name too long"], [-100, "ENETDOWN", "network is down"], [-101, "ENETUNREACH", "network is unreachable"],
  [-23, "ENFILE", "file table overflow"], [-105, "ENOBUFS", "no buffer space available"], [-19, "ENODEV", "no such device"],
  [-2, "ENOENT", "no such file or directory"], [-12, "ENOMEM", "not enough memory"], [-64, "ENONET", "machine is not on the network"],
  [-92, "ENOPROTOOPT", "protocol not available"], [-28, "ENOSPC", "no space left on device"], [-38, "ENOSYS", "function not implemented"],
  [-107, "ENOTCONN", "socket is not connected"], [-20, "ENOTDIR", "not a directory"], [-39, "ENOTEMPTY", "directory not empty"],
  [-88, "ENOTSOCK", "socket operation on non-socket"], [-95, "ENOTSUP", "operation not supported on socket"],
  [-75, "EOVERFLOW", "value too large for defined data type"], [-1, "EPERM", "operation not permitted"], [-32, "EPIPE", "broken pipe"],
  [-71, "EPROTO", "protocol error"], [-93, "EPROTONOSUPPORT", "protocol not supported"], [-91, "EPROTOTYPE", "protocol wrong type for socket"],
  [-34, "ERANGE", "result too large"], [-30, "EROFS", "read-only file system"],
  [-108, "ESHUTDOWN", "cannot send after transport endpoint shutdown"], [-29, "ESPIPE", "invalid seek"], [-3, "ESRCH", "no such process"],
  [-110, "ETIMEDOUT", "connection timed out"], [-26, "ETXTBSY", "text file is busy"], [-18, "EXDEV", "cross-device link not permitted"],
  [-4094, "UNKNOWN", "unknown error"], [-4095, "EOF", "end of file"], [-6, "ENXIO", "no such device or address"],
  [-31, "EMLINK", "too many links"], [-112, "EHOSTDOWN", "host is down"], [-121, "EREMOTEIO", "remote I/O error"],
  [-25, "ENOTTY", "inappropriate ioctl for device"], [-4028, "EFTYPE", "inappropriate file type or format"],
  [-84, "EILSEQ", "illegal byte sequence"], [-94, "ESOCKTNOSUPPORT", "socket type not supported"], [-61, "ENODATA", "no data available"],
  [-49, "EUNATCH", "protocol driver not attached"],
  [-8, "ENOEXEC", "exec format error"],
];
const errnoNames: any = Object.fromEntries(uvErrors.map(([n, name]) => [String(n), name]));
export function getSystemErrorName(n: number): string {
  if (typeof n !== "number") throw argType("err", "of type number", n);
  if (n >= 0 || !Number.isInteger(n)) throw nodeError(RangeError, "ERR_OUT_OF_RANGE", 'The value of "err" is out of range. It must be a negative integer. Received ' + (Object.is(n, -0) ? "-0" : n));
  return errnoNames[String(n)] ?? "Unknown system error " + n;
}
export function getSystemErrorMap(): Map<number, [string, string]> {
  return new Map(uvErrors.map(([n, name, msg]) => [n, [name, msg]] as [number, [string, string]]));
}

export function stripVTControlCharacters(s: string): string {
  validateString(s, "str");
  return s.replace(/[\u001B\u009B][[\]()#;?]*(?:(?:(?:(?:;[-a-zA-Z\d\/#&.:=?%@~_]+)*|[a-zA-Z\d]+(?:;[-a-zA-Z\d\/#&.:=?%@~_]*)*)?\u0007)|(?:(?:\d{1,4}(?:;\d{0,4})*)?[\dA-PR-TZcf-ntqry=><~]))/g, "");
}

export function toUSVString(s: string): string {
  return String(s).toWellFormed();
}

// whether a stream is one styleText's validateStream accepts: a web ReadableStream or WritableStream, or a node stream
function isStreamLike(v: any): boolean {
  if (v === null || typeof v !== "object") return false;
  const G: any = globalThis;
  if ((typeof G.ReadableStream === "function" && v instanceof G.ReadableStream) || (typeof G.WritableStream === "function" && v instanceof G.WritableStream)) return true;
  return typeof v.pipe === "function" || typeof v.write === "function" || typeof v.on === "function";
}
// Node's shouldColorize: FORCE_COLOR set, its depth above 2 bits; else a terminal whose color depth (when it says) is above 2
function shouldColorize(stream: any): boolean {
  const env = (globalThis as any).process?.env ?? {};
  if (env.FORCE_COLOR !== undefined) return ["", "1", "true", "2", "3"].includes(env.FORCE_COLOR);
  return !!(stream && stream.isTTY && (typeof stream.getColorDepth === "function" ? stream.getColorDepth() > 2 : true));
}
const hexDigits = /^#([0-9a-f]{3}|[0-9a-f]{6})$/i;
// styleText(format, text, { validateStream, stream }): the formats' codes opened in order and closed in reverse; "none" nothing; a
// "#rgb" or "#rrggbb" colour 24-bit foreground, reopened after any close of the foreground colour inside the text
export function styleText(format: string | string[], text: string, options?: any): string {
  validateString(text, "text");
  if (options === undefined) options = {};
  validateObject(options, "options");
  const validateStream = options.validateStream === undefined ? true : options.validateStream;
  validateBoolean(validateStream, "options.validateStream");
  let stream = options.stream;
  if (stream === undefined) stream = (globalThis as any).process?.stdout;
  let skip = false;
  if (validateStream) {
    if (!isStreamLike(stream)) throw argType("options.stream", "an instance of ReadableStream, WritableStream, or Stream", stream);
    skip = !shouldColorize(stream);
  }
  let left = "";
  let right = "";
  let body = text;
  for (const key of Array.isArray(format) ? format : [format]) {
    if (key === "none") continue;
    let open: string;
    let close: string;
    const colors = (inspect as any).colors;
    if (typeof key === "string" && key[0] === "#" && hexDigits.test(key)) {
      let h = key.slice(1);
      if (h.length === 3) h = h[0] + h[0] + h[1] + h[1] + h[2] + h[2];
      open = "\x1b[38;2;" + parseInt(h.slice(0, 2), 16) + ";" + parseInt(h.slice(2, 4), 16) + ";" + parseInt(h.slice(4, 6), 16) + "m";
      close = "\x1b[39m";
      if (!skip) body = body.split(close).join(open);
    } else {
      const c = typeof key === "string" ? colors[key] : undefined;
      if (c == null) {
        const allowed = Object.keys(colors).map(k => "'" + k + "'").join(", ");
        throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The argument 'format' must be one of: " + allowed + ". Received " + inspect(key));
      }
      open = "\x1b[" + c[0] + "m";
      close = "\x1b[" + c[1] + "m";
    }
    if (skip) continue;
    left += open;
    right = close + right;
  }
  return skip ? text : left + body + right;
}

// util.isError (deprecated, Bun's and Node's): the value's @@toStringTag-aware class "Error", or an instance of Error; a revoked proxy
// throws as JavaScriptCore's does
export function isError(e: any): boolean {
  try {
    return Object.prototype.toString.call(e) === "[object Error]" || e instanceof Error;
  } catch (err: any) {
    if (err instanceof TypeError && /on a proxy that has been revoked$/.test(err.message)) {
      throw new TypeError("Proxy has already been revoked. No more operations are allowed to be performed on it");
    }
    throw err;
  }
}

export function isBuffer(v: any): boolean {
  return Buffer.isBuffer(v);
}

// util._extend (deprecated): the own enumerable properties of an object source copied onto the target
export function _extend(target: any, source: any): any {
  if (source === null || typeof source !== "object") return target;
  const keys = Object.keys(source);
  let i = keys.length;
  while (i--) target[keys[i]] = source[keys[i]];
  return target;
}

// util.getCallSites(frameCount = 10, options): the caller's frames as Node v26 shapes them, from the stack text (no call
// site objects here), the innermost first, this function's own frame left out
export function getCallSites(frameCount?: any, options?: any): any[] {
  if (typeof frameCount === "object" && frameCount !== null) {
    options = frameCount;
    frameCount = undefined;
  }
  if (frameCount === undefined) frameCount = 10;
  if (typeof frameCount !== "number") throw argType("frameCount", "of type number", frameCount);
  if (!Number.isInteger(frameCount) || frameCount < 1 || frameCount > 200) {
    throw nodeError(RangeError, "ERR_OUT_OF_RANGE", 'The value of "frameCount" is out of range. It must be >= 1 && <= 200. Received ' + frameCount);
  }
  if (options !== undefined) validateObject(options, "options");
  const E: any = Error;
  const limit = Object.getOwnPropertyDescriptor(E, "stackTraceLimit");
  const prepare = E.prepareStackTrace;
  let stack = "";
  try {
    if (limit && limit.writable) E.stackTraceLimit = frameCount + 1;
    stack = String(new Error().stack ?? "");
  } finally {
    if (limit && limit.writable) E.stackTraceLimit = limit.value;
    if (E.prepareStackTrace !== prepare) E.prepareStackTrace = prepare;
  }
  const sites: any[] = [];
  for (const line of stack.split("\n").slice(1)) {
    const m = /^\s*at (?:async )?(?:(.*?) \()?(.*?):(\d+):(\d+)\)?$/.exec(line);
    if (m === null) continue;
    sites.push({
      functionName: m[1] ?? "",
      scriptId: "0",
      scriptName: m[2],
      lineNumber: Number(m[3]),
      columnNumber: Number(m[4]),
      column: Number(m[4]),
    });
    if (sites.length === frameCount) break;
  }
  return sites;
}

// util.parseEnv(content): the dotenv text as an object (Node's parser: lines of KEY=VALUE, "export " dropped, # comments, quoted values
// single, double (with \n expanded) or backtick, a multi-line value inside its quotes), a String object accepted as Bun does
export function parseEnv(content: any): any {
  if (content instanceof String) content = content.toString();
  validateString(content, "content");
  const out: any = {};
  const store = (k: string, v: string) => Object.defineProperty(out, k, { value: v, writable: true, enumerable: true, configurable: true });
  const trim = (t: string) => t.replace(/^[ \t]+/, "").replace(/[ \t]+$/, "");
  let c = trim(content.replace(/\r/g, ""));
  while (c.length > 0) {
    if (c[0] === "\n" || c[0] === "#") {
      const nl = c.indexOf("\n");
      if (nl < 0) break;
      c = c.slice(nl + 1).replace(/^[ \t]+/, "");
      continue;
    }
    const eq = c.search(/[=\n]/);
    if (eq < 0) break;
    if (c[eq] === "\n") {
      c = c.slice(eq + 1).replace(/^[ \t]+/, "");
      continue;
    }
    let key = trim(c.slice(0, eq));
    c = c.slice(eq + 1);
    if (c.length === 0 || c[0] === "\n") {
      if (key.startsWith("export ")) key = key.slice(7);
      store(key, "");
      continue;
    }
    c = c.replace(/^[ \t]+/, "");
    if (key.length === 0) break;
    if (key.startsWith("export ")) key = key.slice(7);
    if (c.length === 0) {
      store(key, "");
      break;
    }
    const q = c[0];
    if (q === '"') {
      const close = c.indexOf('"', 1);
      if (close >= 0) {
        store(key, c.slice(1, close).replace(/\\n/g, "\n"));
        const nl = c.indexOf("\n", close + 1);
        c = nl >= 0 ? c.slice(nl + 1) : "";
        c = c.replace(/^[ \t]+/, "");
        continue;
      }
    }
    if (q === "'" || q === '"' || q === "`") {
      const close = c.indexOf(q, 1);
      if (close < 0) {
        const nl = c.indexOf("\n");
        if (nl >= 0) {
          store(key, c.slice(0, nl));
          c = c.slice(nl);
        } else {
          store(key, c);
          c = "";
        }
      } else {
        store(key, c.slice(1, close));
        const nl = c.indexOf("\n", close + 1);
        c = nl >= 0 ? c.slice(nl + 1) : "";
      }
    } else {
      const nl = c.indexOf("\n");
      let value = nl >= 0 ? c.slice(0, nl) : c;
      const hash = value.indexOf("#");
      if (hash >= 0) value = value.slice(0, hash);
      store(key, trim(value));
      c = nl >= 0 ? c.slice(nl + 1) : "";
    }
    c = c.replace(/^[ \t]+/, "");
  }
  return out;
}

// aborted(signal, resource): resolves when the signal aborts, as long as the resource is alive (it is held weakly: a collected resource
// never resolves it); the listener resists a stopImmediatePropagation (events.addAbortListener's)
const kResistStopPropagation = Symbol.for("nodejs.kResistStopPropagation");
export function aborted(signal: any, resource: any): Promise<void> {
  if (typeof (globalThis as any).AbortSignal !== "function" || !(signal instanceof (globalThis as any).AbortSignal)) throw argType("signal", "an instance of AbortSignal", signal);
  if (resource === null || (typeof resource !== "object" && typeof resource !== "function")) throw argType("resource", "of type object", resource);
  if (signal.aborted) return Promise.resolve();
  let settle: any;
  const promise = new Promise<void>((resolve) => {
    settle = resolve;
  });
  const weak = new WeakRef(resource);
  signal.addEventListener("abort", () => {
    if (weak.deref() !== undefined) settle();
  }, { once: true, [kResistStopPropagation]: true });
  return promise;
}

export function isArray(v: any): boolean {
  return Array.isArray(v);
}

export { inspect, format, formatWithOptions, parseArgs, MIMEType, MIMEParams };

// Bun.inspect hands util.inspect to a custom inspect function as its third argument, as Node's does
try {
  Object.defineProperty((globalThis as any).Bun.inspect, Symbol.for("arbace.inspect.util"), { value: inspect, configurable: true, writable: true });
} catch {}

const util: any = {
  inspect, format, formatWithOptions, promisify, callbackify, inherits, deprecate, debuglog, debug, isDeepStrictEqual,
  types, TextEncoder, TextDecoder, getSystemErrorName, getSystemErrorMap, stripVTControlCharacters, toUSVString,
  styleText, aborted, isArray, parseEnv, getCallSites, _extend, isBuffer,
  parseArgs, MIMEType, MIMEParams,
  isBoolean: (v: any) => typeof v === "boolean", isNull: (v: any) => v === null,
  isNullOrUndefined: (v: any) => v == null, isNumber: (v: any) => typeof v === "number",
  isString: (v: any) => typeof v === "string", isSymbol: (v: any) => typeof v === "symbol",
  isUndefined: (v: any) => v === undefined, isRegExp: types.isRegExp, isObject: (v: any) => v !== null && typeof v === "object",
  isDate: types.isDate, isError, isFunction: (v: any) => typeof v === "function",
  isPrimitive: (v: any) => v === null || (typeof v !== "object" && typeof v !== "function"),
};
export default util;
