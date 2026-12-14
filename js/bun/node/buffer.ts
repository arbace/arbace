// node:buffer (doc/js/SPEC.md §17.2's JS10.4) as Node's documentation states it (buffer.md): Buffer, a Uint8Array whose
// prototype is Buffer.prototype (made by a subclass of Uint8Array, so that Buffer itself stays callable as the deprecated
// Buffer(arg) is), its statics (alloc, allocUnsafe, from, concat, byteLength, compare, isBuffer, isEncoding,
// copyBytesFrom), its methods (toString, write, fill, copy, equals, compare, indexOf, includes, subarray and slice sharing
// the memory, the integer, float and BigInt reads and writes in both byte orders, swap16/32/64, toJSON) and the module's
// constants, atob, btoa, isUtf8, isAscii, transcode. The encodings' byte work is the native's (node_buffer.go). Arbace's
// own, from the documentation.
import bn from "arbace:native/buffer";
import zn from "arbace:native/zlib";
import bunurl from "arbace:native/bunurl";
import { argType, nodeError, outOfRange, validateNumber, validateString } from "arbace:layer/internal/errors";
import { inspect as utilInspect } from "arbace:layer/internal/inspect";

export const kMaxLength = 2 ** 32;
export const kStringMaxLength = 2 ** 29 - 24;
export const constants = { MAX_LENGTH: kMaxLength, MAX_STRING_LENGTH: kStringMaxLength };
export let INSPECT_MAX_BYTES = 50;

import { normalizeEncoding } from "arbace:layer/internal/encoding";

function encodingOf(enc: any): string {
  const e = normalizeEncoding(enc);
  if (e === undefined) throw nodeError(TypeError, "ERR_UNKNOWN_ENCODING", "Unknown encoding: " + enc);
  return e;
}

class FastBuffer extends Uint8Array {}

export function Buffer(this: any, arg: any, encOrOffset?: any, length?: any): any {
  if (typeof arg === "number") {
    if (typeof encOrOffset === "string") throw argType("string", "of type string", arg);
    return Buffer.alloc(arg);
  }
  return Buffer.from(arg, encOrOffset, length);
}

Buffer.prototype = FastBuffer.prototype;
Object.defineProperty(Buffer.prototype, "constructor", { value: Buffer, writable: true, configurable: true });
Object.setPrototypeOf(Buffer, Uint8Array);
(Buffer as any).poolSize = 8192;

const B: any = Buffer;

function wrap(ab: ArrayBuffer, off = 0, len?: number): any {
  return new FastBuffer(ab, off, len === undefined ? ab.byteLength - off : len);
}

function checkSize(size: any): void {
  if (typeof size !== "number") throw argType("size", "of type number", size);
  if (!(size >= 0 && size <= kMaxLength)) throw outOfRange("size", ">= 0 && <= " + kMaxLength, size);
}

B.alloc = function alloc(size: number, fill?: any, enc?: any): any {
  checkSize(size);
  const b = new FastBuffer(size);
  if (fill !== undefined && fill !== 0 && size > 0) b.fill(fill, 0, b.length, enc);
  return b;
};
B.allocUnsafe = function allocUnsafe(size: number): any {
  checkSize(size);
  return new FastBuffer(size);
};
B.allocUnsafeSlow = B.allocUnsafe;

B.from = function from(value: any, encOrOffset?: any, length?: any): any {
  if (typeof value === "string") return fromString(value, encOrOffset);
  if (typeof value === "object" && value !== null) {
    if (value instanceof ArrayBuffer || (typeof SharedArrayBuffer !== "undefined" && value instanceof SharedArrayBuffer) || Object.prototype.toString.call(value) === "[object ArrayBuffer]") {
      const off = encOrOffset === undefined ? 0 : Math.trunc(Number(encOrOffset)) || 0;
      const max = value.byteLength - off;
      if (off > value.byteLength || off < 0) throw nodeError(RangeError, "ERR_BUFFER_OUT_OF_BOUNDS", '"offset" is outside of buffer bounds');
      let len = max;
      if (length !== undefined) {
        len = Math.trunc(Number(length)) || 0;
        if (len > max) throw nodeError(RangeError, "ERR_BUFFER_OUT_OF_BOUNDS", '"length" is outside of buffer bounds');
        if (len < 0) len = 0;
      }
      return new FastBuffer(value, off, len);
    }
    const prim = value.valueOf && value.valueOf();
    if (prim != null && prim !== value && (typeof prim === "string" || typeof prim === "object")) return B.from(prim, encOrOffset, length);
    if (ArrayBuffer.isView(value) && !(value instanceof DataView)) {
      const src = value as any;
      const b = new FastBuffer(src.length);
      Uint8Array.prototype.set.call(b, src); // each element converted as a store would (mod 256), in one native copy
      return b;
    }
    if (typeof value.length === "number" || Array.isArray(value)) return fromArrayLike(value);
    if (value.type === "Buffer" && Array.isArray(value.data)) return fromArrayLike(value.data);
    if (typeof value[Symbol.toPrimitive] === "function") {
      const p = value[Symbol.toPrimitive]("string");
      if (typeof p === "string") return fromString(p, encOrOffset);
    }
  }
  throw argType("first argument", "of type string or an instance of Buffer, ArrayBuffer, or Array or an Array-like Object", value);
};

function fromArrayLike(a: any): any {
  const n = a.length > 0 ? a.length >>> 0 : 0;
  const b = new FastBuffer(n);
  for (let i = 0; i < n; i++) b[i] = a[i];
  return b;
}

function fromString(s: string, enc: any): any {
  return wrap(bn.encode(s, encodingOf(enc)));
}

B.of = function of(...items: number[]): any {
  return fromArrayLike(items);
};

B.copyBytesFrom = function copyBytesFrom(view: any, offset = 0, length?: number): any {
  if (!ArrayBuffer.isView(view) || view instanceof DataView) throw argType("view", "an instance of TypedArray", view);
  const v = view as any;
  const end = length === undefined ? v.length : Math.min(v.length, offset + length);
  const part = v.subarray(Math.min(offset, v.length), end);
  return wrap(new Uint8Array(part.buffer, part.byteOffset, part.byteLength).slice().buffer);
};

B.isBuffer = function isBuffer(b: any): boolean {
  return b instanceof Buffer;
};

B.isEncoding = function isEncoding(e: any): boolean {
  return typeof e === "string" && e !== "" && normalizeEncoding(e) !== undefined;
};

B.byteLength = function byteLength(s: any, enc?: any): number {
  if (typeof s !== "string") {
    if (ArrayBuffer.isView(s) || s instanceof ArrayBuffer || Object.prototype.toString.call(s).endsWith("ArrayBuffer]")) return s.byteLength;
    throw argType("string", "of type string or an instance of Buffer or ArrayBuffer", s);
  }
  return bn.byteLength(s, normalizeEncoding(enc) ?? "utf8");
};

function isU8(v: any): boolean {
  return v instanceof Uint8Array;
}

B.compare = function compare(a: any, b: any): number {
  if (!isU8(a)) throw argType("buf1", "an instance of Buffer or Uint8Array", a);
  if (!isU8(b)) throw argType("buf2", "an instance of Buffer or Uint8Array", b);
  return cmp(a, 0, a.length, b, 0, b.length);
};

// the ranges' bytes compared in one native call (zlib's natives hold it: a 168 MB buffer is compared in zlib.test.js)
function cmp(a: any, as: number, ae: number, b: any, bs: number, be: number): number {
  return zn.compare(a, as, ae, b, bs, be);
}

B.concat = function concat(list: any, total?: number): any {
  if (!Array.isArray(list)) throw argType("list", "an instance of Array", list);
  if (list.length === 0) return new FastBuffer(0);
  if (total === undefined) {
    total = 0;
    for (let i = 0; i < list.length; i++) {
      if (!isU8(list[i])) throw argType("list[" + i + "]", "an instance of Buffer or Uint8Array", list[i]);
      total += list[i].length;
    }
  } else validateOffset(total, "length");
  const b = new FastBuffer(total);
  let pos = 0;
  for (let i = 0; i < list.length; i++) {
    const x = list[i];
    if (!isU8(x)) throw argType("list[" + i + "]", "an instance of Buffer or Uint8Array", x);
    if (pos + x.length > total) {
      b.set(x.subarray(0, total - pos), pos);
      pos = total;
      break;
    }
    b.set(x, pos);
    pos += x.length;
  }
  if (pos < total) b.fill(0, pos);
  return b;
};

function validateOffset(v: any, name: string, min = 0, max = Number.MAX_SAFE_INTEGER): void {
  if (typeof v !== "number") throw argType(name, "of type number", v);
  if (!Number.isInteger(v)) throw outOfRange(name, "an integer", v);
  if (v < min || v > max) throw outOfRange(name, ">= " + min + " && <= " + max, v);
}

const P: any = Buffer.prototype;

Object.defineProperty(P, "parent", {
  enumerable: true,
  configurable: true,
  get() {
    return this instanceof Buffer ? this.buffer : undefined;
  },
});
Object.defineProperty(P, "offset", {
  enumerable: true,
  configurable: true,
  get() {
    return this instanceof Buffer ? this.byteOffset : undefined;
  },
});

function clampRange(len: number, start: any, end: any): [number, number] {
  let s = start === undefined ? 0 : Math.trunc(Number(start)) || 0;
  let e = end === undefined ? len : Math.trunc(Number(end));
  if (Number.isNaN(e)) e = 0;
  if (s < 0) s = 0;
  if (e > len) e = len;
  if (s >= e) return [0, 0];
  return [s, e];
}

P.toString = function toString(enc?: any, start?: any, end?: any): string {
  if (arguments.length === 0) return bn.decode(this, "utf8");
  const e = encodingOf(enc);
  const [s, t] = clampRange(this.length, start, end);
  if (s === 0 && t === 0) return "";
  return bn.decode(this.subarray(s, t), e);
};
P.toLocaleString = P.toString;

for (const e of ["utf8", "latin1", "ascii", "hex", "base64", "base64url", "ucs2", "utf16le"]) {
  const n = e === "ucs2" ? "ucs2" : e;
  P[n + "Slice"] = function (start?: number, end?: number) {
    return bn.decode(Uint8Array.prototype.subarray.call(this, start ?? 0, end ?? this.length), encodingOf(e));
  };
  P[n + "Write"] = function (s: string, offset = 0, length?: number) {
    return this.write(s, offset, length ?? this.length - offset, e);
  };
}

P.toJSON = function toJSON(): any {
  return { type: "Buffer", data: Array.from(this) };
};

P.equals = function equals(other: any): boolean {
  if (!isU8(other)) throw argType("otherBuffer", "an instance of Buffer or Uint8Array", other);
  if (this === other) return true;
  if (this.length !== other.length) return false;
  return cmp(this, 0, this.length, other, 0, other.length) === 0;
};

P.compare = function compare(target: any, ts?: any, te?: any, ss?: any, se?: any): number {
  if (!isU8(target)) throw argType("target", "an instance of Buffer or Uint8Array", target);
  const opt = (v: any, name: string, def: number, max: number) => {
    if (v === undefined) return def;
    validateOffset(v, name, 0, max);
    return v;
  };
  ts = opt(ts, "targetStart", 0, kMaxLength);
  te = opt(te, "targetEnd", target.length, target.length);
  ss = opt(ss, "sourceStart", 0, kMaxLength);
  se = opt(se, "sourceEnd", this.length, this.length);
  if (ss >= se) return ts >= te ? 0 : -1;
  if (ts >= te) return 1;
  return cmp(this, ss, se, target, ts, te);
};

P.copy = function copy(target: any, ts?: any, ss?: any, se?: any): number {
  if (!isU8(target)) throw argType("target", "an instance of Buffer or Uint8Array", target);
  const num = (v: any, name: string, def: number) => {
    if (v === undefined) return def;
    const n = Math.trunc(Number(v));
    if (Number.isNaN(n)) return def;
    if (n < 0) throw outOfRange(name, ">= 0", v);
    return n;
  };
  ts = num(ts, "targetStart", 0);
  ss = num(ss, "sourceStart", 0);
  se = num(se, "sourceEnd", this.length);
  if (ss > this.length) throw outOfRange("sourceStart", ">= 0 && <= " + this.length, ss);
  if (se > this.length) se = this.length;
  if (ts >= target.length || ss >= se) return 0;
  const n = Math.min(se - ss, target.length - ts);
  target.set(Uint8Array.prototype.subarray.call(this, ss, ss + n), ts);
  return n;
};

P.write = function write(s: string, offset?: any, length?: any, enc?: any): number {
  validateString(s, "string");
  if (typeof offset === "string") {
    enc = offset;
    offset = 0;
    length = this.length;
  } else if (typeof length === "string") {
    enc = length;
    length = undefined;
  }
  if (offset === undefined) offset = 0;
  else validateOffset(offset, "offset", 0, this.length);
  const rem = this.length - offset;
  if (length === undefined) length = rem;
  else {
    validateOffset(length, "length", 0, this.length);
    if (length > rem) length = rem;
  }
  if (s.length === 0 || length === 0) {
    encodingOf(enc);
    return 0;
  }
  return bn.write(this.subarray(offset, offset + length), s, encodingOf(enc));
};

P.fill = function fill(value: any, offset?: any, end?: any, enc?: any): any {
  if (typeof offset === "string") {
    enc = offset;
    offset = 0;
    end = this.length;
  } else if (typeof end === "string") {
    enc = end;
    end = this.length;
  }
  if (offset === undefined) offset = 0;
  else validateOffset(offset, "offset", 0);
  if (end === undefined) end = this.length;
  else validateOffset(end, "end", 0, this.length);
  if (offset > this.length) throw outOfRange("offset", ">= 0 && <= " + this.length, offset);
  if (offset >= end) return this;
  let bytes: any;
  if (typeof value === "string") {
    const e = encodingOf(enc);
    if (value.length === 1 && e === "utf8" && value.charCodeAt(0) < 128) {
      Uint8Array.prototype.fill.call(this, value.charCodeAt(0), offset, end);
      return this;
    }
    bytes = new Uint8Array(bn.encode(value, e));
    if (bytes.length === 0) {
      if (value.length === 0) {
        Uint8Array.prototype.fill.call(this, 0, offset, end);
        return this;
      }
      throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The argument 'value' is invalid. Received '" + value + "'");
    }
  } else if (typeof value === "number") {
    Uint8Array.prototype.fill.call(this, value & 255, offset, end);
    return this;
  } else if (typeof value === "boolean") {
    Uint8Array.prototype.fill.call(this, Number(value), offset, end);
    return this;
  } else if (isU8(value) || ArrayBuffer.isView(value)) {
    bytes = new Uint8Array(value.buffer, value.byteOffset, value.byteLength);
    if (bytes.length === 0) throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The argument 'value' is invalid. Received " + utilInspect(value));
  } else {
    Uint8Array.prototype.fill.call(this, Number(value) & 255, offset, end);
    return this;
  }
  // the pattern written once, then the filled part copied after itself, doubling (a byte at a time took seconds a few MiB)
  const len = end - offset, n = bytes.length;
  if (bytes.buffer === this.buffer) bytes = bytes.slice();
  Uint8Array.prototype.set.call(this, n <= len ? bytes : bytes.subarray(0, len), offset);
  for (let f = n < len ? n : len; f < len; ) {
    const k = f < len - f ? f : len - f;
    Uint8Array.prototype.copyWithin.call(this, offset + f, offset, offset + k);
    f += k;
  }
  return this;
};

function needleOf(v: any, enc: any): any {
  if (typeof v === "string") return new Uint8Array(bn.encode(v, encodingOf(enc)));
  if (isU8(v)) return v;
  if (typeof v === "number") return null;
  throw argType("value", "one of type number or string or an instance of Buffer or Uint8Array", v);
}

function search(buf: any, value: any, byteOffset: any, enc: any, dir: boolean): number {
  if (typeof byteOffset === "string") {
    enc = byteOffset;
    byteOffset = undefined;
  }
  let off = byteOffset === undefined ? (dir ? 0 : buf.length) : +byteOffset;
  if (Number.isNaN(off)) off = dir ? 0 : buf.length;
  off = Math.trunc(off);
  if (off < 0) off = buf.length + off;
  const n = needleOf(value, enc);
  if (n === null) {
    const byte = ((value % 256) + 256) % 256;
    if (dir) {
      for (let i = Math.max(off, 0); i < buf.length; i++) if (buf[i] === byte) return i;
    } else {
      for (let i = Math.min(off, buf.length - 1); i >= 0; i--) if (buf[i] === byte) return i;
    }
    return -1;
  }
  if (n.length === 0) {
    if (dir) return off > buf.length ? buf.length : Math.max(off, 0);
    return Math.min(Math.max(off, 0), buf.length);
  }
  if (dir) {
    for (let i = Math.max(off, 0); i + n.length <= buf.length; i++) {
      let j = 0;
      while (j < n.length && buf[i + j] === n[j]) j++;
      if (j === n.length) return i;
    }
  } else {
    for (let i = Math.min(off, buf.length - n.length); i >= 0; i--) {
      let j = 0;
      while (j < n.length && buf[i + j] === n[j]) j++;
      if (j === n.length) return i;
    }
  }
  return -1;
}

P.indexOf = function indexOf(v: any, off?: any, enc?: any): number {
  return search(this, v, off, enc, true);
};
P.lastIndexOf = function lastIndexOf(v: any, off?: any, enc?: any): number {
  return search(this, v, off, enc, false);
};
P.includes = function includes(v: any, off?: any, enc?: any): boolean {
  return search(this, v, off, enc, true) !== -1;
};

P.subarray = function subarray(start?: number, end?: number): any {
  return Uint8Array.prototype.subarray.call(this, start, end);
};
P.slice = function slice(start?: number, end?: number): any {
  return Uint8Array.prototype.subarray.call(this, start, end);
};

function swap(this: any, size: number, name: string): any {
  if (this.length % size !== 0) throw nodeError(RangeError, "ERR_INVALID_BUFFER_SIZE", "Buffer size must be a multiple of " + size * 8 + "-bits");
  for (let i = 0; i < this.length; i += size) {
    for (let a = i, b = i + size - 1; a < b; a++, b--) {
      const t = this[a];
      this[a] = this[b];
      this[b] = t;
    }
  }
  void name;
  return this;
}
P.swap16 = function () {
  return swap.call(this, 2, "16");
};
P.swap32 = function () {
  return swap.call(this, 4, "32");
};
P.swap64 = function () {
  return swap.call(this, 8, "64");
};

// The reads and writes: offset checked as Node checks it (a number, an integer, within the buffer), values within the
// type's range; through a DataView over the buffer's bytes.
function view(b: any): DataView {
  return new DataView(b.buffer, b.byteOffset, b.byteLength);
}

function checkRead(b: any, offset: any, size: number): number {
  if (offset === undefined) offset = 0;
  if (typeof offset !== "number") throw argType("offset", "of type number", offset);
  if (!Number.isInteger(offset)) throw outOfRange("offset", "an integer", offset);
  if (b.length - size < 0) throw nodeError(RangeError, "ERR_BUFFER_OUT_OF_BOUNDS", "Attempt to access memory outside buffer bounds");
  if (offset < 0 || offset > b.length - size) throw outOfRange("offset", ">= 0 and <= " + (b.length - size), offset);
  return offset;
}

function checkValue(v: any, min: any, max: any, name: string, big: boolean, bytes: number): void {
  if (big ? typeof v !== "bigint" : typeof v !== "number") throw argType("value", big ? "of type bigint" : "of type number", v);
  if (v > max || v < min) {
    let range: string;
    if (big) {
      const n = BigInt(bytes * 8);
      range = min === 0n ? ">= 0n and < 2n ** " + n + "n" : ">= -(2n ** " + (n - 1n) + "n) and < 2n ** " + (n - 1n) + "n";
    } else if (bytes > 4 || (bytes === 4 && false)) {
      const n = bytes * 8;
      range = min === 0 ? ">= 0 and < 2 ** " + n : ">= -(2 ** " + (n - 1) + ") and < 2 ** " + (n - 1);
    } else if (bytes > 2 && (max > 2 ** 31 || min < -(2 ** 31))) {
      range = min === 0 ? ">= 0 and < 2 ** " + bytes * 8 : ">= -(2 ** " + (bytes * 8 - 1) + ") and < 2 ** " + (bytes * 8 - 1);
    } else range = ">= " + min + " and <= " + max;
    throw outOfRange(name, range, v);
  }
}

const ints: [string, number, boolean][] = [["8", 1, false], ["16", 2, false], ["32", 4, false]];
for (const [bits, size] of ints) {
  for (const signed of [false, true]) {
    for (const le of size === 1 ? [true] : [true, false]) {
      const suffix = size === 1 ? "" : le ? "LE" : "BE";
      const get = "get" + (signed ? "Int" : "Uint") + bits;
      const set = "set" + (signed ? "Int" : "Uint") + bits;
      const min = signed ? -(2 ** (size * 8 - 1)) : 0;
      const max = signed ? 2 ** (size * 8 - 1) - 1 : 2 ** (size * 8) - 1;
      const rd = function (this: any, offset?: any) {
        const o = checkRead(this, offset, size);
        return (view(this) as any)[get](o, le);
      };
      const wr = function (this: any, value: any, offset?: any) {
        checkValue(value, min, max, "value", false, size);
        const o = checkRead(this, offset, size);
        (view(this) as any)[set](o, value, le);
        return o + size;
      };
      for (const U of signed ? ["Int"] : ["UInt", "Uint"]) {
        P["read" + U + bits + suffix] = rd;
        P["write" + U + bits + suffix] = wr;
      }
    }
  }
}

for (const [name, size, getter] of [["Float", 4, "Float32"], ["Double", 8, "Float64"]] as [string, number, string][]) {
  for (const le of [true, false]) {
    const suffix = le ? "LE" : "BE";
    P["read" + name + suffix] = function (offset?: any) {
      const o = checkRead(this, offset, size);
      return (view(this) as any)["get" + getter](o, le);
    };
    P["write" + name + suffix] = function (value: any, offset?: any) {
      if (typeof value !== "number") throw argType("value", "of type number", value);
      const o = checkRead(this, offset, size);
      (view(this) as any)["set" + getter](o, value, le);
      return o + size;
    };
  }
}

for (const signed of [false, true]) {
  for (const le of [true, false]) {
    const suffix = le ? "LE" : "BE";
    const min = signed ? -(2n ** 63n) : 0n;
    const max = signed ? 2n ** 63n - 1n : 2n ** 64n - 1n;
    const rd = function (this: any, offset?: any) {
      const o = checkRead(this, offset, 8);
      return signed ? view(this).getBigInt64(o, le) : view(this).getBigUint64(o, le);
    };
    const wr = function (this: any, value: any, offset?: any) {
      checkValue(value, min, max, "value", true, 8);
      const o = checkRead(this, offset, 8);
      if (signed) view(this).setBigInt64(o, value, le);
      else view(this).setBigUint64(o, value, le);
      return o + 8;
    };
    for (const U of signed ? ["BigInt64"] : ["BigUInt64", "BigUint64"]) {
      P["read" + U + suffix] = rd;
      P["write" + U + suffix] = wr;
    }
  }
}

function checkByteLength(n: any): void {
  if (typeof n !== "number") throw argType("byteLength", "of type number", n);
  if (!Number.isInteger(n)) throw outOfRange("byteLength", "an integer", n);
  if (n < 1 || n > 6) throw outOfRange("byteLength", ">= 1 and <= 6", n);
}

for (const signed of [false, true]) {
  for (const le of [true, false]) {
    const suffix = le ? "LE" : "BE";
    const rd = function (this: any, offset: any, byteLength: any) {
      if (offset === undefined) throw argType("offset", "of type number", offset);
      checkByteLength(byteLength);
      const o = checkRead(this, offset, byteLength);
      let v = 0;
      for (let i = 0; i < byteLength; i++) {
        const byte = this[le ? o + byteLength - 1 - i : o + i];
        v = v * 256 + byte;
      }
      if (signed && v >= 2 ** (byteLength * 8 - 1)) v -= 2 ** (byteLength * 8);
      return v;
    };
    const wr = function (this: any, value: any, offset: any, byteLength: any) {
      if (offset === undefined) throw argType("offset", "of type number", offset);
      checkByteLength(byteLength);
      const bits = byteLength * 8;
      const min = signed ? -(2 ** (bits - 1)) : 0;
      const max = signed ? 2 ** (bits - 1) - 1 : 2 ** bits - 1;
      checkValue(value, min, max, "value", false, byteLength);
      const o = checkRead(this, offset, byteLength);
      let v = value < 0 ? value + 2 ** bits : value;
      for (let i = 0; i < byteLength; i++) {
        this[le ? o + i : o + byteLength - 1 - i] = v % 256;
        v = Math.floor(v / 256);
      }
      return o + byteLength;
    };
    for (const U of signed ? ["Int"] : ["UInt", "Uint"]) {
      P["read" + U + suffix] = rd;
      P["write" + U + suffix] = wr;
    }
  }
}

P[Symbol.for("nodejs.util.inspect.custom")] = function (_depth: number, opts: any) {
  const max = INSPECT_MAX_BYTES;
  const n = Math.min(max, this.length);
  let s = "";
  for (let i = 0; i < n; i++) s += (i ? " " : "") + this[i].toString(16).padStart(2, "0");
  if (this.length > max) s += " ... " + (this.length - max) + " more byte" + (this.length - max > 1 ? "s" : "");
  const extras = Object.keys(this).filter((k) => !/^\d+$/.test(k));
  if (extras.length) {
    const parts = extras.map((k) => k + ": " + utilInspect(this[k], Object.assign({}, opts, { depth: (opts?.depth ?? 2) - 1 })));
    s += (s ? ", " : "") + parts.join(", ");
  }
  return "<" + (this.constructor?.name ?? "Buffer") + (s ? " " + s : "") + ">";
};
P.inspect = P[Symbol.for("nodejs.util.inspect.custom")];

export function SlowBuffer(size: number): any {
  return B.allocUnsafeSlow(size);
}
SlowBuffer.prototype = P;

// atob and btoa are the realm's (the WHATWG globals, JS10.6's, as Node's buffer.atob is globalThis.atob); the layer's below
// only without them.
function layerAtob(input: any): string {
  if (arguments.length === 0) throw argType("input", "of type string", undefined);
  const s = String(input).replace(/[\t\n\f\r ]/g, "");
  if (s.length % 4 === 1 || /[^A-Za-z0-9+/=]/.test(s) || /=[^=]/.test(s) || (s.length % 4 === 0 && /===$/.test(s))) {
    const e: any = new Error("The string to be decoded is not correctly encoded.");
    e.name = "InvalidCharacterError";
    e.code = 5;
    throw e;
  }
  return bn.decode(new Uint8Array(bn.encode(s, "base64")), "latin1");
}

function layerBtoa(input: any): string {
  if (arguments.length === 0) throw argType("input", "of type string", undefined);
  const s = String(input);
  for (let i = 0; i < s.length; i++) {
    if (s.charCodeAt(i) > 255) {
      const e: any = new Error("Invalid character");
      e.name = "InvalidCharacterError";
      e.code = 5;
      throw e;
    }
  }
  return bn.decode(new Uint8Array(bn.encode(s, "latin1")), "base64");
}

export const atob: (input: any) => string = (globalThis as any).atob ?? layerAtob;
export const btoa: (input: any) => string = (globalThis as any).btoa ?? layerBtoa;

export function isUtf8(input: any): boolean {
  if (!ArrayBuffer.isView(input) && !(input instanceof ArrayBuffer)) throw argType("input", "an instance of ArrayBuffer, Buffer, or TypedArray", input);
  return bn.isUtf8(input);
}

export function isAscii(input: any): boolean {
  if (!ArrayBuffer.isView(input) && !(input instanceof ArrayBuffer)) throw argType("input", "an instance of ArrayBuffer, Buffer, or TypedArray", input);
  return bn.isAscii(input);
}

export function transcode(source: any, from: string, to: string): any {
  if (!isU8(source)) throw argType("source", "an instance of Buffer or Uint8Array", source);
  const f = normalizeEncoding(from), t = normalizeEncoding(to);
  if (!f || !t || !["utf8", "utf16le", "latin1", "ascii"].includes(f) || !["utf8", "utf16le", "latin1", "ascii"].includes(t)) {
    const e: any = new Error("Unable to transcode Buffer [U_ILLEGAL_ARGUMENT_ERROR]");
    e.code = "U_ILLEGAL_ARGUMENT_ERROR";
    e.errno = 1;
    throw e;
  }
  let s = bn.decode(source, f) as string;
  if (t === "latin1" || t === "ascii") s = s.replace(/[^\u0000-ÿ]/g, "?");
  return wrap(bn.encode(s, t));
}

export const Blob = (globalThis as any).Blob;
export const File = (globalThis as any).File;

// resolveObjectURL(id): the Blob URL.createObjectURL registered under id, else undefined (the host keeps the record, JS10.14)
export function resolveObjectURL(id: any): any {
  if (typeof id === "string" && !id.startsWith("blob:")) return undefined;
  return bunurl.resolve(id);
}

const mod: any = {
  Buffer, SlowBuffer, kMaxLength, kStringMaxLength, constants, INSPECT_MAX_BYTES, atob, btoa, isUtf8, isAscii, transcode,
  Blob, File, resolveObjectURL,
};
Object.defineProperty(mod, "INSPECT_MAX_BYTES", {
  enumerable: true,
  get: () => INSPECT_MAX_BYTES,
  set: (v: number) => {
    validateNumber(v, "INSPECT_MAX_BYTES", 0);
    INSPECT_MAX_BYTES = v;
  },
});
export default mod;
