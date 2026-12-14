// node:crypto (doc/js/SPEC.md §17.2's JS10.4) as Node's documentation states it (crypto.md): createHash (with copy and
// SHAKE's outputLength) and hash, createHmac, randomBytes, randomFill(Sync), randomInt, randomUUID, getRandomValues,
// pbkdf2(Sync), hkdf(Sync), timingSafeEqual, createCipheriv and createDecipheriv for AES (ECB, CBC, CTR, CFB, OFB, GCM;
// auto padding, AAD and the tag), getHashes, getCiphers, constants. The work is Go's crypto (the native, node_crypto.go).
// crypto.subtle and webcrypto are JS10.6's objects; the asymmetric keys, signatures, Diffie-Hellman and scrypt are not
// provided: each is refused by name. Arbace's own, from the documentation. JS11.4e: scrypt, Argon2, ECDH, Diffie-Hellman,
// PKCS#1 v1.5 and raw RSA, generatePrime and checkPrime (the natives' kdf.go, written from their RFCs).
import cn from "arbace:native/crypto";
import web from "arbace:native/web";
import hn from "arbace:native/bunhash";
import { Buffer } from "node:buffer";
import { StringDecoder } from "node:string_decoder";
import { Transform, Writable } from "node:stream";
import { argType, argValue, getSyntheticLimit, nodeError, outOfRange, validateFunction, validateInteger } from "arbace:layer/internal/errors";
import { normalizeEncoding } from "arbace:layer/internal/encoding";
import { X509Certificate as X509 } from "arbace:layer/internal/x509";
import { deprecate } from "node:util";

const g: any = globalThis;

// secretOf holds each secret KeyObject's bytes (JS11.4a), which bytes() takes wherever a key is accepted.
const secretOf = new WeakMap<object, Uint8Array>();

function bytes(data: any, enc?: any, name = "data"): Uint8Array {
  // JS11.4o: an odd-length hex string is refused, as Node's getArrayBufferOrView refuses it
  if (typeof data === "string" && enc === "hex" && data.length % 2 !== 0) throw argValue("encoding", enc, "is invalid for data of length " + data.length);
  if (typeof data === "string") return Buffer.from(data, enc === "buffer" ? "utf8" : enc ?? "utf8");
  if (data instanceof ArrayBuffer) return new Uint8Array(data);
  // a view over a detached buffer is empty input (JS11.4o)
  if (ArrayBuffer.isView(data)) return data.byteLength === 0 ? new Uint8Array(0) : new Uint8Array(data.buffer, data.byteOffset, data.byteLength);
  const secret = data !== null && typeof data === "object" ? secretOf.get(data) : undefined;
  if (secret !== undefined) return secret;
  throw argType(name, "of type string or an instance of ArrayBuffer, Buffer, TypedArray, or DataView", data);
}

function out(b: ArrayBuffer | Uint8Array, enc?: any): any {
  const buf = Buffer.from(b instanceof ArrayBuffer ? b : b.buffer, b instanceof ArrayBuffer ? 0 : b.byteOffset, b.byteLength);
  if (enc === undefined || enc === "buffer") return buf;
  if (normalizeEncoding(enc) === undefined) throw nodeError(TypeError, "ERR_UNKNOWN_ENCODING", "Unknown encoding: " + enc);
  return buf.toString(enc);
}

function concat(parts: Uint8Array[]): Uint8Array {
  return Buffer.concat(parts);
}

// digestName is a hash name as Bun's createHash takes it (JS10.13), its canonical name: the SHAKEs' hyphened spellings,
// rmd160 for ripemd160, the RSA- forms of SHA-1 and SHA-2 for their digest; the digests of Bun.CryptoHasher beyond Go's
// (ripemd160, blake2b512, blake2s256: the natives bunhash) and md5-sha1 (MD5's digest then SHA-1's, TLS 1.1's); and
// undefined for the names Bun refuses (BoringSSL's table): the WithRSAEncryption and id-rsassa forms, the RSA- forms of
// MD5, SHA-3 and SHA-512/t, ssl3-md5 and ssl3-sha1.
const bunOnly = new Set(["ripemd160", "blake2b512", "blake2s256", "md5-sha1", "md4", "blake2b256"]);
function digestName(alg: string): string | undefined {
  let n = alg.toLowerCase();
  const shake = /^shake-?(128|256)$/.exec(n);
  if (shake) return "shake" + shake[1];
  if (n === "rmd160") n = "ripemd160";
  if (n === "sha128") n = "sha1";
  n = n.replace(/^sha-?512[_/]?(224|256)$/, "sha512-$1");
  if (/withrsa(encryption)?$|^id-rsassa|^ssl3-/.test(n)) return undefined;
  if (n.startsWith("rsa-")) {
    n = n.slice(4);
    if (!/^sha(1|224|256|384|512)$/.test(n)) return undefined;
  }
  if (bunOnly.has(n)) return n;
  return cn.hasHash(n) ? n : undefined;
}
// md4 is RFC 1320's MD4 (JS11.4a): Go's std has none, and Node's createHash and Bun's take it.
function md4(data: Uint8Array): Uint8Array {
  const n = data.length, padded = ((n + 8) >>> 6) + 1 << 6;
  const m = new Uint8Array(padded);
  m.set(data);
  m[n] = 0x80;
  const bits = n * 8;
  const dv = new DataView(m.buffer);
  dv.setUint32(padded - 8, bits >>> 0, true);
  dv.setUint32(padded - 4, Math.floor(bits / 2 ** 32), true);
  let a = 0x67452301, b = 0xefcdab89, c = 0x98badcfe, d = 0x10325476;
  const rotl = (x: number, s: number) => (x << s) | (x >>> (32 - s));
  const x = new Array<number>(16);
  for (let off = 0; off < padded; off += 64) {
    for (let i = 0; i < 16; i++) x[i] = dv.getUint32(off + i * 4, true);
    const [aa, bb, cc, dd] = [a, b, c, d];
    const f = (p: number, q: number, r: number) => (p & q) | (~p & r);
    const g2 = (p: number, q: number, r: number) => (p & q) | (p & r) | (q & r);
    const h = (p: number, q: number, r: number) => p ^ q ^ r;
    for (const i of [0, 4, 8, 12]) {
      a = rotl((a + f(b, c, d) + x[i]) | 0, 3);
      d = rotl((d + f(a, b, c) + x[i + 1]) | 0, 7);
      c = rotl((c + f(d, a, b) + x[i + 2]) | 0, 11);
      b = rotl((b + f(c, d, a) + x[i + 3]) | 0, 19);
    }
    for (const i of [0, 1, 2, 3]) {
      a = rotl((a + g2(b, c, d) + x[i] + 0x5a827999) | 0, 3);
      d = rotl((d + g2(a, b, c) + x[i + 4] + 0x5a827999) | 0, 5);
      c = rotl((c + g2(d, a, b) + x[i + 8] + 0x5a827999) | 0, 9);
      b = rotl((b + g2(c, d, a) + x[i + 12] + 0x5a827999) | 0, 13);
    }
    for (const i of [0, 2, 1, 3]) {
      a = rotl((a + h(b, c, d) + x[i] + 0x6ed9eba1) | 0, 3);
      d = rotl((d + h(a, b, c) + x[i + 8] + 0x6ed9eba1) | 0, 9);
      c = rotl((c + h(d, a, b) + x[i + 4] + 0x6ed9eba1) | 0, 11);
      b = rotl((b + h(c, d, a) + x[i + 12] + 0x6ed9eba1) | 0, 15);
    }
    a = (a + aa) | 0;
    b = (b + bb) | 0;
    c = (c + cc) | 0;
    d = (d + dd) | 0;
  }
  const o = new Uint8Array(16);
  const ov = new DataView(o.buffer);
  [a, b, c, d].forEach((w, i) => ov.setUint32(i * 4, w >>> 0, true));
  return o;
}

function digestOf(name: string, data: Uint8Array, outLen: number): ArrayBuffer | Uint8Array {
  if (name === "md4") return md4(data);
  if (name === "blake2b256") return ck.blake2b(data, 32, new Uint8Array(0));
  if (name === "md5-sha1") return concat([new Uint8Array(cn.hash("md5", data, 0)), new Uint8Array(cn.hash("sha1", data, 0))]);
  if (bunOnly.has(name)) return hn.digest(name, data);
  // JS11.4o: an outputLength of 0 is an empty SHAKE digest (outLen -1: none given, the default length)
  if (outLen === 0 && /^shake/.test(name)) return new Uint8Array(0);
  return cn.hash(name, data, outLen < 0 ? 0 : outLen);
}

// hmacOf is RFC 2104's HMAC over a digest Go's std lacks (JS11.4e: ripemd160, BLAKE2, MD4), its block 64 bytes (128 for
// BLAKE2b).
function hmacOf(name: string, key: Uint8Array, data: Uint8Array): Uint8Array {
  const h = (b: Uint8Array) => new Uint8Array(digestOf(name, b, 0) as any);
  const block = name.startsWith("blake2b") ? 128 : 64;
  const k = new Uint8Array(block);
  k.set(key.length > block ? h(key) : key);
  const ipad = k.map((x) => x ^ 0x36), opad = k.map((x) => x ^ 0x5c);
  return h(concat([opad, h(concat([ipad, data]))]));
}

// digestCache: each Hash's digest once taken, which its stream side pushes at the end (JS11.4e)
const digestCache = new WeakMap<object, Buffer>();

class Hash extends (Transform as any) {
  #alg: string;
  #parts: Uint8Array[] = [];
  #done = false;
  #flushed = false;
  #outLen: number;
  constructor(alg: string, options?: any) {
    super(options);
    if (typeof alg !== "string") throw argType("algorithm", "of type string", alg);
    const name = digestName(alg);
    if (name === undefined) throw new Error("Digest method not supported");
    this.#alg = name;
    this.#outLen = options?.outputLength ?? -1;
  }
  update(data: any, enc?: any): this {
    if (this.#done) throw nodeError(Error, "ERR_CRYPTO_HASH_FINALIZED", "Digest already called");
    if (typeof data !== "string" && !ArrayBuffer.isView(data)) throw argType("data", "of type string or an instance of Buffer, TypedArray, or DataView", data);
    // JS11.4o: after the stream's end took the digest, an empty update still succeeds and any other fails, as Node's
    if (this.#flushed) {
      if (bytes(data, enc).length === 0) return this;
      throw nodeError(Error, "ERR_CRYPTO_HASH_UPDATE_FAILED", "Hash update failed");
    }
    this.#parts.push(Uint8Array.from(bytes(data, enc)));
    return this;
  }
  digest(enc?: any): any {
    if (this.#done) throw nodeError(Error, "ERR_CRYPTO_HASH_FINALIZED", "Digest already called");
    this.#done = true;
    if (this.#flushed) return out(digestCache.get(this)!, enc);
    const d = digestOf(this.#alg, concat(this.#parts), this.#outLen);
    digestCache.set(this, Buffer.from(out(d) as Buffer));
    return out(d, enc);
  }
  copy(options?: any): Hash {
    if (this.#done || this.#flushed) throw nodeError(Error, "ERR_CRYPTO_HASH_FINALIZED", "Digest already called");
    const h = new Hash(this.#alg, { outputLength: options?.outputLength ?? this.#outLen });
    for (const p of this.#parts) h.update(p);
    return h;
  }
  // the stream's end takes the digest without finalizing the hash (JS11.4o): digest() gives it once more, then finalized
  _flush(cb: any) {
    if (!this.#done && !this.#flushed) {
      const d = digestOf(this.#alg, concat(this.#parts), this.#outLen);
      digestCache.set(this, Buffer.from(out(d) as Buffer));
      this.#flushed = true;
    }
    this.push(digestCache.get(this));
    cb();
  }
}

export function createHash(alg: string, options?: any): Hash {
  return new Hash(alg, options);
}

export function hash(alg: string, data: any, outputEncoding: any = "hex"): any {
  if (typeof alg !== "string") throw argType("algorithm", "of type string", alg);
  if (typeof outputEncoding !== "string") throw argType("outputEncoding", "of type string", outputEncoding);
  if (outputEncoding !== "buffer" && normalizeEncoding(outputEncoding) === undefined) throw argValue("outputEncoding", outputEncoding);
  if (typeof data !== "string" && !ArrayBuffer.isView(data)) throw argType("input", "of type string or an instance of Buffer, TypedArray, or DataView", data);
  return new Hash(alg).update(data).digest(outputEncoding);
}

// Hmac's handle (JS11.4o): Node keeps a native handle under the symbol kHandle whose methods check their receiver (ERR_INVALID_THIS)
const kHandle = Symbol("kHandle");
const hmacOfHandle = new WeakMap<object, any>();
class HmacHandle {
  constructor(h: any) {
    hmacOfHandle.set(this, h);
  }
  update(data: any, enc?: any): any {
    const h = handleHmac(this);
    h.update(data, enc);
    return true;
  }
  digest(enc?: any): any {
    return handleHmac(this).digest(enc);
  }
}
function handleHmac(t: any): any {
  const h = t !== null && typeof t === "object" ? hmacOfHandle.get(t) : undefined;
  if (h === undefined) throw nodeError(TypeError, "ERR_INVALID_THIS", 'Value of "this" must be of type Hmac');
  return h;
}

class HmacClass extends (Transform as any) {
  #alg: string;
  #bun: string | undefined;
  #key: Uint8Array;
  #parts: Uint8Array[] = [];
  #done = false;
  constructor(alg: string, key: any, options?: any) {
    super(options);
    if (typeof alg !== "string") throw argType("hmac", "of type string", alg);
    const dn = digestName(alg);
    if ((!cn.hasHash(alg) && !(dn !== undefined && bunOnly.has(dn))) || /^shake/i.test(alg)) throw new Error("Invalid digest: " + alg);
    this.#bun = dn !== undefined && bunOnly.has(dn) && !cn.hasHash(alg) ? dn : undefined;
    if (typeof key !== "string" && !(key instanceof ArrayBuffer) && !ArrayBuffer.isView(key) && !(key !== null && typeof key === "object" && secretOf.has(key))) {
      throw argType("key", "of type string or an instance of ArrayBuffer, Buffer, TypedArray, DataView, KeyObject, or CryptoKey", key);
    }
    this.#alg = alg;
    this.#key = Uint8Array.from(bytes(key, options?.encoding, "key"));
    Object.defineProperty(this, kHandle, { value: new HmacHandle(this), configurable: true });
  }
  update(data: any, enc?: any): this {
    if (this.#done) throw nodeError(Error, "ERR_CRYPTO_HASH_FINALIZED", "Digest already called");
    this.#parts.push(Uint8Array.from(bytes(data, enc)));
    return this;
  }
  digest(enc?: any): any {
    if (this.#done) return out(new Uint8Array(0), enc);
    this.#done = true;
    if (this.#bun !== undefined) return out(hmacOf(this.#bun, this.#key, concat(this.#parts)), enc);
    return out(cn.hmac(this.#alg, this.#key, concat(this.#parts)), enc);
  }
}

// Hash and Hmac are Transforms (Node's documentation: a stream whose written data is hashed and whose readable side is the
// digest at the end).
for (const C of [Hash, HmacClass] as any[]) {
  // a chunk written after digest() is dropped, and the end pushes the digest already taken (JS11.4e)
  C.prototype._transform = function _transform(chunk: any, enc: any, cb: any) {
    try {
      this.update(chunk, enc === "buffer" ? undefined : enc);
    } catch (e: any) {
      if (e?.code !== "ERR_CRYPTO_HASH_FINALIZED") return cb(e);
    }
    cb();
  };
  if (Object.hasOwn(C.prototype, "_flush")) continue;
  C.prototype._flush = function _flush(cb: any) {
    const done = digestCache.get(this);
    this.push(done ?? this.digest());
    cb();
  };
}

// Hmac is callable without new, as Node's function constructor is (JS11.4a): the call constructs.
const HmacCtor: any = new Proxy(HmacClass, { apply: (C: any, _this: any, args: any[]) => new C(...args) });

export function createHmac(alg: string, key: any, options?: any): HmacClass {
  return new HmacClass(alg, key, options);
}

const MAX_RANDOM = 2 ** 31 - 1;

function later(f: () => void): void {
  g.setImmediate(f);
}

export function randomBytes(size: number, cb?: any): any {
  if (typeof size !== "number") throw argType("size", "of type number", size);
  if (!(size >= 0 && size <= MAX_RANDOM)) throw outOfRange("size", ">= 0 && <= " + MAX_RANDOM, size);
  const b = Buffer.alloc(size);
  cn.randomFill(b);
  if (cb !== undefined) {
    validateFunction(cb, "callback");
    later(() => cb(null, b));
    return;
  }
  return b;
}
export const pseudoRandomBytes = randomBytes;
export const prng = randomBytes;
export const rng = randomBytes;

// randomFill's offset and size count the view's elements (JS11.4o: Node multiplies them by its element size)
function fillRange(buf: any, offset: any, size: any): [number, number] {
  if (!ArrayBuffer.isView(buf) && !(buf instanceof ArrayBuffer)) throw argType("buf", "an instance of ArrayBuffer or ArrayBufferView", buf);
  const es = (buf as any).BYTES_PER_ELEMENT ?? 1, len = buf.byteLength;
  const off = (offset ?? 0) * es;
  if (!(off >= 0 && off <= len)) throw outOfRange("offset", ">= 0 && <= " + len, off);
  const end = size === undefined ? len : off + size * es;
  if (size !== undefined && !(size * es >= 0 && end <= len)) throw outOfRange("size + offset", "<= " + len, end);
  return [off, end];
}
const bytesNow = (buf: any) => (buf instanceof ArrayBuffer ? new Uint8Array(buf) : new Uint8Array(buf.buffer, buf.byteOffset, buf.byteLength));
export function randomFillSync(buf: any, offset = 0, size?: number): any {
  const [off, end] = fillRange(buf, offset, size);
  cn.randomFill(bytesNow(buf).subarray(off, end));
  return buf;
}

export function randomFill(buf: any, offset?: any, size?: any, cb?: any): void {
  if (typeof offset === "function") {
    cb = offset;
    offset = 0;
  } else if (typeof size === "function") {
    cb = size;
    size = undefined;
  }
  validateFunction(cb, "callback");
  const [off, end] = fillRange(buf, offset, size);
  // the fill runs later, over the view as it is then: a view resized below its offset, out of bounds or detached is an error,
  // never a success for bytes not written (JS11.4o)
  later(() => {
    let v: Uint8Array;
    try {
      v = bytesNow(buf);
    } catch {
      v = new Uint8Array(0);
    }
    const e = Math.min(end, v.length);
    if (end > off && e <= off) return cb(nodeError(Error, "ERR_CRYPTO_OPERATION_FAILED", "The buffer was resized or detached before it was filled"));
    cn.randomFill(v.subarray(off, e));
    cb(null, buf);
  });
}

export function randomInt(min: number, max?: any, cb?: any): any {
  if (typeof max === "undefined" || typeof max === "function") {
    cb = max;
    max = min;
    min = 0;
  }
  if (!Number.isSafeInteger(min)) throw argType("min", "a safe integer", min);
  if (!Number.isSafeInteger(max)) throw argType("max", "a safe integer", max);
  if (max <= min) {
    throw nodeError(RangeError, "ERR_OUT_OF_RANGE", 'The value of "max" is out of range. It must be greater than the value of "min" (' + min + "). Received " + max);
  }
  const range = max - min;
  if (range > 2 ** 48 - 1) throw outOfRange("max - min", "<= 281474976710655", range);
  const limit = 2 ** 48 - (2 ** 48 % range);
  let x: number;
  const b = Buffer.alloc(6);
  do {
    cn.randomFill(b);
    x = b.readUIntBE(0, 6);
  } while (x >= limit);
  const r = min + (x % range);
  if (cb !== undefined) {
    validateFunction(cb, "callback");
    later(() => cb(undefined, r));
    return;
  }
  return r;
}

export function randomUUID(_options?: any): string {
  const b = Buffer.alloc(16);
  cn.randomFill(b);
  b[6] = (b[6] & 0x0f) | 0x40;
  b[8] = (b[8] & 0x3f) | 0x80;
  const h = b.toString("hex");
  return h.slice(0, 8) + "-" + h.slice(8, 12) + "-" + h.slice(12, 16) + "-" + h.slice(16, 20) + "-" + h.slice(20);
}

export function getRandomValues(view: any): any {
  if (!ArrayBuffer.isView(view) || view instanceof Float32Array || view instanceof Float64Array || view instanceof DataView) {
    const e: any = new TypeError("The data argument must be an integer-type TypedArray");
    e.code = 17;
    e.name = "TypeMismatchError";
    throw e;
  }
  if (view.byteLength > 65536) {
    const e: any = new Error("The ArrayBufferView's byte length (" + view.byteLength + ") exceeds the number of bytes of entropy available via this API (65536)");
    e.name = "QuotaExceededError";
    e.code = 22;
    throw e;
  }
  cn.randomFill(new Uint8Array(view.buffer, view.byteOffset, view.byteLength));
  return view;
}

// pbkdf2's arguments as Node checks them (JS11.4o): the password and the salt, then iterations and keylen as 32-bit integers
// (Bun's range message: ">= N and <= M"), then the digest, all before the callback
function pbkdf2Check(password: any, salt: any, iterations: any, keylen: any, digest: any): [Uint8Array, Uint8Array] {
  // a String object is its string, taken before any buffer is read (its toString may change one)
  if (password instanceof String) password = String(password);
  if (salt instanceof String) salt = String(salt);
  const p = bytes(password, undefined, "password"), s = bytes(salt, undefined, "salt");
  for (const [name, v, min] of [["iterations", iterations, 1], ["keylen", keylen, 0]] as [string, any, number][]) {
    if (typeof v !== "number") throw argType(name, "of type number", v);
    if (!Number.isInteger(v)) throw outOfRange(name, "an integer", v);
    if (v < min || v > 2147483647) {
      throw nodeError(RangeError, "ERR_OUT_OF_RANGE", 'The value of "' + name + '" is out of range. It must be >= ' + min + " and <= 2147483647. Received " + v);
    }
  }
  if (typeof digest !== "string") throw argType("digest", "of type string", digest);
  if (!cn.hasHash(digest)) throw nodeError(TypeError, "ERR_CRYPTO_INVALID_DIGEST", "Invalid digest: " + digest);
  return [p, s];
}
export function pbkdf2Sync(password: any, salt: any, iterations: number, keylen: number, digest: string): any {
  const [p, s] = pbkdf2Check(password, salt, iterations, keylen, digest);
  // a zero length fails the derivation, as Bun's does
  if (keylen === 0) throw new Error("PBKDF2 derivation failed");
  return out(cn.pbkdf2(p, s, iterations, keylen, digest));
}

export function pbkdf2(password: any, salt: any, iterations: number, keylen: number, digest: string, cb: any): void {
  if (typeof digest === "function") {
    cb = digest;
    digest = undefined as any;
  }
  pbkdf2Check(password, salt, iterations, keylen, digest);
  validateFunction(cb, "callback");
  let r: any;
  try {
    r = pbkdf2Sync(password, salt, iterations, keylen, digest);
  } catch (e) {
    later(() => cb(e));
    return;
  }
  later(() => cb(null, r));
}

export function hkdfSync(digest: string, ikm: any, salt: any, info: any, keylen: number): ArrayBuffer {
  // JS11.4e: a KeyObject as ikm must be a secret one
  if (ikm instanceof KeyObject && ikm.type !== "secret") {
    throw nodeError(TypeError, "ERR_CRYPTO_INVALID_KEY_OBJECT_TYPE", "Invalid key object type " + ikm.type + ", expected secret.");
  }
  if (!cn.hasHash(digest)) throw nodeError(TypeError, "ERR_CRYPTO_INVALID_DIGEST", "Invalid digest: " + digest);
  // Node validates a keylen of 0 and then fails the derivation: a plain Error, no code (crypto.md: "Must be greater than 0")
  if (keylen === 0) throw new Error("HKDF derivation failed");
  return cn.hkdf(digest, bytes(ikm, undefined, "ikm"), bytes(salt, undefined, "salt"), bytes(info, undefined, "info"), keylen);
}

export function hkdf(digest: string, ikm: any, salt: any, info: any, keylen: number, cb: any): void {
  validateFunction(cb, "callback");
  if (!cn.hasHash(digest)) throw nodeError(TypeError, "ERR_CRYPTO_INVALID_DIGEST", "Invalid digest: " + digest);
  if (keylen === 0) {
    const e = new Error("HKDF derivation failed");
    later(() => cb(e));
    return;
  }
  const r = hkdfSync(digest, ikm, salt, info, keylen);
  later(() => cb(null, r));
}

export function timingSafeEqual(a: any, b: any): boolean {
  if (!ArrayBuffer.isView(a) && !(a instanceof ArrayBuffer)) throw argType("buf1", "an instance of ArrayBuffer, Buffer, TypedArray, or DataView", a);
  if (!ArrayBuffer.isView(b) && !(b instanceof ArrayBuffer)) throw argType("buf2", "an instance of ArrayBuffer, Buffer, TypedArray, or DataView", b);
  if (a.byteLength !== b.byteLength) throw nodeError(RangeError, "ERR_CRYPTO_TIMING_SAFE_EQUAL_LENGTH", "Input buffers must have the same byte length");
  return cn.timingSafeEqual(bytes(a), bytes(b));
}

// The ciphers: aes-BITS-MODE (and id-aesBITS-GCM, aesBITS as cbc).
const cipherList = ["aes-128-cbc", "aes-128-cfb", "aes-128-ctr", "aes-128-ecb", "aes-128-gcm", "aes-128-ofb", "aes-192-cbc", "aes-192-cfb", "aes-192-ctr", "aes-192-ecb", "aes-192-gcm", "aes-192-ofb", "aes-256-cbc", "aes-256-cfb", "aes-256-ctr", "aes-256-ecb", "aes-256-gcm", "aes-256-ofb", "aes128", "aes192", "aes256", "id-aes128-gcm", "id-aes192-gcm", "id-aes256-gcm"];

function parseCipher(name: string): { bits: number; mode: string } {
  if (typeof name !== "string") throw argType("cipher", "of type string", name);
  const s = name.toLowerCase();
  let m = /^aes-(128|192|256)-(cbc|ecb|ctr|cfb|ofb|gcm)$/.exec(s);
  if (m) return { bits: +m[1], mode: m[2] };
  m = /^id-aes(128|192|256)-gcm$/.exec(s);
  if (m) return { bits: +m[1], mode: "gcm" };
  m = /^aes(128|192|256)$/.exec(s);
  if (m) return { bits: +m[1], mode: "cbc" };
  throw nodeError(Error, "ERR_CRYPTO_UNKNOWN_CIPHER", "Unknown cipher");
}

// JS11.4e: a Transform, as Node's ciphers are (written data enciphered, the final block at the end)
class CipherBase extends (Transform as any) {
  #h: number;
  #mode: string;
  #decrypt: boolean;
  #pad = true;
  #final = false;
  #dec: any = null;
  constructor(name: string, key: any, iv: any, options: any, decrypt: boolean) {
    super(options);
    const { bits, mode } = parseCipher(name);
    const k = bytes(key, undefined, "key");
    if (k.length * 8 !== bits) throw nodeError(RangeError, "ERR_CRYPTO_INVALID_KEYLEN", "Invalid key length");
    if (mode === "ecb") {
      // JS11.4o: ECB takes null (or an empty IV); undefined is refused as Node refuses it
      if (iv === undefined) throw argType("iv", "of type string or an instance of ArrayBuffer, Buffer, TypedArray, or DataView", iv);
      if (iv !== null && bytes(iv, undefined, "iv").length !== 0) {
        throw nodeError(TypeError, "ERR_CRYPTO_INVALID_IV", "Invalid initialization vector");
      }
    } else if (iv === null || iv === undefined) throw argType("iv", "of type string or an instance of ArrayBuffer, Buffer, TypedArray, or DataView", iv);
    if (mode === "gcm" && options?.authTagLength !== undefined && options.authTagLength !== 16) {
      throw nodeError(TypeError, "ERR_CRYPTO_INVALID_AUTH_TAG", "Invalid authentication tag length: " + options.authTagLength);
    }
    this.#mode = mode;
    this.#decrypt = decrypt;
    this.#h = cn.cipherNew(mode, k, mode === "ecb" ? null : bytes(iv, undefined, "iv"), decrypt);
  }
  update(data: any, inEnc?: any, outEnc?: any): any {
    if (this.#final) throw nodeError(Error, "ERR_CRYPTO_INVALID_STATE", "Invalid state for operation update");
    if (typeof data === "string") data = Buffer.from(data, inEnc ?? "utf8");
    else if (!ArrayBuffer.isView(data)) throw argType("data", "of type string or an instance of Buffer, TypedArray, or DataView", data);
    const r = Buffer.from(cn.cipherUpdate(this.#h, bytes(data)));
    return this.#text(r, outEnc, false);
  }
  #text(r: any, enc: any, last: boolean): any {
    if (enc === undefined || enc === "buffer") return r;
    if (normalizeEncoding(enc) === "utf8" || normalizeEncoding(enc) === "utf16le") {
      this.#dec ??= new StringDecoder(enc);
      return last ? this.#dec.end(r) : this.#dec.write(r);
    }
    return r.toString(enc);
  }
  final(outEnc?: any): any {
    if (this.#final) throw nodeError(Error, "ERR_CRYPTO_INVALID_STATE", "Unsupported state");
    this.#final = true;
    let r: any;
    try {
      r = Buffer.from(cn.cipherFinal(this.#h, this.#pad));
    } catch (e: any) {
      if (this.#mode === "gcm" && this.#decrypt) throw new Error("Unsupported state or unable to authenticate data");
      throw e;
    }
    return this.#text(r, outEnc, true);
  }
  setAutoPadding(pad = true): this {
    if (this.#final) throw nodeError(Error, "ERR_CRYPTO_INVALID_STATE", "Invalid state for operation setAutoPadding");
    this.#pad = !!pad;
    return this;
  }
  setAAD(buf: any, _options?: any): this {
    cn.cipherSetAAD(this.#h, bytes(buf, undefined, "buffer"));
    return this;
  }
  getAuthTag(): any {
    if (!this.#final) throw nodeError(Error, "ERR_CRYPTO_INVALID_STATE", "Invalid state for operation getAuthTag");
    return Buffer.from(cn.cipherTag(this.#h));
  }
  setAuthTag(tag: any): this {
    if (this.#final) throw nodeError(Error, "ERR_CRYPTO_INVALID_STATE", "Invalid state for operation setAuthTag");
    cn.cipherSetTag(this.#h, bytes(tag, undefined, "buffer"));
    return this;
  }
  _transform(chunk: any, enc: any, cb: any) {
    this.push(this.update(chunk, enc === "buffer" ? undefined : enc));
    cb();
  }
  _flush(cb: any) {
    try {
      this.push(this.final());
    } catch (e) {
      cb(e);
      return;
    }
    cb();
  }
}

export class Cipheriv extends CipherBase {
  constructor(name: string, key: any, iv: any, options?: any) {
    super(name, key, iv, options, false);
  }
}
export class Decipheriv extends CipherBase {
  constructor(name: string, key: any, iv: any, options?: any) {
    super(name, key, iv, options, true);
  }
}

export function createCipheriv(name: string, key: any, iv: any, options?: any): Cipheriv {
  return new Cipheriv(name, key, iv, options);
}
export function createDecipheriv(name: string, key: any, iv: any, options?: any): Decipheriv {
  return new Decipheriv(name, key, iv, options);
}

export function getHashes(): string[] {
  return ["md5", "sha1", "sha224", "sha256", "sha3-224", "sha3-256", "sha3-384", "sha3-512", "sha384", "sha512", "sha512-224", "sha512-256", "shake128", "shake256"];
}
export function getCiphers(): string[] {
  return cipherList.slice();
}
export function getCurves(): string[] {
  return ["prime256v1", "secp384r1", "secp521r1"];
}
export function getFips(): number {
  return 0;
}
export function setFips(_v: any): void {
  throw nodeError(Error, "ERR_CRYPTO_FIPS_FORCED", "Cannot set FIPS mode in a non-FIPS build.");
}

export const constants = Object.freeze({
  OPENSSL_VERSION_NUMBER: 0, SSL_OP_ALL: 2147485776, SSL_OP_NO_SSLv2: 0, SSL_OP_NO_SSLv3: 33554432,
  SSL_OP_NO_TLSv1: 67108864, RSA_PKCS1_PADDING: 1, RSA_NO_PADDING: 3, RSA_PKCS1_OAEP_PADDING: 4,
  RSA_PKCS1_PSS_PADDING: 6, RSA_PSS_SALTLEN_DIGEST: -1, RSA_PSS_SALTLEN_MAX_SIGN: -2, RSA_PSS_SALTLEN_AUTO: -2,
  POINT_CONVERSION_COMPRESSED: 2, POINT_CONVERSION_UNCOMPRESSED: 4, POINT_CONVERSION_HYBRID: 6,
});

// KeyObject (JS11.4a; crypto.md's "Class: KeyObject"): its secret keys. The constructor takes only the layer's own token, as
// Node's takes only a native handle; KeyObject.from takes a CryptoKey, whose material is the WHATWG layer's own and is not
// reached from here (refused). The asymmetric keys are not provided yet: createPublicKey and createPrivateKey stay refused.
const keyToken = Symbol("KeyObject");
export class KeyObject {
  #type: string;
  constructor(type: any, handle?: any) {
    if (type !== "secret" && type !== "public" && type !== "private") throw argValue("type", type);
    if (handle !== keyToken) throw argType("handle", "of type object", handle);
    this.#type = type;
  }
  static from(key: any): KeyObject {
    if (key === null || typeof key !== "object" || Object.prototype.toString.call(key) !== "[object CryptoKey]") {
      throw argType("key", "an instance of CryptoKey", key);
    }
    throw nodeError(Error, "ERR_METHOD_NOT_IMPLEMENTED", "The KeyObject.from method is not implemented for a CryptoKey (Arbace's Bun layer: not provided)");
  }
  get type(): string {
    return this.#type;
  }
  // toCryptoKey (JS11.4 CR; crypto.md's keyObject.toCryptoKey): the key as a Web Cryptography CryptoKey, imported by the WHATWG
  // layer's SubtleCrypto checks (its $cryptoKey seam): a secret key's bytes as raw-secret, an asymmetric key's DER as spki or
  // pkcs8. Node's webcrypto has no AES-CFB (Bun's subtle takes AES-CFB-8 as its own extension): refused as Node refuses it.
  toCryptoKey(algorithm: any, extractable: any, keyUsages: any): any {
    const seam = web.get("$cryptoKey");
    if (seam === undefined) throw refused("KeyObject.prototype.toCryptoKey", "the Web Crypto API is JS10.6's")();
    const name = typeof algorithm === "string" ? algorithm : algorithm !== null && typeof algorithm === "object" ? algorithm.name : undefined;
    if (typeof name === "string" && name.toUpperCase().startsWith("AES-CFB")) throw new DOMException("Unrecognized algorithm name", "NotSupportedError");
    if (this.#type === "secret") return seam.importKey("raw-secret", secretOf.get(this), algorithm, extractable, keyUsages);
    const format = this.#type === "public" ? "spki" : "pkcs8";
    return seam.importKey(format, (this as any).export({ format: "der", type: format }), algorithm, extractable, keyUsages);
  }
  equals(other: any): boolean {
    if (!(other instanceof KeyObject)) throw argType("otherKeyObject", "an instance of KeyObject", other);
    if (other.type !== this.#type) return false;
    const a = secretOf.get(this), b = secretOf.get(other);
    if (a === undefined || b === undefined || a.length !== b.length) return false;
    return a.length === 0 || cn.timingSafeEqual(a, b);
  }
}
Object.defineProperty(globalThis, Symbol.for("arbace.keyObjectClass"), { value: KeyObject, configurable: true });
Object.defineProperty(KeyObject.prototype, Symbol.toStringTag, { value: "KeyObject", configurable: true });

export class SecretKeyObject extends KeyObject {
  constructor(handle: any) {
    super("secret", handle);
  }
  get symmetricKeySize(): number {
    return secretOf.get(this)!.length;
  }
  export(options?: any): any {
    if (options !== undefined && (options === null || typeof options !== "object")) throw argType("options", "of type object", options);
    const b = secretOf.get(this)!;
    const format = options?.format;
    if (format === undefined || format === "buffer") return Buffer.from(b);
    if (format === "jwk") return { kty: "oct", k: Buffer.from(b).toString("base64url") };
    throw argValue("options.format", format, "must be one of: undefined, 'buffer', 'jwk'");
  }
}

export function createSecretKey(key: any, encoding?: any): SecretKeyObject {
  let b: Uint8Array;
  if (typeof key === "string") b = Uint8Array.from(Buffer.from(key, encoding === undefined || encoding === "buffer" ? "utf8" : encoding));
  else if (key instanceof ArrayBuffer || ArrayBuffer.isView(key)) b = Uint8Array.from(bytes(key));
  else throw argType("key", "of type string or an instance of ArrayBuffer, Buffer, TypedArray, or DataView", key);
  const k = new SecretKeyObject(keyToken);
  secretOf.set(k, b);
  return k;
}

// PKCS#1's RSA keys and SEC1's EC private keys (RFC 8017 A.1, RFC 5915), read by wrapping them as spki or pkcs8 (RFC 5280,
// RFC 5208) and written (pkcs1) by unwrapping: DER's tag, length and contents.
function derTLV(tag: number, body: Uint8Array): Uint8Array {
  const n = body.length;
  const len: number[] = [];
  if (n < 128) len.push(n);
  else {
    for (let v = n; v > 0; v = Math.floor(v / 256)) len.unshift(v & 0xff);
    len.unshift(0x80 | len.length);
  }
  const out = new Uint8Array(1 + len.length + n);
  out[0] = tag;
  out.set(len, 1);
  out.set(body, 1 + len.length);
  return out;
}
function derAt(b: Uint8Array, i: number): { tag: number; start: number; end: number } {
  const tag = b[i++];
  let len = b[i++];
  if (len & 0x80) {
    let n = len & 0x7f;
    len = 0;
    while (n-- > 0) len = len * 256 + b[i++];
  }
  if (tag === undefined || i + len > b.length) throw nodeError(Error, "ERR_OSSL_UNSUPPORTED", "error:1E08010C:DECODER routines::unsupported");
  return { tag, start: i, end: i + len };
}
const rsaAlgId = Uint8Array.from([0x30, 0x0d, 0x06, 0x09, 0x2a, 0x86, 0x48, 0x86, 0xf7, 0x0d, 0x01, 0x01, 0x01, 0x05, 0x00]);
const ecOid = Uint8Array.from([0x06, 0x07, 0x2a, 0x86, 0x48, 0xce, 0x3d, 0x02, 0x01]);
function cat(...parts: Uint8Array[]): Uint8Array {
  return concat(parts);
}
function pkcs1IsPrivate(der: Uint8Array): boolean {
  try {
    const seq = derAt(der, 0);
    let n = 0;
    for (let i = seq.start; i < seq.end; i = derAt(der, i).end) n++;
    return n > 2;
  } catch {
    return false;
  }
}
function pkcs1ToPkcs8(der: Uint8Array): Uint8Array {
  return derTLV(0x30, cat(Uint8Array.from([0x02, 0x01, 0x00]), rsaAlgId, derTLV(0x04, der)));
}
function pkcs1ToSpki(der: Uint8Array): Uint8Array {
  return derTLV(0x30, cat(rsaAlgId, derTLV(0x03, cat(Uint8Array.from([0]), der))));
}
function sec1ToPkcs8(der: Uint8Array): Uint8Array {
  const seq = derAt(der, 0);
  let i = seq.start, curve: Uint8Array | undefined;
  while (i < seq.end) {
    const e = derAt(der, i);
    if (e.tag === 0xa0) curve = der.subarray(e.start, e.end);
    i = e.end;
  }
  if (curve === undefined) throw nodeError(Error, "ERR_OSSL_UNSUPPORTED", "error:1E08010C:DECODER routines::unsupported");
  return derTLV(0x30, cat(Uint8Array.from([0x02, 0x01, 0x00]), derTLV(0x30, cat(ecOid, curve)), derTLV(0x04, der)));
}
// the inner key of a pkcs8 (its OCTET STRING) or of an spki (its BIT STRING less the unused-bits byte)
function innerKey(der: Uint8Array, priv: boolean): Uint8Array {
  const seq = derAt(der, 0);
  let e = derAt(der, seq.start);
  if (priv) e = derAt(der, e.end);
  e = derAt(der, e.end);
  return der.slice(priv ? e.start : e.start + 1, e.end);
}

// The asymmetric keys (JS11.4a): rsa, ec (P-256, P-384, P-521), ed25519 and x25519 over the WHATWG layer's natives
// ($cryptoKeys: Go's crypto/rsa, ecdsa, ed25519, ecdh and x509). A key is its native handle and its kind; PEM and DER as
// spki and pkcs8, and JWK. pkcs1, sec1, rsa-pss keys, encrypted private keys and PKCS#1 v1.5 encryption are not provided.
// JS11.4t: ec keys on P-224 (secp224r1) too, generated by generateKeyPair and read from spki or pkcs8, with no JWK.
const ck: any = web.get("$cryptoKeys");
const handleOf = new WeakMap<object, { h: any; kind: string; curve: string; priv: boolean }>();
const curveNodeNames: Record<string, string> = { "P-224": "secp224r1", "P-256": "prime256v1", "P-384": "secp384r1", "P-521": "secp521r1" };
function curveOf(name: any): string {
  const n = String(name);
  const m: Record<string, string> = { "prime256v1": "P-256", "secp256r1": "P-256", "P-256": "P-256", "secp384r1": "P-384", "P-384": "P-384", "secp521r1": "P-521", "P-521": "P-521" };
  if (m[n] === undefined) throw nodeError(TypeError, "ERR_CRYPTO_INVALID_CURVE", "Invalid EC curve name");
  return m[n];
}
function notProvidedKey(what: string): never {
  throw nodeError(Error, "ERR_FEATURE_UNAVAILABLE_ON_PLATFORM", what + " is not provided by Arbace's Bun layer");
}
function native<T>(f: () => T, decode = false): T {
  try {
    return f();
  } catch (e: any) {
    if (decode) throw nodeError(Error, "ERR_OSSL_UNSUPPORTED", "error:1E08010C:DECODER routines::unsupported");
    const err: any = new Error(e?.message ?? String(e));
    throw err;
  }
}

class AsymmetricKeyObject extends KeyObject {
  get asymmetricKeyType(): string {
    const k = handleOf.get(this)!;
    return k.kind === "RSA" ? "rsa" : k.kind === "ECDSA" ? "ec" : k.kind.toLowerCase();
  }
  get asymmetricKeyDetails(): any {
    const k = handleOf.get(this)!;
    if (k.kind === "RSA") {
      const [, modulus, exp] = ck.keyInfo(k.h);
      let e = 0n;
      for (const b of exp as Uint8Array) e = (e << 8n) | BigInt(b);
      return { modulusLength: modulus, publicExponent: e };
    }
    if (k.kind === "ECDSA") return { namedCurve: curveNodeNames[k.curve] };
    return {};
  }
  export(options?: any): any {
    if (options === undefined || options === null || typeof options !== "object") throw argType("options", "of type object", options);
    const k = handleOf.get(this)!;
    if (rawFormats.has(options.format)) return rawExport(k, options.format, options);
    if (isPqc(k.kind)) return pqcExport(k, options);
    const format = options.format ?? "pem";
    if (format === "jwk") {
      if (options.passphrase !== undefined || options.cipher !== undefined) {
        throw nodeError(TypeError, "ERR_CRYPTO_INCOMPATIBLE_KEY_OPTIONS", "The selected key encoding jwk does not support encryption.");
      }
      // JS11.4t: RFC 7518 names no JWK curve for P-224 (Node's ERR_CRYPTO_JWK_UNSUPPORTED_CURVE)
      if (k.kind === "ECDSA" && k.curve === "P-224") {
        throw nodeError(Error, "ERR_CRYPTO_JWK_UNSUPPORTED_CURVE", "Unsupported JWK EC curve: " + curveNodeNames[k.curve] + ".");
      }
      return native(() => ck.exportKey(k.h, "jwk"));
    }
    const type = options.type;
    const want = k.priv ? "pkcs8" : "spki";
    const pkcs1 = type === "pkcs1" && k.kind === "RSA";
    const sec1 = type === "sec1" && k.kind === "ECDSA" && k.priv;
    if (type !== want && !pkcs1 && !sec1) {
      if (type === "sec1" || type === "pkcs1") notProvidedKey("The " + type + " encoding of this key");
      throw argValue("options.type", type);
    }
    // JS11.4e: a private key encrypted by options.cipher and options.passphrase
    let cipher: string | undefined, pass: Uint8Array | undefined;
    if (k.priv && (options.cipher !== undefined || options.passphrase !== undefined)) {
      if (options.cipher === undefined || typeof options.cipher !== "string") {
        throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The property 'options.cipher' is invalid. Received " + (options.cipher === undefined ? "undefined" : String(options.cipher)));
      }
      cipher = cipherName(options.cipher);
      if (options.passphrase === undefined) throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The property 'options.passphrase' is invalid. Received undefined");
      pass = passphraseOf(options.passphrase, "options.passphrase");
      if (format === "der" && type !== "pkcs8") {
        throw nodeError(TypeError, "ERR_CRYPTO_INCOMPATIBLE_KEY_OPTIONS", "The selected key encoding " + type + " can only be encrypted when using PEM format.");
      }
    }
    let raw = native(() => ck.exportKey(k.h, want)) as Uint8Array;
    if (pkcs1) raw = innerKey(raw, k.priv);
    if (sec1) raw = toSec1(raw);
    if (cipher !== undefined && type === "pkcs8") raw = pkcs8Encrypt(raw, cipher, pass!);
    const der = Buffer.from(raw);
    if (format === "der") return der;
    if (format !== "pem") throw argValue("options.format", format);
    const label = cipher !== undefined && type === "pkcs8" ? "ENCRYPTED PRIVATE KEY" : (pkcs1 ? "RSA " : sec1 ? "EC " : "") + (k.priv ? "PRIVATE KEY" : "PUBLIC KEY");
    if (cipher !== undefined && type !== "pkcs8") return pemEncrypt(label, raw, cipher, pass!);
    const b64 = der.toString("base64").replace(/.{64}/g, "$&\n").replace(/\n$/, "");
    return "-----BEGIN " + label + "-----\n" + b64 + "\n-----END " + label + "-----\n";
  }
  equals(other: any): boolean {
    if (!(other instanceof KeyObject)) throw argType("otherKeyObject", "an instance of KeyObject", other);
    if (other.type !== this.type || !(other instanceof AsymmetricKeyObject)) return false;
    const t = this.type === "private" ? "pkcs8" : "spki";
    const a = Buffer.from(this.export({ type: t, format: "der" })), b = Buffer.from(other.export({ type: t, format: "der" }));
    return a.equals(b);
  }
}
export class PublicKeyObject extends AsymmetricKeyObject {
  constructor(handle: any) {
    super("public", handle);
  }
}
export class PrivateKeyObject extends AsymmetricKeyObject {
  constructor(handle: any) {
    super("private", handle);
  }
}
function wrapKey(h: any, kind: string, curve: string, priv: boolean): AsymmetricKeyObject {
  const k = priv ? new PrivateKeyObject(keyToken) : new PublicKeyObject(keyToken);
  handleOf.set(k, { h, kind, curve, priv });
  return k;
}

// The AKP keys (kty AKP): ML-KEM (FIPS 203; JS11.4e), ml-kem-768 and ml-kem-1024 over the natives' crypto/mlkem, and ML-DSA
// (FIPS 204; JS11.4o), ml-dsa-44, -65 and -87 over crypto/mldsa. A key is its seed (private: 64 bytes for ML-KEM, 32 for
// ML-DSA) and its public key; SPKI and PKCS#8 as draft-ietf-lamps-kyber-certificates and RFC 9881 write them (the OIDs
// 2.16.840.1.101.3.4.4.2 and .3, 2.16.840.1.101.3.4.3.17 to .19; the private key the seed, [0], or the seed with its
// expanded key), JWK as kty AKP (pub, priv: the seed), and the raw formats raw-public and raw-seed.
const pqcOids: Record<string, string> = {
  "0609608648016503040402": "ML-KEM-768", "0609608648016503040403": "ML-KEM-1024",
  "0609608648016503040311": "ML-DSA-44", "0609608648016503040312": "ML-DSA-65", "0609608648016503040313": "ML-DSA-87",
};
const pqcKinds = new Set(Object.values(pqcOids));
const isPqc = (kind: string) => pqcKinds.has(kind);
const isMldsa = (kind: string) => kind.startsWith("ML-DSA");
const pqcOid = (kind: string) => Uint8Array.from(Buffer.from(Object.keys(pqcOids).find(o => pqcOids[o] === kind)!, "hex"));
const pqcSeedLen = (kind: string) => (isMldsa(kind) ? 32 : 64);
function mlkemBits(kind: string): number {
  return kind === "ML-KEM-768" ? 768 : 1024;
}
const mldsaLevel = (kind: string) => Number(kind.slice(7));
function pqcWrap(kind: string, seed: Uint8Array | undefined, pub: Uint8Array): AsymmetricKeyObject {
  return wrapKey({ seed, pub }, kind, "", seed !== undefined);
}
function pqcFromSeed(kind: string, seed: Uint8Array): AsymmetricKeyObject {
  const [s, pub] = native(() => (isMldsa(kind) ? ck.mldsaKeys(mldsaLevel(kind), seed) : ck.mlkemKeys(mlkemBits(kind), seed)));
  return pqcWrap(kind, s, pub);
}
// pqcFromPublic: a public key decoded by its parameter set first (an encapsulation or a verification key), as the native reads it
function pqcFromPublic(kind: string, pub: Uint8Array): AsymmetricKeyObject {
  const none = new Uint8Array(0);
  if (isMldsa(kind)) native(() => ck.mldsaVerify(mldsaLevel(kind), pub, none, none, none));
  else native(() => ck.mlkemEncapsulate(mlkemBits(kind), pub));
  return pqcWrap(kind, undefined, pub);
}
function pqcExport(k: { h: any; kind: string; priv: boolean }, options: any): any {
  const format = options.format ?? "pem";
  if (format === "jwk") {
    const jwk: any = { kty: "AKP", alg: k.kind, pub: Buffer.from(k.h.pub).toString("base64url") };
    if (k.priv) jwk.priv = Buffer.from(k.h.seed).toString("base64url");
    return jwk;
  }
  const algId = derTLV(0x30, pqcOid(k.kind));
  let der: Uint8Array;
  if (k.priv) {
    if (options.type !== "pkcs8") throw argValue("options.type", options.type);
    der = derTLV(0x30, cat(Uint8Array.from([0x02, 0x01, 0x00]), algId, derTLV(0x04, derTLV(0x80, k.h.seed))));
    if (options.cipher !== undefined || options.passphrase !== undefined) {
      if (typeof options.cipher !== "string") throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The property 'options.cipher' is invalid. Received undefined");
      der = pkcs8Encrypt(der, cipherName(options.cipher), passphraseOf(options.passphrase, "options.passphrase"));
    }
  } else {
    if (options.type !== "spki") throw argValue("options.type", options.type);
    der = derTLV(0x30, cat(algId, derTLV(0x03, cat(Uint8Array.from([0]), k.h.pub))));
  }
  if (format === "der") return Buffer.from(der);
  if (format !== "pem") throw argValue("options.format", format);
  const label = k.priv ? (options.cipher !== undefined ? "ENCRYPTED PRIVATE KEY" : "PRIVATE KEY") : "PUBLIC KEY";
  const b64 = Buffer.from(der).toString("base64").replace(/.{64}/g, "$&\n").replace(/\n$/, "");
  return "-----BEGIN " + label + "-----\n" + b64 + "\n-----END " + label + "-----\n";
}
// pqcImport: an spki or pkcs8 DER of ML-KEM or ML-DSA, else undefined (another algorithm's).
function pqcImport(format: string, der: Uint8Array): AsymmetricKeyObject | undefined {
  try {
    const seq = derAt(der, 0);
    let e = derAt(der, seq.start);
    if (format === "pkcs8") e = derAt(der, e.end);
    const oid = derAt(der, e.start);
    const oidHex = Buffer.from(der.subarray(oid.start - 2, oid.end)).toString("hex");
    // ML-KEM-512 (2.16.840.1.101.3.4.4.1), which BoringSSL does not provide: its algorithm unsupported, as Bun's
    if (oidHex === "0609608648016503040401") throw nodeError(Error, "ERR_OSSL_EVP_UNSUPPORTED_ALGORITHM", "public key routines:OPENSSL_internal:UNSUPPORTED_ALGORITHM");
    const kind = pqcOids[oidHex];
    if (kind === undefined) return undefined;
    const body = derAt(der, e.end);
    if (format === "spki") return pqcFromPublic(kind, der.slice(body.start + 1, body.end));
    const inner = der.subarray(body.start, body.end), c = derAt(inner, 0);
    let seed: Uint8Array | undefined;
    if (c.tag === 0x80) seed = inner.slice(c.start, c.end);
    else if (c.tag === 0x30) seed = inner.slice(derAt(inner, c.start).start, derAt(inner, c.start).end);
    if (seed === undefined || seed.length !== pqcSeedLen(kind)) notProvidedKey("An " + kind + " private key without its seed");
    return pqcFromSeed(kind, seed!);
  } catch (e: any) {
    if (e?.code === "ERR_FEATURE_UNAVAILABLE_ON_PLATFORM" || e?.code === "ERR_OSSL_EVP_UNSUPPORTED_ALGORITHM") throw e;
    return undefined;
  }
}
const invalidJwk = (msg = "Invalid JWK data") => nodeError(TypeError, "ERR_CRYPTO_INVALID_JWK", msg);
function pqcJwk(data: any, wantPrivate: boolean | undefined): AsymmetricKeyObject {
  const kind = typeof data.alg === "string" && isPqc(data.alg) ? data.alg : undefined;
  if (kind === undefined || typeof data.pub !== "string") throw invalidJwk();
  const pub = Uint8Array.from(Buffer.from(data.pub, "base64url"));
  if (typeof data.priv === "string") {
    const seed = Uint8Array.from(Buffer.from(data.priv, "base64url"));
    if (seed.length !== pqcSeedLen(kind)) throw invalidJwk();
    let k: AsymmetricKeyObject;
    try {
      k = pqcFromSeed(kind, seed);
    } catch {
      throw invalidJwk();
    }
    if (!Buffer.from(handleOf.get(k)!.h.pub).equals(Buffer.from(pub))) throw invalidJwk();
    return wantPrivate === false ? toPublic(k) : k;
  }
  if (wantPrivate) throw invalidJwk("Invalid JWK data: JWK does not contain private key material");
  try {
    return pqcFromPublic(kind, pub);
  } catch {
    throw invalidJwk();
  }
}

// The raw formats (JS11.4o; crypto.md's key.export and createPrivateKey): raw-public, the public key's own bytes (ed25519's
// and x25519's 32, an EC point in SEC 1's uncompressed form, or compressed by options.type, ML-KEM's and ML-DSA's public key),
// raw-private (ed25519's seed, x25519's scalar, EC's d) and raw-seed (ML-KEM's and ML-DSA's seed). Not encryptable.
const incompatible = (msg: string) => nodeError(TypeError, "ERR_CRYPTO_INCOMPATIBLE_KEY_OPTIONS", msg);
const rawFormats = new Set(["raw-public", "raw-private", "raw-seed"]);
const okpOids: Record<string, number[]> = { Ed25519: [0x2b, 0x65, 0x70], X25519: [0x2b, 0x65, 0x6e] };
function rawExport(k: { h: any; kind: string; curve: string; priv: boolean }, format: string, options: any): Buffer {
  if (options.passphrase !== undefined || options.cipher !== undefined) throw incompatible("The selected key encoding raw format does not support encryption.");
  const type = k.kind === "RSA" ? "rsa" : k.kind === "ECDSA" ? "ec" : k.kind.toLowerCase();
  const unsupported = () => incompatible("The selected key encoding " + format + " is not supported for " + type + " keys.");
  if (format !== "raw-public" && !k.priv) throw unsupported();
  if (isPqc(k.kind)) {
    if (format === "raw-public") return Buffer.from(k.h.pub);
    if (format === "raw-seed") return Buffer.from(k.h.seed);
    throw unsupported();
  }
  if (format === "raw-seed" || (k.kind !== "ECDSA" && k.kind !== "Ed25519" && k.kind !== "X25519")) throw unsupported();
  const jwk: any = native(() => ck.exportKey(k.h, "jwk"));
  if (format === "raw-private") {
    const d = Uint8Array.from(Buffer.from(jwk.d, "base64url"));
    if (k.kind !== "ECDSA" || d.length === curveBytes[k.curve]) return Buffer.from(d);
    const p = new Uint8Array(curveBytes[k.curve]);
    p.set(d, p.length - d.length);
    return Buffer.from(p);
  }
  if (k.kind !== "ECDSA") return Buffer.from(jwk.x, "base64url");
  const form = options.type ?? "uncompressed";
  if (form !== "uncompressed" && form !== "compressed" && form !== "hybrid") throw argValue("options.type", form);
  const pt = concat([Uint8Array.of(4), Uint8Array.from(Buffer.from(jwk.x, "base64url")), Uint8Array.from(Buffer.from(jwk.y, "base64url"))]);
  return Buffer.from(form === "uncompressed" ? pt : (native(() => ck.ecPoint(k.curve, pt, form)) as Uint8Array));
}
function rawImport(format: string, key: any, wantPrivate: boolean): AsymmetricKeyObject {
  if (wantPrivate && format === "raw-public") throw argValue("key.format", format);
  const data = key.key;
  if (!ArrayBuffer.isView(data) && !(data instanceof ArrayBuffer)) {
    throw argType("key.key", "an instance of ArrayBuffer, Buffer, TypedArray, or DataView", data);
  }
  const b = Uint8Array.from(bytes(data));
  const t = key.asymmetricKeyType;
  const kind = t === "ec" ? "ECDSA" : t === "ed25519" ? "Ed25519" : t === "x25519" ? "X25519" : typeof t === "string" && isPqc(t.toUpperCase()) ? t.toUpperCase() : undefined;
  if (kind === undefined) {
    if (t === "rsa" || t === "rsa-pss" || t === "dsa" || t === "dh") throw incompatible("The selected key encoding " + format + " is not supported for " + t + " keys.");
    if (t === "ed448" || t === "x448" || t === "ml-kem-512" || (typeof t === "string" && t.startsWith("slh-dsa-"))) notProvidedKey("The key type " + t);
    throw argValue("key.asymmetricKeyType", t);
  }
  const bad = () => argValue("key.key", data, "is invalid");
  if (isPqc(kind)) {
    if (format === "raw-private") throw incompatible("The selected key encoding raw-private is not supported for " + t + " keys.");
    if (format === "raw-seed") {
      if (b.length !== pqcSeedLen(kind)) throw bad();
      const k = pqcFromSeed(kind, b);
      return wantPrivate ? k : toPublic(k);
    }
    try {
      return pqcFromPublic(kind, b);
    } catch {
      throw bad();
    }
  }
  if (format === "raw-seed") throw incompatible("The selected key encoding raw-seed is not supported for " + t + " keys.");
  if (kind === "ECDSA") {
    if (typeof key.namedCurve !== "string") throw argType("key.namedCurve", "of type string", key.namedCurve);
    const curve = curveOf(key.namedCurve), n = curveBytes[curve];
    let d: Uint8Array | undefined, pt: Uint8Array;
    if (format === "raw-private") {
      if (b.length !== n) throw bad();
      let r: any;
      try {
        r = ck.ecdhKeys(curve, b);
      } catch {
        throw bad();
      }
      [d, pt] = r;
    } else {
      try {
        pt = ck.ecPoint(curve, b, "uncompressed");
      } catch {
        throw bad();
      }
    }
    const b64 = (x: Uint8Array) => Buffer.from(x).toString("base64url");
    const jwk: any = { kty: "EC", crv: curve, x: b64(pt.subarray(1, 1 + n)), y: b64(pt.subarray(1 + n)) };
    if (d !== undefined && wantPrivate) jwk.d = b64(d);
    const [h, priv] = native(() => ck.importKey("ECDSA", curve, "jwk", jwk));
    return wrapKey(h, "ECDSA", curve, priv);
  }
  if (b.length !== 32) throw bad();
  const oid = derTLV(0x30, derTLV(0x06, Uint8Array.from(okpOids[kind])));
  if (format === "raw-public") {
    const spki = derTLV(0x30, cat(oid, derTLV(0x03, cat(Uint8Array.of(0), b))));
    const [h] = native(() => ck.importKey(kind, "", "spki", spki));
    return wrapKey(h, kind, "", false);
  }
  const pkcs8 = derTLV(0x30, cat(Uint8Array.from([0x02, 0x01, 0x00]), oid, derTLV(0x04, derTLV(0x04, b))));
  const [h] = native(() => ck.importKey(kind, "", "pkcs8", pkcs8));
  const k = wrapKey(h, kind, "", true);
  return wantPrivate ? k : toPublic(k);
}

// importAny: a key of unknown kind in the format (spki, pkcs8, jwk), each kind tried in turn.
function importAny(format: string, data: any, wantPrivate: boolean | undefined): AsymmetricKeyObject {
  // JS11.4e, JS11.4o: the AKP keys (ML-KEM, ML-DSA) first
  if (format === "jwk" && data !== null && typeof data === "object" && data.kty === "AKP") return pqcJwk(data, wantPrivate);
  if (format !== "jwk") {
    const m = pqcImport(format, data);
    if (m !== undefined) return m;
  }
  let tries: [string, string][];
  if (format === "jwk") {
    if (data === null || typeof data !== "object") throw argType("key.key", "of type object", data);
    if (data.kty === "RSA") tries = [["RSA", ""]];
    else if (data.kty === "EC") {
      tries = [["ECDSA", curveOf(data.crv)]];
      // JS11.4e: a private JWK's d must give its public point (x, y)
      if (typeof data.d === "string" && typeof data.x === "string" && typeof data.y === "string") {
        let pub: Uint8Array | undefined;
        try {
          pub = ck.ecdhKeys(curveOf(data.crv), Uint8Array.from(Buffer.from(data.d, "base64url")))[1];
        } catch {}
        const want = concat([Uint8Array.of(4), Uint8Array.from(Buffer.from(data.x, "base64url")), Uint8Array.from(Buffer.from(data.y, "base64url"))]);
        if (pub !== undefined && !Buffer.from(pub).equals(Buffer.from(want))) throw nodeError(TypeError, "ERR_CRYPTO_INVALID_JWK", "Invalid JWK EC key");
      }
    }
    else if (data.kty === "OKP" && (data.crv === "Ed25519" || data.crv === "X25519")) tries = [[data.crv, ""]];
    else throw nodeError(TypeError, "ERR_CRYPTO_INVALID_JWK", "Invalid JWK data");
  } else {
    tries = [["RSA", ""], ["ECDSA", "P-256"], ["ECDSA", "P-384"], ["ECDSA", "P-521"], ["ECDSA", "P-224"], ["Ed25519", ""], ["X25519", ""]];
  }
  for (const [kind, curve] of tries) {
    let r: any;
    try {
      r = ck.importKey(kind, curve, format, data);
    } catch {
      continue;
    }
    const [h, priv] = r;
    if (wantPrivate !== undefined && priv !== wantPrivate) continue;
    return wrapKey(h, kind, curve, priv);
  }
  if (format === "jwk") throw nodeError(TypeError, "ERR_CRYPTO_INVALID_JWK", "Invalid JWK data");
  throw nodeError(Error, "ERR_OSSL_UNSUPPORTED", "error:1E08010C:DECODER routines::unsupported");
}

function pemBlock(text: string): { label: string; der: Uint8Array } {
  const m = /-----BEGIN ([A-Z0-9 ]+)-----([\s\S]*?)-----END \1-----/.exec(text);
  if (!m) throw nodeError(Error, "ERR_OSSL_UNSUPPORTED", "error:1E08010C:DECODER routines::unsupported");
  return { label: m[1], der: Uint8Array.from(Buffer.from(m[2].replace(/[^A-Za-z0-9+/=]/g, ""), "base64")) };
}

// toPublic: the public half of a private key (its JWK less the private members, imported again).
function toPublic(k: AsymmetricKeyObject): AsymmetricKeyObject {
  const s = handleOf.get(k)!;
  if (!s.priv) return k;
  if (isPqc(s.kind)) return pqcWrap(s.kind, undefined, s.h.pub);
  const jwk: any = native(() => ck.exportKey(s.h, "jwk"));
  for (const f of ["d", "p", "q", "dp", "dq", "qi"]) delete jwk[f];
  const [h] = native(() => ck.importKey(s.kind, s.curve, "jwk", jwk));
  return wrapKey(h, s.kind, s.curve, false);
}

function prepareKey(key: any, wantPrivate: boolean): AsymmetricKeyObject {
  if (key instanceof AsymmetricKeyObject) return key;
  if (key instanceof KeyObject) throw argValue("key", key, "is invalid");
  let format = "pem", type: any, data: any = key, encoding: any, passphrase: Uint8Array | undefined;
  if (key !== null && typeof key === "object" && !ArrayBuffer.isView(key) && !(key instanceof ArrayBuffer)) {
    if (key.key instanceof AsymmetricKeyObject) return key.key;
    if (Object.prototype.toString.call(key) === "[object CryptoKey]") notProvidedKey("A CryptoKey as a key");
    data = key.key;
    format = key.format ?? "pem";
    type = key.type;
    encoding = key.encoding;
    const pp = key.passphrase;
    if (pp !== undefined) passphrase = passphraseOf(pp);
  }
  if (rawFormats.has(format)) return rawImport(format, key, wantPrivate);
  if (format === "jwk") return importAny("jwk", data, data && data.d !== undefined ? true : wantPrivate ? true : undefined);
  if (typeof data !== "string" && !ArrayBuffer.isView(data) && !(data instanceof ArrayBuffer)) {
    throw argType("key", "of type string or an instance of ArrayBuffer, Buffer, TypedArray, DataView, KeyObject, or CryptoKey", data);
  }
  if (format === "der") {
    const der = Uint8Array.from(bytes(data, encoding));
    if (type === "pkcs8" && isEncryptedPkcs8(der)) return importDecrypted(() => pkcs8Decrypt(der, passphrase));
    // JS11.4o: a PKCS#1 key is private or public by its DER alone (RSAPrivateKey's nine INTEGERs, RSAPublicKey's two); a
    // public one where a private key is wanted fails to decode, as BoringSSL's does
    if (type === "pkcs1") {
      if (pkcs1IsPrivate(der)) return importAny("pkcs8", pkcs1ToPkcs8(der), true);
      if (wantPrivate) throw nodeError(Error, "ERR_OSSL_EVP_DECODE_ERROR", "error:06000066:public key routines:OPENSSL_internal:DECODE_ERROR");
      return importAny("spki", pkcs1ToSpki(der), false);
    }
    if (type === "sec1") return importAny("pkcs8", sec1ToPkcs8(der), true);
    if (type !== "spki" && type !== "pkcs8") throw argValue("key.type", type);
    return importAny(type, der, type === "pkcs8");
  }
  if (format !== "pem") throw argValue("key.format", format);
  const text = typeof data === "string" && (encoding === undefined || encoding === "utf8") ? data : Buffer.from(bytes(data, encoding)).toString("latin1");
  const legacy = pemDecrypt(text, passphrase);
  if (legacy !== undefined) {
    if (/-----BEGIN RSA PRIVATE KEY-----/.test(text)) return importDecrypted(() => pkcs1ToPkcs8(legacy));
    if (/-----BEGIN EC PRIVATE KEY-----/.test(text)) return importDecrypted(() => sec1ToPkcs8(legacy));
    return importDecrypted(() => legacy);
  }
  const { label, der } = pemBlock(text);
  if (label === "ENCRYPTED PRIVATE KEY") return importDecrypted(() => pkcs8Decrypt(der, passphrase));
  if (label === "PUBLIC KEY") {
    if (wantPrivate) throw nodeError(Error, "ERR_OSSL_UNSUPPORTED", "error:1E08010C:DECODER routines::unsupported");
    return importAny("spki", der, false);
  }
  if (label === "PRIVATE KEY") return importAny("pkcs8", der, true);
  if (label === "RSA PRIVATE KEY" && !/Proc-Type: 4,ENCRYPTED/.test(text)) return importAny("pkcs8", pkcs1ToPkcs8(der), true);
  if (label === "RSA PUBLIC KEY") {
    if (wantPrivate) throw nodeError(Error, "ERR_OSSL_UNSUPPORTED", "error:1E08010C:DECODER routines::unsupported");
    return importAny("spki", pkcs1ToSpki(der), false);
  }
  if (label === "EC PRIVATE KEY" && !/Proc-Type: 4,ENCRYPTED/.test(text)) return importAny("pkcs8", sec1ToPkcs8(der), true);
  if (label === "CERTIFICATE" && !wantPrivate) {
    // a certificate's subject public key (JS10.15's X509Certificate reads it)
    return importAny("spki", Uint8Array.from(new X509(text).publicKey.export({ type: "spki", format: "der" })), false);
  }
  if (label === "ENCRYPTED PRIVATE KEY" || /ENCRYPTED/.test(text)) notProvidedKey("An encrypted private key");
  notProvidedKey("The " + label + " PEM block");
}

// Encrypted private keys (JS11.4e): PKCS#8's EncryptedPrivateKeyInfo with PBES2 (RFC 8018 §6.2: PBKDF2 with HMAC-SHA-256,
// AES-CBC), and the traditional PEM encryption of pkcs1 and sec1 keys (RFC 1421's Proc-Type and DEK-Info headers, the key
// from MD5 over the passphrase and the IV's first 8 bytes, OpenSSL's EVP_BytesToKey with one iteration).
const pbeCiphers: Record<string, [number, number[]]> = {
  "aes-128-cbc": [16, [0x60, 0x86, 0x48, 0x01, 0x65, 0x03, 0x04, 0x01, 0x02]],
  "aes-192-cbc": [24, [0x60, 0x86, 0x48, 0x01, 0x65, 0x03, 0x04, 0x01, 0x16]],
  "aes-256-cbc": [32, [0x60, 0x86, 0x48, 0x01, 0x65, 0x03, 0x04, 0x01, 0x2a]],
};
const oidPbes2 = [0x2a, 0x86, 0x48, 0x86, 0xf7, 0x0d, 0x01, 0x05, 0x0d];
const oidPbkdf2 = [0x2a, 0x86, 0x48, 0x86, 0xf7, 0x0d, 0x01, 0x05, 0x0c];
const prfOids: Record<string, string> = { "2a864886f70d0207": "sha1", "2a864886f70d0208": "sha224", "2a864886f70d0209": "sha256", "2a864886f70d020a": "sha384", "2a864886f70d020b": "sha512" };
const derOid = (o: number[]) => derTLV(0x06, Uint8Array.from(o));
function derInteger(n: number): Uint8Array {
  const b: number[] = [];
  for (let v = n; v > 0; v = Math.floor(v / 256)) b.unshift(v & 0xff);
  if (b.length === 0 || b[0] & 0x80) b.unshift(0);
  return derTLV(0x02, Uint8Array.from(b));
}
function passphraseOf(p: any, name = "passphrase"): Uint8Array {
  const b = Uint8Array.from(bytes(p, undefined, name));
  if (b.length > 1024) throw nodeError(Error, "ERR_OSSL_PEM_BAD_PASSWORD_READ", "error:1E08010C:DECODER routines::unsupported");
  return b;
}
const badDecrypt = () => nodeError(Error, "ERR_OSSL_BAD_DECRYPT", "error:1C800064:Provider routines::bad decrypt");
function cbc(cipher: string, enc: boolean, key: Uint8Array, iv: Uint8Array, data: Uint8Array): Uint8Array {
  try {
    const c = enc ? createCipheriv(cipher, key, iv) : createDecipheriv(cipher, key, iv);
    return concat([c.update(data), c.final()]);
  } catch {
    throw badDecrypt();
  }
}
function cipherName(cipher: any): string {
  const n = String(cipher).toLowerCase();
  if (pbeCiphers[n] === undefined) throw nodeError(TypeError, "ERR_CRYPTO_UNKNOWN_CIPHER", "Unknown cipher");
  return n;
}
function pkcs8Encrypt(der: Uint8Array, cipher: string, pass: Uint8Array): Uint8Array {
  const [klen, oid] = pbeCiphers[cipher];
  const salt = Uint8Array.from(randomBytes(16)), iv = Uint8Array.from(randomBytes(16)), iter = 2048;
  const key = Uint8Array.from(pbkdf2Sync(pass, salt, iter, klen, "sha256"));
  const kdf = derTLV(0x30, cat(derOid(oidPbkdf2), derTLV(0x30, cat(derTLV(0x04, salt), derInteger(iter), derTLV(0x30, cat(derOid([0x2a, 0x86, 0x48, 0x86, 0xf7, 0x0d, 0x02, 0x09]), Uint8Array.from([5, 0])))))));
  const scheme = derTLV(0x30, cat(derOid(oid), derTLV(0x04, iv)));
  const alg = derTLV(0x30, cat(derOid(oidPbes2), derTLV(0x30, cat(kdf, scheme))));
  return derTLV(0x30, cat(alg, derTLV(0x04, cbc(cipher, true, key, iv, der))));
}
// isEncryptedPkcs8: an EncryptedPrivateKeyInfo's first member is the AlgorithmIdentifier (a SEQUENCE), a PrivateKeyInfo's
// its version (an INTEGER).
function isEncryptedPkcs8(der: Uint8Array): boolean {
  try {
    const seq = derAt(der, 0);
    return seq.tag === 0x30 && derAt(der, seq.start).tag === 0x30;
  } catch {
    return false;
  }
}
function pkcs8Decrypt(der: Uint8Array, pass: Uint8Array | undefined): Uint8Array {
  if (pass === undefined) throw nodeError(TypeError, "ERR_MISSING_PASSPHRASE", "Passphrase required for encrypted key");
  const hex = (a: number, b: number) => Buffer.from(der.subarray(a, b)).toString("hex");
  const unsupported = () => nodeError(Error, "ERR_OSSL_UNSUPPORTED", "error:1E08010C:DECODER routines::unsupported");
  const top = derAt(der, 0), alg = derAt(der, top.start), data = derAt(der, alg.end);
  const oid = derAt(der, alg.start);
  if (hex(oid.start, oid.end) !== Buffer.from(oidPbes2).toString("hex")) throw unsupported();
  const params = derAt(der, oid.end), kdf = derAt(der, params.start), scheme = derAt(der, kdf.end);
  const kdfOid = derAt(der, kdf.start);
  if (hex(kdfOid.start, kdfOid.end) !== Buffer.from(oidPbkdf2).toString("hex")) throw unsupported();
  const kp = derAt(der, kdfOid.end), salt = derAt(der, kp.start), iterE = derAt(der, salt.end);
  let iter = 0;
  for (let i = iterE.start; i < iterE.end; i++) iter = iter * 256 + der[i];
  let prf = "sha1", i = iterE.end;
  while (i < kp.end) {
    const e = derAt(der, i);
    if (e.tag === 0x30) {
      const po = derAt(der, e.start);
      prf = prfOids[hex(po.start, po.end)] ?? "";
      if (prf === "") throw unsupported();
    }
    i = e.end;
  }
  const so = derAt(der, scheme.start), ivE = derAt(der, so.end);
  const soHex = hex(so.start, so.end);
  const cipher = Object.keys(pbeCiphers).find((c) => Buffer.from(pbeCiphers[c][1]).toString("hex") === soHex);
  if (cipher === undefined) throw unsupported();
  const key = Uint8Array.from(pbkdf2Sync(pass, der.subarray(salt.start, salt.end), iter, pbeCiphers[cipher][0], prf));
  return cbc(cipher, false, key, der.slice(ivE.start, ivE.end), der.subarray(data.start, data.end));
}
function bytesToKey(pass: Uint8Array, salt: Uint8Array, len: number): Uint8Array {
  const parts: Uint8Array[] = [];
  let prev = new Uint8Array(0), n = 0;
  while (n < len) {
    prev = Uint8Array.from(createHash("md5").update(concat([prev, pass, salt])).digest());
    parts.push(prev);
    n += prev.length;
  }
  return concat(parts).slice(0, len);
}
function pemEncrypt(label: string, der: Uint8Array, cipher: string, pass: Uint8Array): string {
  const iv = Uint8Array.from(randomBytes(16));
  const body = cbc(cipher, true, bytesToKey(pass, iv.subarray(0, 8), pbeCiphers[cipher][0]), iv, der);
  const b64 = Buffer.from(body).toString("base64").replace(/.{64}/g, "$&\n").replace(/\n$/, "");
  return "-----BEGIN " + label + "-----\nProc-Type: 4,ENCRYPTED\nDEK-Info: " + cipher.toUpperCase() + "," + Buffer.from(iv).toString("hex").toUpperCase() +
    "\n\n" + b64 + "\n-----END " + label + "-----\n";
}
// pemDecrypt: a traditional PEM block's DER, decrypted when its headers say it is encrypted.
function pemDecrypt(text: string, pass: Uint8Array | undefined): Uint8Array | undefined {
  const m = /-----BEGIN ([A-Z0-9 ]+)-----\r?\n((?:[A-Za-z-]+:[^\n]*\n)+)\r?\n?([\s\S]*?)-----END \1-----/.exec(text);
  if (!m || !/Proc-Type: 4,ENCRYPTED/.test(m[2])) return undefined;
  const dek = /DEK-Info: ([A-Za-z0-9-]+),([0-9A-Fa-f]+)/.exec(m[2]);
  if (pass === undefined) throw nodeError(TypeError, "ERR_MISSING_PASSPHRASE", "Passphrase required for encrypted key");
  const cipher = dek ? dek[1].toLowerCase() : "";
  if (pbeCiphers[cipher] === undefined) throw nodeError(Error, "ERR_OSSL_UNSUPPORTED", "error:1E08010C:DECODER routines::unsupported");
  const iv = Uint8Array.from(Buffer.from(dek![2], "hex"));
  const body = Uint8Array.from(Buffer.from(m[3].replace(/[^A-Za-z0-9+/=]/g, ""), "base64"));
  return cbc(cipher, false, bytesToKey(pass, iv.subarray(0, 8), pbeCiphers[cipher][0]), iv, body);
}
// importDecrypted: a decrypted key imported; one that does not parse was decrypted by a wrong passphrase.
function importDecrypted(der: () => Uint8Array): AsymmetricKeyObject {
  const d = der();
  try {
    return importAny("pkcs8", d, true);
  } catch {
    throw badDecrypt();
  }
}
// toSec1: a PKCS#8 EC key's ECPrivateKey with its curve's OID ([0] parameters, which PKCS#8 keeps in the AlgorithmIdentifier).
function toSec1(pkcs8: Uint8Array): Uint8Array {
  const seq = derAt(pkcs8, 0), ver = derAt(pkcs8, seq.start), alg = derAt(pkcs8, ver.end), inner = derAt(pkcs8, alg.end);
  const curve = derAt(pkcs8, derAt(pkcs8, alg.start).end);
  const ec = pkcs8.subarray(inner.start, inner.end), es = derAt(ec, 0);
  const parts: Uint8Array[] = [];
  let i = es.start, hasCurve = false;
  while (i < es.end) {
    const e = derAt(ec, i);
    if (e.tag === 0xa0) hasCurve = true;
    if (e.tag === 0xa1 && !hasCurve) { parts.push(derTLV(0xa0, pkcs8.slice(curve.start - 2, curve.end))); hasCurve = true; }
    parts.push(ec.slice(i, e.end));
    if (e.tag === 0x04 && i + (e.end - i) === es.end && !hasCurve) { parts.push(derTLV(0xa0, pkcs8.slice(curve.start - 2, curve.end))); hasCurve = true; }
    i = e.end;
  }
  return derTLV(0x30, cat(...parts));
}

export function createPrivateKey(key: any): PrivateKeyObject {
  if (key instanceof KeyObject) throw argType("key", "of type string or an instance of ArrayBuffer, Buffer, TypedArray, or DataView", key);
  const k = prepareKey(key, true);
  if (k.type !== "private") throw nodeError(Error, "ERR_OSSL_UNSUPPORTED", "error:1E08010C:DECODER routines::unsupported");
  return k as PrivateKeyObject;
}
export function createPublicKey(key: any): PublicKeyObject {
  if (key instanceof KeyObject && key.type !== "private") {
    throw nodeError(TypeError, "ERR_CRYPTO_INVALID_KEY_OBJECT_TYPE", "Invalid key object type " + key.type + ", expected private.");
  }
  return toPublic(prepareKey(key, false)) as PublicKeyObject;
}

function encodeKey(k: AsymmetricKeyObject, enc: any): any {
  return enc === undefined ? k : k.export(enc);
}
// rawEncodings (JS11.4o): a raw format only on its side (raw-public for the public key, raw-private and raw-seed for the private)
function rawEncodings(options: any): void {
  const pf = options?.publicKeyEncoding?.format, sf = options?.privateKeyEncoding?.format;
  if (pf === "raw-private" || pf === "raw-seed") throw argValue("options.publicKeyEncoding.format", pf);
  if (sf === "raw-public") throw argValue("options.privateKeyEncoding.format", sf);
  const se = options?.privateKeyEncoding;
  if (rawFormats.has(sf) && (se.cipher !== undefined || se.passphrase !== undefined)) {
    throw incompatible("The selected key encoding raw format does not support encryption.");
  }
}
export function generateKeyPairSync(type: any, options?: any): any {
  if (typeof type !== "string") throw argType("type", "of type string", type);
  rawEncodings(options);
  const pqc = type.toUpperCase();
  if (type === type.toLowerCase() && isPqc(pqc)) {
    const none = new Uint8Array(0);
    const [seed, pub] = native(() => (isMldsa(pqc) ? ck.mldsaKeys(mldsaLevel(pqc), none) : ck.mlkemKeys(mlkemBits(pqc), none)));
    return { publicKey: encodeKey(pqcWrap(pqc, undefined, pub), options?.publicKeyEncoding), privateKey: encodeKey(pqcWrap(pqc, seed, pub), options?.privateKeyEncoding) };
  }
  let kind: string, curve = "", bits = 0, exp = new Uint8Array(0);
  if (type === "rsa") {
    kind = "RSA";
    bits = options?.modulusLength;
    if (!Number.isInteger(bits)) throw argType("options.modulusLength", "of type number", bits);
    let e = options?.publicExponent ?? 0x10001;
    const eb: number[] = [];
    while (e > 0) {
      eb.unshift(e & 0xff);
      e = Math.floor(e / 256);
    }
    exp = Uint8Array.from(eb);
  } else if (type === "ec") {
    kind = "ECDSA";
    if (typeof options?.namedCurve !== "string") throw argType("options.namedCurve", "of type string", options?.namedCurve);
    curve = options.namedCurve === "secp224r1" || options.namedCurve === "P-224" ? "P-224" : curveOf(options.namedCurve);
  } else if (type === "ed25519") kind = "Ed25519";
  else if (type === "x25519") kind = "X25519";
  else if (type === "rsa-pss" && (options?.hash !== undefined || options?.mgf1Hash !== undefined)) {
    // DEP0154: the deprecated options warn first (Node's emitWarning reads process.noDeprecation, a throw there propagates)
    if (!g.process.noDeprecation) {
      g.process.emitWarning("The hash and mgf1Hash options are deprecated. Use hashAlgorithm and mgf1HashAlgorithm instead.", "DeprecationWarning", "DEP0154");
    }
    notProvidedKey("The key type " + type);
  } else if (type === "rsa-pss" || type === "dsa" || type === "dh" || type === "ed448" || type === "x448") notProvidedKey("The key type " + type);
  else throw argValue("type", type, "must be a supported key type");
  const [pub, priv] = native(() => ck.generate(kind, curve, bits, exp));
  const publicKey = wrapKey(pub, kind, curve, false), privateKey = wrapKey(priv, kind, curve, true);
  return { publicKey: encodeKey(publicKey, options?.publicKeyEncoding), privateKey: encodeKey(privateKey, options?.privateKeyEncoding) };
}
export function generateKeyPair(type: any, options: any, cb?: any): void {
  if (typeof options === "function") {
    cb = options;
    options = undefined;
  }
  validateFunction(cb, "callback");
  let r: any;
  try {
    r = generateKeyPairSync(type, options);
  } catch (e) {
    later(() => cb(e));
    return;
  }
  later(() => cb(null, r.publicKey, r.privateKey));
}
export function generateKeySync(type: any, options: any): SecretKeyObject {
  if (typeof type !== "string") throw argType("type", "of type string", type);
  const length = options?.length;
  if (type === "hmac") {
    if (!Number.isInteger(length)) throw argType("options.length", "of type number", length);
    if (length < 8 || length > 2 ** 31 - 1) throw outOfRange("options.length", ">= 8 && <= 2147483647", length);
  } else if (type === "aes") {
    if (length !== 128 && length !== 192 && length !== 256) {
      throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The property 'options.length' must be one of: 128, 192, 256. Received " + (typeof length === "string" ? "'" + length + "'" : String(length)));
    }
  } else throw argValue("type", type, "must be a supported key type");
  const b = Buffer.alloc(Math.floor(length / 8));
  cn.randomFill(b);
  return createSecretKey(b);
}
export function generateKey(type: any, options: any, cb: any): void {
  validateFunction(cb, "callback");
  const k = generateKeySync(type, options);
  later(() => cb(null, k));
}

// The signatures: RSASSA-PKCS1-v1_5 (or PSS with the padding RSA_PKCS1_PSS_PADDING), ECDSA (dsaEncoding der, the default, or
// ieee-p1363) and Ed25519 (no digest).
// JS11.4e: SHA-224, MD5 and SHA-3 too, and the RSA- and WithRSAEncryption spellings of a signature's digest.
const webHash: Record<string, string> = { sha1: "SHA-1", sha224: "SHA-224", sha256: "SHA-256", sha384: "SHA-384", sha512: "SHA-512", md5: "MD5",
  "sha3-256": "SHA3-256", "sha3-384": "SHA3-384", "sha3-512": "SHA3-512" };
const hashLen: Record<string, number> = { "SHA-1": 20, "SHA-224": 28, "SHA-256": 32, "SHA-384": 48, "SHA-512": 64, "MD5": 16, "SHA3-256": 32, "SHA3-384": 48, "SHA3-512": 64 };
function sigHash(alg: any): string {
  const a = String(alg).toLowerCase(), rw = /^(md5|sha1|sha224|sha256|sha384|sha512)withrsaencryption$/.exec(a);
  const n = rw ? rw[1] : a === "rsa-md5" ? "md5" : digestName(String(alg));
  if (n === undefined) throw new Error("Invalid digest: " + alg);
  const w = webHash[n];
  if (w === undefined) notProvidedKey("The digest " + alg + " in a signature");
  return w;
}
function derInt(b: Uint8Array): number[] {
  let i = 0;
  while (i < b.length - 1 && b[i] === 0) i++;
  const v = Array.from(b.subarray(i));
  if (v[0] & 0x80) v.unshift(0);
  return [0x02, v.length, ...v];
}
function p1363ToDer(sig: Uint8Array): Uint8Array {
  const n = sig.length / 2;
  const body = [...derInt(sig.subarray(0, n)), ...derInt(sig.subarray(n))];
  const len = body.length < 128 ? [body.length] : [0x81, body.length];
  return Uint8Array.from([0x30, ...len, ...body]);
}
function derToP1363(der: Uint8Array, n: number): Uint8Array | undefined {
  let i = 0;
  if (der[i++] !== 0x30) return undefined;
  let len = der[i++];
  if (len === 0x81) len = der[i++];
  if (i + len !== der.length) return undefined;
  const out = new Uint8Array(2 * n);
  for (let part = 0; part < 2; part++) {
    if (der[i++] !== 0x02) return undefined;
    const l = der[i++];
    let v = der.subarray(i, i + l);
    i += l;
    while (v.length > n && v[0] === 0) v = v.subarray(1);
    if (v.length > n) return undefined;
    out.set(v, part * n + n - v.length);
  }
  return i === der.length ? out : undefined;
}
const curveBytes: Record<string, number> = { "P-224": 28, "P-256": 32, "P-384": 48, "P-521": 66 };
function keyOptions(key: any): any {
  const o = key !== null && typeof key === "object" && !(key instanceof KeyObject) && !ArrayBuffer.isView(key) && !(key instanceof ArrayBuffer) ? key : {};
  // JS11.4e: dsaEncoding is der or ieee-p1363
  const de = o.dsaEncoding;
  if (de !== undefined && de !== "der" && de !== "ieee-p1363") {
    throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The property 'options.dsaEncoding' is invalid. Received " + (typeof de === "string" ? "'" + de + "'" : String(de)));
  }
  // JS11.4o: padding and saltLength are 32-bit integers (Node's check: value === value >> 0; -0 is 0)
  for (const f of ["padding", "saltLength"]) {
    const v = o[f];
    if (v !== undefined && (typeof v !== "number" || v !== v >> 0)) {
      throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The property 'options." + f + "' is invalid. Received " + (typeof v === "string" ? "'" + v + "'" : String(v)));
    }
  }
  return o;
}
// JS11.4o: ML-DSA signs the message itself under an optional context (FIPS 204's ctx, at most 255 bytes); a digest named for
// it is refused as BoringSSL refuses it, and a context for any other key fails as Node's "Context parameter is unsupported".
const commandNotSupported = () => nodeError(Error, "ERR_OSSL_EVP_COMMAND_NOT_SUPPORTED", "public key routines:OPENSSL_internal:COMMAND_NOT_SUPPORTED");
function sigContext(o: any, kind: string): Uint8Array {
  const c = o.context;
  if (!isMldsa(kind)) {
    if (c !== undefined) throw nodeError(Error, "ERR_CRYPTO_OPERATION_FAILED", "Context parameter is unsupported");
    return new Uint8Array(0);
  }
  if (c === undefined) return new Uint8Array(0);
  if (!ArrayBuffer.isView(c) && !(c instanceof ArrayBuffer)) throw argType("options.context", "an instance of ArrayBuffer, Buffer, TypedArray, or DataView", c);
  const b = Uint8Array.from(bytes(c));
  if (b.length > 255) throw outOfRange("options.context.byteLength", "<= 255", b.length);
  return b;
}
function signWith(
alg: any, data: Uint8Array, key: any): Buffer {
  const o = keyOptions(key);
  const k = prepareKey(key, true);
  const s = handleOf.get(k)!;
  if (!s.priv) throw nodeError(TypeError, "ERR_CRYPTO_INVALID_KEY_OBJECT_TYPE", "Invalid key object type public, expected private.");
  const ctx = sigContext(o, s.kind);
  if (isMldsa(s.kind)) {
    if (alg !== undefined && alg !== null) throw commandNotSupported();
    return Buffer.from(native(() => ck.mldsaSign(mldsaLevel(s.kind), s.h.seed, data, ctx)) as Uint8Array);
  }
  if (isPqc(s.kind)) throw nodeError(Error, "ERR_CRYPTO_OPERATION_FAILED", "Operation not supported for this key type");
  if (s.kind === "Ed25519") return Buffer.from(native(() => ck.sign("Ed25519", s.h, "", 0, data)) as Uint8Array);
  if (s.kind === "X25519") throw nodeError(Error, "ERR_CRYPTO_OPERATION_FAILED", "Operation not supported for this key type");
  const hash = sigHash(alg ?? "sha256");
  if (s.kind === "ECDSA") {
    const sig = native(() => ck.sign("ECDSA", s.h, hash, 0, data)) as Uint8Array;
    return Buffer.from(o.dsaEncoding === "ieee-p1363" ? sig : p1363ToDer(sig));
  }
  if (o.padding === constants.RSA_PKCS1_PSS_PADDING) {
    const [, modulus] = ck.keyInfo(s.h);
    let salt = o.saltLength ?? constants.RSA_PSS_SALTLEN_MAX_SIGN;
    if (salt === constants.RSA_PSS_SALTLEN_DIGEST) salt = hashLen[hash];
    else if (salt === constants.RSA_PSS_SALTLEN_MAX_SIGN) salt = Math.ceil((modulus - 1) / 8) - hashLen[hash] - 2;
    return Buffer.from(native(() => ck.sign("RSA-PSS", s.h, hash, salt, data)) as Uint8Array);
  }
  return Buffer.from(native(() => ck.sign("RSASSA-PKCS1-v1_5", s.h, hash, 0, data)) as Uint8Array);
}
function verifyWith(alg: any, data: Uint8Array, key: any, sig: Uint8Array): boolean {
  const o = keyOptions(key);
  const k = toPublic(prepareKey(key, false));
  const s = handleOf.get(k)!;
  const ctx = sigContext(o, s.kind);
  if (isMldsa(s.kind)) {
    if (alg !== undefined && alg !== null) throw commandNotSupported();
    return native(() => ck.mldsaVerify(mldsaLevel(s.kind), s.h.pub, data, sig, ctx));
  }
  if (isPqc(s.kind)) throw nodeError(Error, "ERR_CRYPTO_OPERATION_FAILED", "Operation not supported for this key type");
  if (s.kind === "Ed25519") return native(() => ck.verify("Ed25519", s.h, "", 0, sig, data));
  if (s.kind === "X25519") throw nodeError(Error, "ERR_CRYPTO_OPERATION_FAILED", "Operation not supported for this key type");
  const hash = sigHash(alg ?? "sha256");
  if (s.kind === "ECDSA") {
    const p = o.dsaEncoding === "ieee-p1363" ? sig : derToP1363(sig, curveBytes[s.curve]);
    if (p === undefined || p.length !== 2 * curveBytes[s.curve]) return false;
    return native(() => ck.verify("ECDSA", s.h, hash, 0, p, data));
  }
  if (o.padding === constants.RSA_PKCS1_PSS_PADDING) {
    let salt = o.saltLength ?? constants.RSA_PSS_SALTLEN_AUTO;
    if (salt === constants.RSA_PSS_SALTLEN_DIGEST) salt = hashLen[hash];
    // JS11.4 CR: the natives' -2 accepts any salt length (RSA_PSS_SALTLEN_AUTO); 0 is an empty salt, as Node's saltLength 0 is
    return native(() => ck.verify("RSA-PSS", s.h, hash, salt, sig, data));
  }
  return native(() => ck.verify("RSASSA-PKCS1-v1_5", s.h, hash, 0, sig, data));
}

// Sign and Verify are Writables, as Node's are (JS11.4e: _write)
class SignBase extends (Writable as any) {
  #alg: string;
  #parts: Uint8Array[] = [];
  constructor(alg: any, options?: any) {
    super(options);
    if (typeof alg !== "string") throw argType("algorithm", "of type string", alg);
    if (digestName(alg) === undefined && !/^((md5|sha1|sha224|sha256|sha384|sha512)withrsaencryption|rsa-md5)$/i.test(alg)) throw new Error("Invalid digest: " + alg);
    this.#alg = alg;
  }
  _write(chunk: any, enc: any, cb: any) {
    this.update(chunk, enc === "buffer" ? undefined : enc);
    cb();
  }
  update(data: any, enc?: any): this {
    if (typeof data !== "string" && !ArrayBuffer.isView(data)) throw argType("data", "of type string or an instance of Buffer, TypedArray, or DataView", data);
    this.#parts.push(Uint8Array.from(bytes(data, enc)));
    return this;
  }
  protected data(): Uint8Array {
    return concat(this.#parts);
  }
  protected alg(): string {
    return this.#alg;
  }
}
class SignClass extends SignBase {
  sign(key: any, enc?: any): any {
    if (key === undefined || key === null) throw nodeError(Error, "ERR_CRYPTO_SIGN_KEY_REQUIRED", "No key provided to sign");
    return out(signWith(this.alg(), this.data(), key), enc);
  }
}
class VerifyClass extends SignBase {
  verify(key: any, sig: any, enc?: any): boolean {
    return verifyWith(this.alg(), this.data(), key, Uint8Array.from(bytes(sig, enc, "signature")));
  }
}
// JS11.4o: named Sign and Verify, as Node's constructors are
Object.defineProperty(SignClass, "name", { value: "Sign" });
Object.defineProperty(VerifyClass, "name", { value: "Verify" });
export const Sign: any = new Proxy(SignClass, { apply: (C: any, _this: any, args: any[]) => new C(...args) });
export const Verify: any = new Proxy(VerifyClass, { apply: (C: any, _this: any, args: any[]) => new C(...args) });
export function createSign(alg: any, options?: any): SignClass {
  return new SignClass(alg, options);
}
export function createVerify(alg: any, options?: any): VerifyClass {
  return new VerifyClass(alg, options);
}
export function sign(alg: any, data: any, key: any, cb?: any): any {
  if (alg !== null && alg !== undefined && typeof alg !== "string") throw argType("algorithm", "of type string", alg);
  const d = Uint8Array.from(bytes(data, undefined, "data"));
  if (cb !== undefined) {
    validateFunction(cb, "callback");
    let r: any;
    try {
      r = signWith(alg, d, key);
    } catch (e) {
      later(() => cb(e));
      return;
    }
    later(() => cb(null, r));
    return;
  }
  return signWith(alg, d, key);
}
export function verify(alg: any, data: any, key: any, signature: any, cb?: any): any {
  if (alg !== null && alg !== undefined && typeof alg !== "string") throw argType("algorithm", "of type string", alg);
  const d = Uint8Array.from(bytes(data, undefined, "data"));
  if (!ArrayBuffer.isView(signature)) throw argType("signature", "an instance of Buffer, TypedArray, or DataView", signature);
  const sg = Uint8Array.from(bytes(signature, undefined, "signature"));
  if (cb !== undefined) {
    validateFunction(cb, "callback");
    let r: any;
    try {
      r = verifyWith(alg, d, key, sg);
    } catch (e) {
      later(() => cb(e));
      return;
    }
    later(() => cb(null, r));
    return;
  }
  return verifyWith(alg, d, key, sg);
}

// RSA's encryption: OAEP (the default, oaepHash sha1 by default, oaepLabel); PKCS#1 v1.5 and no padding are not provided.
function oaep(enc: boolean, key: any, buffer: any, wantPrivate: boolean): Buffer {
  const o = keyOptions(key);
  let k = prepareKey(key, wantPrivate);
  if (enc && k.type === "private") k = toPublic(k);
  const s = handleOf.get(k)!;
  if (s.kind !== "RSA") throw nodeError(Error, "ERR_CRYPTO_OPERATION_FAILED", "Operation not supported for this key type");
  const padding = o.padding ?? constants.RSA_PKCS1_OAEP_PADDING;
  // JS11.4o: PKCS#1 v1.5 decryption is refused (Node's CVE-2023-46809 change; Bun refuses it too), and oaepHash and oaepLabel are typed
  if (!enc && padding === constants.RSA_PKCS1_PADDING) {
    throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "RSA_PKCS1_PADDING is no longer supported for private decryption");
  }
  if (o.oaepHash !== undefined && typeof o.oaepHash !== "string") throw argType("options.oaepHash", "of type string", o.oaepHash);
  if (o.oaepLabel !== undefined && !ArrayBuffer.isView(o.oaepLabel) && !(o.oaepLabel instanceof ArrayBuffer)) {
    throw argType("options.oaepLabel", "an instance of ArrayBuffer, Buffer, TypedArray, or DataView", o.oaepLabel);
  }
  if (padding === constants.RSA_PKCS1_PADDING || padding === constants.RSA_NO_PADDING) return rsaPadded(enc, !enc, key, buffer, wantPrivate);
  if (padding !== constants.RSA_PKCS1_OAEP_PADDING) notProvidedKey("RSA's padding " + padding);
  let hash: string;
  try {
    hash = sigHash(o.oaepHash ?? "sha1");
  } catch {
    throw nodeError(Error, "ERR_OSSL_EVP_INVALID_DIGEST", "error:0300009B:digital envelope routines::invalid digest");
  }
  const label = o.oaepLabel === undefined ? new Uint8Array(0) : Uint8Array.from(bytes(o.oaepLabel, undefined, "options.oaepLabel"));
  const data = Uint8Array.from(bytes(buffer, o.encoding, "buffer"));
  return Buffer.from(native(() => ck.rsaOaep(enc, s.h, hash, label, data)) as Uint8Array);
}
export function publicEncrypt(key: any, buffer: any): Buffer {
  return oaep(true, key, buffer, false);
}
export function privateDecrypt(key: any, buffer: any): Buffer {
  return oaep(false, key, buffer, true);
}

// RSA's PKCS#1 v1.5 padding (RFC 8017 §7.2 and §8.2's encodings, types 2 and 1) and no padding (JS11.4e): raw RSA over the
// key's JWK members by the natives' modular exponentiation.
function rsaRaw(k: AsymmetricKeyObject, usePrivate: boolean, m: Uint8Array): Uint8Array {
  const s = handleOf.get(k)!;
  if (s.kind !== "RSA") throw nodeError(Error, "ERR_CRYPTO_OPERATION_FAILED", "Operation not supported for this key type");
  const jwk: any = native(() => ck.exportKey(s.h, "jwk"));
  const b64 = (x: string) => Uint8Array.from(Buffer.from(x, "base64url"));
  const n = b64(jwk.n);
  const out = ck.modExp(m, b64(usePrivate ? jwk.d : jwk.e), n) as Uint8Array;
  const r = new Uint8Array(n.length);
  r.set(out, n.length - out.length);
  return r;
}
function rsaModLen(k: AsymmetricKeyObject): number {
  const jwk: any = native(() => ck.exportKey(handleOf.get(k)!.h, "jwk"));
  return Buffer.from(jwk.n, "base64url").length;
}
function rsaPadded(enc: boolean, usePrivate: boolean, key: any, buffer: any, wantPrivate: boolean): Buffer {
  const o = keyOptions(key);
  let k = prepareKey(key, wantPrivate);
  if (!usePrivate && k.type === "private") k = toPublic(k);
  if (handleOf.get(k)!.kind !== "RSA") throw nodeError(Error, "ERR_CRYPTO_OPERATION_FAILED", "Operation not supported for this key type");
  const padding = o.padding ?? (usePrivate === enc ? constants.RSA_PKCS1_PADDING : constants.RSA_PKCS1_OAEP_PADDING);
  const data = Uint8Array.from(bytes(buffer, o.encoding, "buffer"));
  const kl = rsaModLen(k);
  const fail = (m: string) => nodeError(Error, "ERR_OSSL_RSA_" + m.toUpperCase().replace(/ /g, "_"), "error:0400006E:RSA routines::" + m);
  if (padding === constants.RSA_NO_PADDING) {
    if (data.length !== kl) throw nodeError(Error, "ERR_OSSL_RSA_DATA_TOO_LARGE_FOR_KEY_SIZE", "error:0200006E:rsa routines::data too large for key size");
    return Buffer.from(rsaRaw(k, usePrivate, data));
  }
  if (padding !== constants.RSA_PKCS1_PADDING) notProvidedKey("RSA's padding " + padding);
  if (enc) {
    if (data.length > kl - 11) throw nodeError(Error, "ERR_OSSL_RSA_DATA_TOO_LARGE_FOR_KEY_SIZE", "error:0200006E:rsa routines::data too large for key size");
    const em = new Uint8Array(kl);
    em[1] = usePrivate ? 1 : 2;
    const ps = em.subarray(2, kl - data.length - 1);
    if (usePrivate) ps.fill(0xff);
    else for (let i = 0; i < ps.length; i++) { let b = 0; while (b === 0) b = randomBytes(1)[0]; ps[i] = b; }
    em.set(data, kl - data.length);
    return Buffer.from(rsaRaw(k, usePrivate, em));
  }
  if (data.length !== kl) throw fail("data len not equal to mod len");
  const em = rsaRaw(k, usePrivate, data);
  const type = usePrivate ? 2 : 1;
  let i = 2;
  if (em[0] !== 0 || em[1] !== type) throw fail(type === 1 ? "invalid padding" : "padding check failed");
  while (i < em.length && em[i] !== 0) {
    if (type === 1 && em[i] !== 0xff) throw fail("bad pad byte count");
    i++;
  }
  if (i === em.length || i < 10) throw fail(type === 1 ? "bad pad byte count" : "padding check failed");
  return Buffer.from(em.subarray(i + 1));
}

// scrypt (RFC 7914, the natives' kdf.go): options N (or cost), r (blockSize), p (parallelization) and maxmem, as Node's.
function scryptArgs(password: any, salt: any, keylen: any, options: any): [Uint8Array, Uint8Array, number, number, number, number] {
  // the buffers are taken as views first and copied once the options are read (a getter may detach them)
  const pwv = bytes(password, undefined, "password"), slv = bytes(salt, undefined, "salt");
  validateInteger(keylen, "keylen", 0, 2147483647);
  const o = options ?? {};
  const pick = (a: string, b: string, d: number) => {
    // each option read once (JS11.4o: a getter runs once, as Node reads it)
    const va = o[a], vb = o[b];
    if (va !== undefined && vb !== undefined) throw nodeError(TypeError, "ERR_INCOMPATIBLE_OPTION_PAIR", 'Option "' + a + '" cannot be used in combination with option "' + b + '"');
    const v = va ?? vb ?? d;
    validateInteger(v, b, 0, 2147483647);
    return v;
  };
  const N = pick("N", "cost", 16384), r = pick("r", "blockSize", 8), p = pick("p", "parallelization", 1);
  const maxmem = o.maxmem ?? 32 << 20;
  validateInteger(maxmem, "maxmem", 0, Number.MAX_SAFE_INTEGER);
  if (N < 2 || (N & (N - 1)) !== 0 || r < 1 || p < 1 || 128 * N * r > maxmem) {
    throw nodeError(RangeError, "ERR_CRYPTO_INVALID_SCRYPT_PARAMS", "Invalid scrypt params: error:030000E8:digital envelope routines::memory limit exceeded");
  }
  // a view detached meanwhile holds nothing (JS11.4o)
  const copy = (v: Uint8Array) => (v.byteLength === 0 ? new Uint8Array(0) : Uint8Array.from(v));
  return [copy(pwv), copy(slv), N, r, p, keylen];
}
export function scryptSync(password: any, salt: any, keylen: any, options?: any): Buffer {
  const [pw, sl, N, r, p, len] = scryptArgs(password, salt, keylen, options);
  return Buffer.from(native(() => ck.scrypt(pw, sl, N, r, p, len)) as Uint8Array);
}
export function scrypt(password: any, salt: any, keylen: any, options: any, cb?: any): void {
  if (typeof options === "function") { cb = options; options = undefined; }
  const args = scryptArgs(password, salt, keylen, options);
  validateFunction(cb, "callback");
  // the output is allocated before the job, as Bun does: over Bun's synthetic memory limit (its test flag
  // BUN_FEATURE_FLAG_SYNTHETIC_MEMORY_LIMIT, honoured here alone) the allocation fails and the call throws
  const limit = Number(g.process?.env?.BUN_FEATURE_FLAG_SYNTHETIC_MEMORY_LIMIT);
  if (limit > 0 && args[5] > limit) throw nodeError(RangeError, "ERR_OUT_OF_MEMORY", "Out of memory");
  later(() => {
    let out: Buffer;
    try {
      out = Buffer.from(native(() => ck.scrypt(...args)) as Uint8Array);
    } catch (e) {
      cb(e);
      return;
    }
    cb(null, out);
  });
}

// Argon2 (RFC 9106, the natives' kdf.go): crypto.argon2Sync and argon2 as Node's documentation states them.
function argon2Args(algorithm: any, parameters: any): any[] {
  if (typeof algorithm !== "string") throw argType("algorithm", "of type string", algorithm);
  const type = ["argon2d", "argon2i", "argon2id"].indexOf(algorithm);
  if (type < 0) throw argValue("algorithm", algorithm, "must be one of: 'argon2d', 'argon2i', 'argon2id'");
  if (parameters === null || typeof parameters !== "object") throw argType("parameters", "of type object", parameters);
  const buf = (name: string, optional: boolean) => {
    const v = parameters[name];
    if (v === undefined && optional) return new Uint8Array(0);
    if (typeof v !== "string" && !ArrayBuffer.isView(v) && !(v instanceof ArrayBuffer) && !(typeof SharedArrayBuffer !== "undefined" && v instanceof SharedArrayBuffer)) {
      throw argType("parameters." + name, "of type string or an instance of ArrayBuffer, Buffer, TypedArray, or DataView", v);
    }
    if (typeof v === "string") return Uint8Array.from(Buffer.from(v, "utf8"));
    try {
      return v instanceof ArrayBuffer || (typeof SharedArrayBuffer !== "undefined" && v instanceof SharedArrayBuffer)
        ? Uint8Array.from(new Uint8Array(v)) : Uint8Array.from(new Uint8Array(v.buffer, v.byteOffset, v.byteLength));
    } catch {
      return new Uint8Array(0);
    }
  };
  const message = buf("message", false), nonce = buf("nonce", false);
  const num = (name: string) => {
    const v = parameters[name];
    if (typeof v !== "number") throw argType("parameters." + name, "of type number", v);
    return v;
  };
  const parallelism = num("parallelism"), tagLength = num("tagLength"), memory = num("memory"), passes = num("passes");
  const secret = buf("secret", true), associatedData = buf("associatedData", true);
  const U32 = 4294967295;
  if (nonce.length < 8 || nonce.length > U32) throw outOfRange("parameters.nonce.byteLength", ">= 8 && <= " + U32, nonce.length);
  validateInteger(parallelism, "parameters.parallelism", 1, 16777215);
  validateInteger(tagLength, "parameters.tagLength", 4, U32);
  validateInteger(memory, "parameters.memory", 8 * parallelism, U32);
  validateInteger(passes, "parameters.passes", 1, U32);
  // the memory (KiB) and the tag are allocated before the work: over Bun's synthetic limit the allocation fails and the
  // derivation with it, a catchable error (node surfaces OpenSSL's)
  const limit = getSyntheticLimit();
  const failed = memory * 1024 > limit || tagLength > limit;
  const r: any = [type, message, nonce, secret, associatedData, parallelism, memory, passes, tagLength];
  r.failed = failed;
  return r;
}
export function argon2Sync(algorithm: any, parameters: any): Buffer {
  const a = argon2Args(algorithm, parameters);
  if ((a as any).failed) throw nodeError(Error, "ERR_CRYPTO_OPERATION_FAILED", "Argon2 derivation failed");
  return Buffer.from(ck.argon2(...a) as Uint8Array);
}
export function argon2(algorithm: any, parameters: any, cb: any): void {
  const a = argon2Args(algorithm, parameters);
  validateFunction(cb, "callback");
  later(() => {
    if ((a as any).failed) return cb(nodeError(Error, "ERR_CRYPTO_OPERATION_FAILED", "Argon2 derivation failed"));
    cb(null, Buffer.from(ck.argon2(...a) as Uint8Array));
  });
}

// ECDH (JS11.4e): createECDH over crypto/ecdh, its points in SEC 1's formats (uncompressed, compressed, hybrid).
function ecdhIn(key: any, enc: any, name = "key"): Uint8Array {
  return Uint8Array.from(bytes(key, enc, name));
}
function ecdhFormat(format: any): string {
  if (format === undefined || format === null) return "uncompressed";
  if (format !== "uncompressed" && format !== "compressed" && format !== "hybrid") {
    throw nodeError(TypeError, "ERR_CRYPTO_ECDH_INVALID_FORMAT", "Invalid ECDH format: " + format);
  }
  return format;
}
function ecdhErr(e: any): never {
  const m = String(e?.message ?? e);
  if (/Public key is not valid/.test(m)) throw nodeError(Error, "ERR_CRYPTO_ECDH_INVALID_PUBLIC_KEY", "Public key is not valid for specified curve");
  throw nodeError(Error, "ERR_CRYPTO_INVALID_KEYTYPE", m);
}
export class ECDH {
  #curve: string;
  #priv: Uint8Array | undefined;
  #pub: Uint8Array | undefined;
  constructor(curve: any) {
    if (typeof curve !== "string") throw argType("curve", "of type string", curve);
    if (ecdhCurveOf(curve) === undefined) throw nodeError(TypeError, "ERR_CRYPTO_INVALID_CURVE", "Invalid EC curve name");
    this.#curve = ecdhCurveOf(curve)!;
  }
  generateKeys(enc?: any, format?: any): any {
    const [priv, pub] = ck.ecdhKeys(this.#curve, new Uint8Array(0));
    this.#priv = priv;
    this.#pub = pub;
    return this.getPublicKey(enc, format);
  }
  computeSecret(key: any, inEnc?: any, outEnc?: any): any {
    const pub = ecdhIn(key, inEnc);
    if (this.#priv === undefined) throw nodeError(Error, "ERR_CRYPTO_INVALID_STATE", "Invalid state for operation computeSecret");
    let s: Uint8Array;
    try {
      s = ck.ecdhSecret(this.#curve, this.#priv, pub);
    } catch (e) {
      ecdhErr(e);
    }
    return out(s!, outEnc);
  }
  getPublicKey(enc?: any, format?: any): any {
    if (this.#pub === undefined) throw nodeError(Error, "ERR_CRYPTO_ECDH_INVALID_PUBLIC_KEY", "Failed to get ECDH public key");
    const f = ecdhFormat(format);
    return out(f === "uncompressed" ? this.#pub : ck.ecPoint(this.#curve, this.#pub, f), enc);
  }
  getPrivateKey(enc?: any): any {
    if (this.#priv === undefined) throw nodeError(Error, "ERR_CRYPTO_ECDH_INVALID_PUBLIC_KEY", "Failed to get ECDH private key");
    return out(this.#priv, enc);
  }
  setPrivateKey(key: any, enc?: any): this {
    let k = ecdhIn(key, enc);
    const size = ecdhSizes[this.#curve];
    if (k.length < size && k.length > 0) { const p = new Uint8Array(size); p.set(k, size - k.length); k = p; }
    try {
      const [priv, pub] = ck.ecdhKeys(this.#curve, k);
      this.#priv = priv;
      this.#pub = pub;
    } catch {
      throw nodeError(Error, "ERR_CRYPTO_INVALID_KEYTYPE", "Private key is not valid for specified curve.");
    }
    return this;
  }
  setPublicKey(key: any, enc?: any): this {
    try {
      this.#pub = ck.ecPoint(this.#curve, ecdhIn(key, enc), "uncompressed");
    } catch (e) {
      ecdhErr(e);
    }
    return this;
  }
  static convertKey(key: any, curve: any, inEnc?: any, outEnc?: any, format?: any): any {
    if (typeof curve !== "string") throw argType("curve", "of type string", curve);
    const c = ecdhCurveOf(curve);
    if (c === undefined) throw nodeError(TypeError, "ERR_CRYPTO_INVALID_CURVE", "Invalid EC curve name");
    let p: Uint8Array;
    try {
      p = ck.ecPoint(c, ecdhIn(key, inEnc), ecdhFormat(format));
    } catch (e: any) {
      if (e?.code) throw e;
      throw nodeError(Error, "ERR_CRYPTO_ECDH_INVALID_PUBLIC_KEY", "Public key is not valid for specified curve");
    }
    return out(p!, outEnc);
  }
}
const ecdhSizes: Record<string, number> = { "prime256v1": 32, "secp384r1": 48, "secp521r1": 66 };
function ecdhCurveOf(name: string): string | undefined {
  const m: Record<string, string> = { "prime256v1": "prime256v1", "secp256r1": "prime256v1", "P-256": "prime256v1", "secp384r1": "secp384r1", "P-384": "secp384r1", "secp521r1": "secp521r1", "P-521": "secp521r1" };
  return m[name];
}
export function createECDH(curve: any): ECDH {
  return new ECDH(curve);
}
export function privateEncrypt(key: any, buffer: any): Buffer {
  return rsaPadded(true, true, key, buffer, true);
}
export function publicDecrypt(key: any, buffer: any): Buffer {
  return rsaPadded(false, false, key, buffer, false);
}

// Finite-field Diffie-Hellman (JS11.4e): the natives' modular exponentiation over BigInts. The groups are RFC 2409's (modp1,
// modp2) and RFC 3526's (modp5, modp14 to modp18), each made from its formula, 2^n - 2^(n-64) - 1 + 2^64 * (floor(2^(n-130)
// pi) + k), with pi by Machin's formula; generator 2. A prime of a given length is a random probable prime (Miller-Rabin).
const bnOf = (b: Uint8Array): bigint => (b.length === 0 ? 0n : BigInt("0x" + Buffer.from(b).toString("hex")));
function bnBytes(x: bigint, len = 0): Uint8Array {
  let h = x.toString(16);
  if (h.length % 2) h = "0" + h;
  const b = Uint8Array.from(Buffer.from(x === 0n && len === 0 ? "" : h, "hex"));
  if (b.length >= len) return b;
  const out = new Uint8Array(len);
  out.set(b, len - b.length);
  return out;
}
const bnExp = (b: bigint, e: bigint, m: bigint): bigint => bnOf(ck.modExp(bnBytes(b), bnBytes(e), bnBytes(m)));
let piCache: [number, bigint] | undefined;
function piScaled(bits: number): bigint {
  if (piCache !== undefined && piCache[0] >= bits) return piCache[1] >> BigInt(piCache[0] - bits);
  const guard = 64n, s = 1n << (BigInt(bits) + guard);
  const atanInv = (x: bigint) => {
    let sum = 0n, term = s / x, k = 1n, sign = 1n;
    const x2 = x * x;
    while (term !== 0n) {
      sum += sign * (term / k);
      term /= x2;
      k += 2n;
      sign = -sign;
    }
    return sum;
  };
  const pi = (16n * atanInv(5n) - 4n * atanInv(239n)) >> guard;
  piCache = [bits, pi];
  return pi;
}
const modpGroups: Record<string, [number, number]> = {
  modp1: [768, 149686], modp2: [1024, 129093], modp5: [1536, 741804], modp14: [2048, 124476], modp15: [3072, 1690314],
  modp16: [4096, 240904], modp17: [6144, 929484], modp18: [8192, 4743158],
};
function modpPrime(name: string): bigint {
  const [n, k] = modpGroups[name];
  const N = BigInt(n);
  return (1n << N) - (1n << (N - 64n)) - 1n + (1n << 64n) * (piScaled(n - 130) + BigInt(k));
}
const smallPrimes = [3n, 5n, 7n, 11n, 13n, 17n, 19n, 23n, 29n, 31n, 37n, 41n, 43n, 47n, 53n, 59n, 61n, 67n, 71n, 73n, 79n, 83n, 89n, 97n];
function isProbablePrime(n: bigint, rounds = 20): boolean {
  if (n < 2n) return false;
  if (n === 2n) return true;
  if (n % 2n === 0n) return false;
  for (const p of smallPrimes) if (n % p === 0n) return n === p;
  let d = n - 1n, r = 0;
  while (d % 2n === 0n) { d /= 2n; r++; }
  const len = Math.ceil(n.toString(16).length / 2);
  for (let i = 0; i < rounds; i++) {
    const a = 2n + (bnOf(Uint8Array.from(randomBytes(len))) % (n - 3n));
    let x = bnExp(a, d, n);
    if (x === 1n || x === n - 1n) continue;
    let composite = true;
    for (let j = 1; j < r; j++) {
      x = (x * x) % n;
      if (x === n - 1n) { composite = false; break; }
    }
    if (composite) return false;
  }
  return true;
}
function randomPrime(bits: number, safe = false): bigint {
  const len = Math.ceil(bits / 8);
  for (;;) {
    let x = bnOf(Uint8Array.from(randomBytes(len))) & ((1n << BigInt(bits)) - 1n);
    x |= (1n << BigInt(bits - 1)) | 1n;
    if (isProbablePrime(x) && (!safe || isProbablePrime((x - 1n) / 2n))) return x;
  }
}

// verifyError is each instance's own getter (not the prototype's, as Node's), which checks its receiver (JS11.4o: ERR_INVALID_THIS, as Node's handle does)
const verifyErrorOf = new WeakMap<object, number>();
function verifyErrorGetter(this: any): number {
  if (this === null || typeof this !== "object" || !verifyErrorOf.has(this)) throw nodeError(TypeError, "ERR_INVALID_THIS", 'Value of "this" must be of type DiffieHellman');
  return verifyErrorOf.get(this)!;
}

class DiffieHellmanBase {
  #p: bigint;
  #g: bigint;
  #priv: bigint | undefined;
  #pub: bigint | undefined;
  constructor(p: bigint, g: bigint, verifyError: number) {
    this.#p = p;
    this.#g = g;
    verifyErrorOf.set(this, verifyError);
    Object.defineProperty(this, "verifyError", { enumerable: true, configurable: true, get: verifyErrorGetter });
  }
  generateKeys(enc?: any): any {
    if (this.#priv === undefined) {
      const len = Math.ceil(this.#p.toString(16).length / 2);
      this.#priv = 2n + (bnOf(Uint8Array.from(randomBytes(len))) % (this.#p - 3n));
    }
    this.#pub = bnExp(this.#g, this.#priv, this.#p);
    return out(bnBytes(this.#pub), enc);
  }
  computeSecret(key: any, inEnc?: any, outEnc?: any): any {
    const y = bnOf(Uint8Array.from(bytes(key, inEnc, "key")));
    if (this.#priv === undefined) throw nodeError(Error, "ERR_CRYPTO_INVALID_STATE", "Invalid state for operation computeSecret");
    if (y <= 1n || y >= this.#p - 1n) throw nodeError(Error, "ERR_CRYPTO_INVALID_KEYTYPE", "Supplied key is too small");
    const len = Math.ceil(this.#p.toString(16).length / 2);
    return out(bnBytes(bnExp(y, this.#priv, this.#p), len), outEnc);
  }
  getPrime(enc?: any): any {
    return out(bnBytes(this.#p), enc);
  }
  getGenerator(enc?: any): any {
    return out(bnBytes(this.#g), enc);
  }
  getPublicKey(enc?: any): any {
    if (this.#pub === undefined) throw nodeError(Error, "ERR_CRYPTO_INVALID_STATE", "No public key - did you forget to generate one?");
    return out(bnBytes(this.#pub), enc);
  }
  getPrivateKey(enc?: any): any {
    if (this.#priv === undefined) throw nodeError(Error, "ERR_CRYPTO_INVALID_STATE", "No private key - did you forget to generate one?");
    return out(bnBytes(this.#priv), enc);
  }
  protected setKey(which: string, key: any, enc: any): void {
    const v = bnOf(Uint8Array.from(bytes(key, enc, "key")));
    if (which === "priv") this.#priv = v;
    else this.#pub = v;
  }
}
export class DiffieHellman extends DiffieHellmanBase {
  constructor(sizeOrKey: any, keyEncoding?: any, generator?: any, genEncoding?: any) {
    let p: bigint, g = 2n, ve = 0;
    if (typeof sizeOrKey === "number") {
      if (generator === undefined && keyEncoding !== undefined) { generator = keyEncoding; keyEncoding = undefined; }
      if (generator !== undefined && (typeof generator !== "number" || !Number.isInteger(generator) || generator !== (generator | 0))) {
        throw nodeError(TypeError, "ERR_INVALID_ARG_TYPE", "Second argument must be an int32");
      }
      if (!Number.isInteger(sizeOrKey) || sizeOrKey < 16 || sizeOrKey > 10000) throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "Invalid DH parameters");
      p = randomPrime(sizeOrKey);
      g = BigInt(generator ?? 2);
    } else {
      if (keyEncoding !== undefined && typeof keyEncoding !== "string" || ArrayBuffer.isView(keyEncoding) || typeof keyEncoding === "number") {
        genEncoding = generator;
        generator = keyEncoding;
        keyEncoding = undefined;
      }
      p = bnOf(Uint8Array.from(bytes(sizeOrKey, keyEncoding, "sizeOrKey")));
      if (generator !== undefined) {
        g = typeof generator === "number" ? BigInt(Math.trunc(generator)) : bnOf(Uint8Array.from(bytes(generator, genEncoding, "generator")));
      }
      if (g < 2n) throw nodeError(Error, "ERR_OSSL_DH_BAD_GENERATOR", "error:05000066:Diffie-Hellman routines::bad generator");
      ve = g === 2n || g === 5n ? 8 : 0;
    }
    super(p, g, ve);
  }
  setPublicKey(key: any, enc?: any): this {
    this.setKey("pub", key, enc);
    return this;
  }
  setPrivateKey(key: any, enc?: any): this {
    this.setKey("priv", key, enc);
    return this;
  }
}
export class DiffieHellmanGroup extends DiffieHellmanBase {
  constructor(name: any) {
    if (typeof name !== "string") throw argType("name", "of type string", name);
    if (modpGroups[name] === undefined) throw nodeError(Error, "ERR_CRYPTO_UNKNOWN_DH_GROUP", "Unknown DH group");
    super(modpPrime(name), 2n, 8);
  }
}
export function createDiffieHellman(sizeOrKey: any, keyEncoding?: any, generator?: any, genEncoding?: any): DiffieHellman {
  return new DiffieHellman(sizeOrKey, keyEncoding, generator, genEncoding);
}
export function getDiffieHellman(name: any): DiffieHellmanGroup {
  return new DiffieHellmanGroup(name);
}
export const createDiffieHellmanGroup = getDiffieHellman;

// crypto.diffieHellman({privateKey, publicKey}): ECDH and X25519 over the keys' natives.
function dhSecret(options: any): Buffer {
  if (options === null || typeof options !== "object") throw argType("options", "of type object", options);
  const { privateKey, publicKey } = options;
  if (!(privateKey instanceof KeyObject)) throw argType("options.privateKey", "an instance of KeyObject", privateKey);
  if (!(publicKey instanceof KeyObject)) throw argType("options.publicKey", "an instance of KeyObject", publicKey);
  if (privateKey.type !== "private") throw nodeError(TypeError, "ERR_CRYPTO_INVALID_KEY_OBJECT_TYPE", "Invalid key object type " + privateKey.type + ", expected private.");
  const a = handleOf.get(privateKey), b = handleOf.get(publicKey.type === "private" ? toPublic(publicKey as any) : publicKey);
  if (!a || !b || a.kind !== b.kind || a.curve !== b.curve || (a.kind !== "ECDSA" && a.kind !== "X25519" && a.kind !== "ECDH")) {
    throw nodeError(Error, "ERR_CRYPTO_INCOMPATIBLE_KEY", "Incompatible key types for Diffie-Hellman: " + privateKey.asymmetricKeyType + " and " + publicKey.asymmetricKeyType);
  }
  return Buffer.from(native(() => ck.derive(a.h, b.h)) as Uint8Array);
}
export function diffieHellman(options: any, cb?: any): any {
  if (cb === undefined) return dhSecret(options);
  validateFunction(cb, "callback");
  let r: any, err: any = null;
  try {
    r = dhSecret(options);
  } catch (e) {
    err = e;
  }
  later(() => (err ? cb(err) : cb(null, r)));
}

// generatePrime and checkPrime (Miller-Rabin over the natives' modular exponentiation).
export function generatePrimeSync(size: any, options?: any): any {
  validateInteger(size, "size", 1, 2147483647);
  const o = options ?? {};
  const p = randomPrime(size, !!o.safe);
  if (o.bigint) return p;
  const b = bnBytes(p);
  return b.buffer.slice(b.byteOffset, b.byteOffset + b.byteLength);
}
export function generatePrime(size: any, options: any, cb?: any): void {
  if (typeof options === "function") { cb = options; options = undefined; }
  validateFunction(cb, "callback");
  const p = generatePrimeSync(size, options);
  later(() => cb(undefined, p));
}
export function checkPrimeSync(candidate: any, options?: any): boolean {
  let n: bigint;
  if (typeof candidate === "bigint") n = candidate;
  else if (ArrayBuffer.isView(candidate) || candidate instanceof ArrayBuffer) n = bnOf(Uint8Array.from(bytes(candidate, undefined, "candidate")));
  else throw argType("candidate", "of type bigint or an instance of ArrayBuffer, Buffer, TypedArray, or DataView", candidate);
  const checks = options?.checks ?? 0;
  return isProbablePrime(n, checks > 0 ? checks : 20);
}
export function checkPrime(candidate: any, options: any, cb?: any): void {
  if (typeof options === "function") { cb = options; options = undefined; }
  const r = checkPrimeSync(candidate, options);
  validateFunction(cb, "callback");
  later(() => cb(null, r));
}

// crypto.encapsulate and decapsulate (ML-KEM's, JS11.4e).
function kemKey(key: any, wantPrivate: boolean): { h: any; kind: string } {
  let k = prepareKey(key, wantPrivate);
  if (!wantPrivate && k.type === "private") k = toPublic(k);
  const s = handleOf.get(k)!;
  if (!s.kind.startsWith("ML-KEM")) throw nodeError(Error, "ERR_CRYPTO_OPERATION_FAILED", "Operation not supported for this key type");
  return s;
}
export function encapsulate(key: any, cb?: any): any {
  const s = kemKey(key, false);
  const [sharedKey, ciphertext] = native(() => ck.mlkemEncapsulate(mlkemBits(s.kind), s.h.pub));
  const r = { sharedKey: Buffer.from(sharedKey), ciphertext: Buffer.from(ciphertext) };
  if (cb === undefined) return r;
  validateFunction(cb, "callback");
  later(() => cb(null, r));
}
export function decapsulate(key: any, ciphertext: any, cb?: any): any {
  const s = kemKey(key, true);
  const ct = Uint8Array.from(bytes(ciphertext, undefined, "ciphertext"));
  const r = Buffer.from(native(() => ck.mlkemDecapsulate(mlkemBits(s.kind), s.h.seed, ct)) as Uint8Array);
  if (cb === undefined) return r;
  validateFunction(cb, "callback");
  later(() => cb(null, r));
}

// Certificate (JS11.4o; crypto.md's "Class: Certificate"): SPKAC, Netscape's SignedPublicKeyAndChallenge (a DER
// SEQUENCE of the PublicKeyAndChallenge, the signature's AlgorithmIdentifier and the signature) in base64, as HTML's keygen
// sent it. exportPublicKey gives the SPKI as PEM, exportChallenge the challenge, verifySpkac checks the signature with
// the key it carries; an input that is not an SPKAC gives "" (false for verifySpkac). Callable without new, and static too.
const spkacSigHash: Record<string, string> = {
  "2a864886f70d010104": "md5", "2a864886f70d010105": "sha1", "2a864886f70d01010b": "sha256", "2a864886f70d01010c": "sha384",
  "2a864886f70d01010d": "sha512", "2a864886f70d01010e": "sha224",
};
function spkacBytes(spkac: any, encoding: any): Uint8Array {
  if (typeof spkac !== "string" && !ArrayBuffer.isView(spkac) && !(spkac instanceof ArrayBuffer)) {
    throw argType("spkac", "of type string or an instance of ArrayBuffer, Buffer, TypedArray, or DataView", spkac);
  }
  const b = bytes(spkac, encoding, "spkac");
  if (b.length > 2 ** 31 - 1) throw outOfRange("spkac.byteLength", "<= 2147483647", b.length);
  return b;
}
function spkacParse(b: Uint8Array): { pkac: Uint8Array; spki: Uint8Array; challenge: Uint8Array; hash?: string; sig: Uint8Array } | undefined {
  const text = Buffer.from(b).toString("latin1").replace(/[\s\0]/g, "");
  if (text === "" || !/^[A-Za-z0-9+/]+={0,2}$/.test(text)) return undefined;
  const der = Uint8Array.from(Buffer.from(text, "base64"));
  try {
    const top = derAt(der, 0), pkac = derAt(der, top.start);
    const spki = derAt(der, pkac.start), challenge = derAt(der, spki.end);
    if (top.tag !== 0x30 || pkac.tag !== 0x30 || spki.tag !== 0x30 || challenge.tag !== 0x16) return undefined;
    const alg = derAt(der, pkac.end), oid = derAt(der, alg.start), sig = derAt(der, alg.end);
    if (alg.tag !== 0x30 || oid.tag !== 0x06 || sig.tag !== 0x03) return undefined;
    return {
      pkac: der.slice(top.start, pkac.end),
      spki: der.slice(pkac.start, spki.end),
      challenge: der.slice(challenge.start, challenge.end),
      hash: spkacSigHash[Buffer.from(der.subarray(oid.start, oid.end)).toString("hex")],
      sig: der.slice(sig.start + 1, sig.end),
    };
  } catch {
    return undefined;
  }
}
function verifySpkac(spkac: any, encoding?: any): boolean {
  const s = spkacParse(spkacBytes(spkac, encoding));
  if (s === undefined || s.hash === undefined) return false;
  try {
    return verify(s.hash, s.pkac, { key: Buffer.from(s.spki), format: "der", type: "spki" }, s.sig);
  } catch {
    return false;
  }
}
function exportPublicKey(spkac: any, encoding?: any): any {
  const s = spkacParse(spkacBytes(spkac, encoding));
  if (s === undefined) return "";
  const b64 = Buffer.from(s.spki).toString("base64").replace(/.{64}/g, "$&\n").replace(/\n$/, "");
  return Buffer.from("-----BEGIN PUBLIC KEY-----\n" + b64 + "\n-----END PUBLIC KEY-----\n");
}
function exportChallenge(spkac: any, encoding?: any): any {
  const s = spkacParse(spkacBytes(spkac, encoding));
  return s === undefined ? "" : Buffer.from(s.challenge);
}
export const Certificate: any = function Certificate(this: any) {
  if (!new.target) return new (Certificate as any)();
};
Object.assign(Certificate, { verifySpkac, exportPublicKey, exportChallenge });
Object.assign(Certificate.prototype, { verifySpkac, exportPublicKey, exportChallenge });

// getCipherInfo (JS11.4o; crypto.md): the ciphers createCipheriv takes, each with OpenSSL's NID (obj_mac.h's numbers, which
// Node reports), its block size (1 for the stream modes), IV length (none for ECB) and key length in bytes; keyLength and
// ivLength options name a variant, which these ciphers have only at their own lengths (GCM's IV any length from 1).
const cipherNids: Record<string, number> = {
  "aes-128-ecb": 418, "aes-128-cbc": 419, "aes-128-ofb": 420, "aes-128-cfb": 421,
  "aes-192-ecb": 422, "aes-192-cbc": 423, "aes-192-ofb": 424, "aes-192-cfb": 425,
  "aes-256-ecb": 426, "aes-256-cbc": 427, "aes-256-ofb": 428, "aes-256-cfb": 429,
  "aes-128-gcm": 895, "aes-192-gcm": 898, "aes-256-gcm": 901, "aes-128-ctr": 904, "aes-192-ctr": 905, "aes-256-ctr": 906,
};
export function getCipherInfo(nameOrNid: any, options?: any): any {
  if (typeof nameOrNid !== "string" && typeof nameOrNid !== "number") throw argType("nameOrNid", "of type string or number", nameOrNid);
  if (options !== undefined && (options === null || typeof options !== "object")) throw argType("options", "of type object", options);
  const keyLength = options?.keyLength, ivLength = options?.ivLength;
  if (keyLength !== undefined && typeof keyLength !== "number") throw argType("options.keyLength", "of type number", keyLength);
  if (ivLength !== undefined && typeof ivLength !== "number") throw argType("options.ivLength", "of type number", ivLength);
  let name: string | undefined;
  if (typeof nameOrNid === "number") name = Object.keys(cipherNids).find(n => cipherNids[n] === nameOrNid);
  else {
    try {
      const { bits, mode } = parseCipher(nameOrNid);
      name = "aes-" + bits + "-" + mode;
    } catch {
      return undefined;
    }
  }
  if (name === undefined) return undefined;
  const [, bits, mode] = /^aes-(\d+)-(\w+)$/.exec(name)!;
  const info: any = { name, nid: cipherNids[name], blockSize: mode === "cbc" || mode === "ecb" ? 16 : 1 };
  const iv = mode === "ecb" ? 0 : mode === "gcm" ? 12 : 16;
  if (iv !== 0) info.ivLength = iv;
  info.keyLength = +bits / 8;
  info.mode = mode;
  if (keyLength !== undefined && keyLength !== info.keyLength) return undefined;
  if (ivLength !== undefined && (mode === "gcm" ? ivLength < 1 : ivLength !== iv)) return undefined;
  if (mode === "gcm" && ivLength !== undefined) info.ivLength = ivLength;
  return info;
}

function refused(
name: string, why = "not provided"): () => never {
  return () => {
    throw nodeError(Error, "ERR_METHOD_NOT_IMPLEMENTED", "The crypto." + name + " method is not implemented (Arbace's Bun layer: " + why + ")");
  };
}

const notProvided = [
  "createCipher", "createDecipher", "secureHeapUsed", "certificate",
];

// JS11.4o: the Hash and Hmac constructors and ECDH's setPublicKey are deprecated as Node's are (DEP0179, DEP0181, DEP0031):
// util.deprecate's wrappers, named "deprecated"
const HashExport: any = deprecate(new Proxy(Hash, { apply: (C: any, _this: any, args: any[]) => new C(...args) }), "crypto.Hash constructor is deprecated.", "DEP0179");
const HmacExport: any = deprecate(HmacCtor, "crypto.Hmac constructor is deprecated.", "DEP0181");
export { HashExport as Hash, HmacExport as Hmac };
ECDH.prototype.setPublicKey = deprecate(ECDH.prototype.setPublicKey, "ecdh.setPublicKey() is deprecated.", "DEP0031");

const crypto: any = {
  Hash: HashExport, Hmac: HmacExport, Cipheriv, Decipheriv, createHash, hash, createHmac, randomBytes, pseudoRandomBytes, prng, rng,
  randomFillSync, randomFill, randomInt, randomUUID, getRandomValues, pbkdf2, pbkdf2Sync, hkdf, hkdfSync,
  timingSafeEqual, createCipheriv, createDecipheriv, getHashes, getCiphers, getCurves, getFips, setFips, constants,
  KeyObject, createSecretKey, createPublicKey, createPrivateKey, generateKeyPair, generateKeyPairSync, generateKey,
  generateKeySync, createSign, createVerify, Sign, Verify, sign, verify, publicEncrypt, privateDecrypt,
  privateEncrypt, publicDecrypt, scrypt, scryptSync, argon2, argon2Sync, ECDH, createECDH,
  DiffieHellman, DiffieHellmanGroup, createDiffieHellman, createDiffieHellmanGroup, getDiffieHellman, diffieHellman,
  generatePrime, generatePrimeSync, checkPrime, checkPrimeSync, encapsulate, decapsulate,
  getCipherInfo, Certificate,
};
for (const n of notProvided) crypto[n] = refused(n);
// X509Certificate (JS10.15): js/bun/internal/x509.ts over Go's crypto/x509
crypto.X509Certificate = X509;
// webcrypto and subtle are the WHATWG classes' Crypto and SubtleCrypto as the host installed them (JS10.6's Host.Web: the
// objects of the globals crypto and crypto.subtle), refused only on a host without them.
for (const [n, key] of [["subtle", "$subtle"], ["webcrypto", "crypto"]]) {
  const v = web.get(key);
  Object.defineProperty(crypto, n, {
    enumerable: true,
    get: v === undefined ? refused(n, "the Web Crypto API is JS10.6's") : () => v,
  });
}
Object.defineProperty(crypto, "fips", { enumerable: true, get: getFips, set: setFips });

export const {
  createCipher, createDecipher, secureHeapUsed,
  X509Certificate,
} = crypto;
export default crypto;
