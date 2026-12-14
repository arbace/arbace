// Bun.hash, Bun.CryptoHasher, Bun's named hashers (Bun.MD4, MD5, SHA1, SHA224, SHA256, SHA384, SHA512, SHA512_256) and Bun.sha
// (doc/js/SPEC.md §17.2's JS10.5), as Bun's documentation states them (docs/runtime/hashing.mdx): Bun.hash is wyhash with its
// twelve algorithms as properties (32-bit ones a number, 64-bit ones a BigInt; adler32 and cityHash32 take no seed), the
// hashers incremental with HMAC by a key, digests as bytes or in an encoding. The algorithms are the natives' (bunhash.go,
// written from their published definitions; Go's crypto for the SHA families and MD5). Arbace's own, from the documentation.
import { Buffer } from "node:buffer";
import web from "arbace:native/web";
import hn from "arbace:native/bunhash";
import { isBunFile } from "arbace:layer/bun/io";

const $blob = web.get("$blob");

function stateError(message: string): any {
  const e: any = new Error(message);
  e.code = "ERR_INVALID_STATE";
  return e;
}

function typeError(code: string, message: string): any {
  const e: any = new TypeError(message);
  e.code = code;
  return e;
}

function copyView(buf: any, off: number, len: number): Uint8Array {
  // a detached buffer (its byteLength 0) holds no bytes: the input is read as nothing
  if (len === 0) return new Uint8Array(0);
  const out = new Uint8Array(len);
  out.set(new Uint8Array(buf, off, len));
  return out;
}

// dataBytes: what a hash takes: a string's UTF-8, a buffer's or a view's bytes, a Blob's bytes (a file's refused), anything
// else but undefined and null as a string
function dataBytes(v: any, what: string): Uint8Array {
  if (typeof v === "string") return Buffer.from(v);
  if (v instanceof ArrayBuffer || (typeof SharedArrayBuffer !== "undefined" && v instanceof SharedArrayBuffer)) return copyView(v, 0, v.byteLength);
  if (ArrayBuffer.isView(v)) return copyView(v.buffer, v.byteOffset, v.byteLength);
  if (v === undefined || v === null) throw typeError("ERR_INVALID_ARG_TYPE", what + " must be a string, ArrayBuffer, ArrayBufferView or Blob");
  if (typeof v === "object") {
    if (isBunFile(v)) throw typeError("ERR_INVALID_ARG_TYPE", "File blob cannot be used here");
    const r = $blob.record(v);
    if (r) {
      if (r.file) throw typeError("ERR_INVALID_ARG_TYPE", "File blob cannot be used here");
      return $blob.bytes(v);
    }
  }
  return Buffer.from(String(v));
}

const two64 = 2n ** 64n;

// seedOf: a seed of 0 to 2^64-1 as its decimal digits: a BigInt modulo 2^64, a number truncated (negatives wrapping, 2^64 and
// beyond and +Infinity saturating, NaN and -Infinity 0); anything else 0
function seedOf(s: any): string {
  if (typeof s === "bigint") return BigInt.asUintN(64, s).toString();
  if (typeof s !== "number" || Number.isNaN(s) || s === -Infinity) return "0";
  if (s >= 18446744073709551616) return (two64 - 1n).toString();
  return BigInt.asUintN(64, BigInt(Math.trunc(s))).toString();
}

const wide = new Set(["wyhash", "cityHash64", "xxHash64", "xxHash3", "murmur64v2", "rapidhash"]);

function hasher(alg: string, name: string): Function {
  const f = {
    [name](data: any, seed: any = undefined) { // length 1: the seed is optional
      const r = hn.hash(alg, dataBytes(data, "data"), seedOf(seed));
      return wide.has(alg) ? BigInt(r) : r;
    },
  }[name];
  return f;
}

export const hash: any = hasher("wyhash", "hash");
for (const alg of ["wyhash", "adler32", "crc32", "cityHash32", "cityHash64", "xxHash32", "xxHash64", "xxHash3", "murmur32v3", "murmur32v2", "murmur64v2", "rapidhash"]) {
  Object.defineProperty(hash, alg, { value: hasher(alg, alg), writable: true, enumerable: true, configurable: true });
}

// Bun.CryptoHasher's algorithms, and its HMAC's (not BLAKE2s nor SHAKE)
const algorithms = ["blake2b256", "blake2b512", "blake2s256", "md4", "md5", "ripemd160", "sha1", "sha224", "sha256", "sha384", "sha512", "sha512-224", "sha512-256", "sha3-224", "sha3-256", "sha3-384", "sha3-512", "shake128", "shake256"];
const algorithmSet = new Set(algorithms);
const hmacAlgorithms = new Set(algorithms.filter(a => a !== "blake2s256" && a !== "shake128" && a !== "shake256"));

function algName(a: string): string {
  const n = a.toLowerCase();
  const alias: Record<string, string> = { "sha-1": "sha1", "sha-224": "sha224", "sha-256": "sha256", "sha-384": "sha384", "sha-512": "sha512", "sha-512/224": "sha512-224", "sha-512/256": "sha512-256", "sha512/224": "sha512-224", "sha512/256": "sha512-256", "sha-512_224": "sha512-224", "sha-512224": "sha512-224", "sha-512_256": "sha512-256", "sha-512256": "sha512-256", "sha128": "sha1", "rmd160": "ripemd160", "ripemd-160": "ripemd160",
    // JS11.4o: SHAKE's hyphenated names, as createHash takes them
    "shake-128": "shake128", "shake-256": "shake256" };
  return alias[n] ?? n;
}

const encodings = new Set(["hex", "base64", "base64url", "utf8", "utf-8", "utf16le", "ucs2", "ucs-2", "latin1", "binary", "ascii"]);

// updateBytes: a hasher's update input: a string (a String object too) in its encoding (odd hex refused as Node does), else
// dataBytes's
function updateBytes(v: any, enc: any): Uint8Array {
  if (v instanceof String) v = String(v);
  if (typeof v === "string") {
    const e = enc === undefined || enc === null ? "utf8" : String(enc);
    const le = e.toLowerCase();
    if (le === "hex" && v.length % 2 !== 0) {
      throw typeError("ERR_INVALID_ARG_VALUE", "The argument 'encoding' is invalid for data of length " + v.length + ". Received '" + e + "'");
    }
    return Buffer.from(v, encodings.has(le) ? (le as any) : "utf8");
  }
  if (v === undefined || v === null || (typeof v !== "object" && typeof v !== "string")) throw typeError("ERR_INVALID_ARG_TYPE", "input must be a string, ArrayBuffer, ArrayBufferView or Blob");
  if (!(v instanceof ArrayBuffer || (typeof SharedArrayBuffer !== "undefined" && v instanceof SharedArrayBuffer) || ArrayBuffer.isView(v) || $blob.record(v))) throw typeError("ERR_INVALID_ARG_TYPE", "input must be a string, ArrayBuffer, ArrayBufferView or Blob");
  return dataBytes(v, "input");
}

// encodingOf: an encoding given as a String object is converted (its toString runs) before any input is read
function encodingOf(enc: any): any {
  return enc instanceof String ? String(enc) : enc;
}

// output: a digest as bytes (a Buffer), in an encoding, or written into the TypedArray given (returned)
function output(d: Uint8Array, enc: any): any {
  enc = encodingOf(enc);
  if (enc === undefined) return Buffer.from(d.buffer, d.byteOffset, d.byteLength);
  const given = enc;
  if (enc instanceof ArrayBuffer) enc = new Uint8Array(enc);
  if (ArrayBuffer.isView(enc)) {
    // a view whose buffer was detached meanwhile has no bytes: too small
    if (enc.byteLength < d.length) throw typeError("ERR_INVALID_ARG_TYPE", "TypedArray must be at least " + d.length + " bytes");
    new Uint8Array(enc.buffer, enc.byteOffset, enc.byteLength).set(d);
    return given;
  }
  if (typeof enc === "string") {
    const e = enc.toLowerCase();
    // "buffer": the raw bytes, as no encoding gives them (Bun's digest encodings: hex, base64, base64url, latin1 and buffer)
    if (e === "buffer") return Buffer.from(d.buffer, d.byteOffset, d.byteLength);
    if (!encodings.has(e)) throw typeError("ERR_INVALID_ARG_TYPE", "Unknown encoding: " + enc);
    return Buffer.from(d.buffer, d.byteOffset, d.byteLength).toString(e as any);
  }
  throw typeError("ERR_INVALID_ARG_TYPE", "output must be of type string or ArrayBuffer or ArrayBufferView");
}

function concat(parts: Uint8Array[]): Uint8Array {
  if (parts.length === 1) return parts[0];
  let n = 0;
  for (const p of parts) n += p.length;
  const out = new Uint8Array(n);
  let o = 0;
  for (const p of parts) {
    out.set(p, o);
    o += p.length;
  }
  return out;
}

function compute(alg: string, key: Uint8Array | null, data: Uint8Array): Uint8Array {
  return new Uint8Array(key === null ? hn.digest(alg, data) : hn.hmac(alg, key, data));
}

const unsupported = (a: string) => typeError("ERR_INVALID_ARG_TYPE", "Unsupported algorithm " + a);
const consumedMessage = "HMAC has been consumed and is no longer usable";

export class CryptoHasher {
  #alg: string;
  #key: Uint8Array | null;
  #parts: Uint8Array[] = [];
  #done = false;
  constructor(algorithm: any, hmacKey?: any) {
    if (typeof algorithm !== "string") throw typeError("ERR_INVALID_ARG_TYPE", "algorithm must be a string");
    const a = algName(algorithm);
    if (!algorithmSet.has(a)) throw unsupported(algorithm);
    this.#alg = a;
    this.#key = null;
    if (hmacKey !== undefined && hmacKey !== null) {
      if (!hmacAlgorithms.has(a)) throw new TypeError("HMAC is not supported for this algorithm yet");
      this.#key = updateBytes(hmacKey, undefined);
    }
  }
  #live(): void {
    if (this.#done) throw new Error(consumedMessage);
  }
  get algorithm(): string {
    return this.#alg;
  }
  get byteLength(): number {
    this.#live();
    return hn.size(this.#alg);
  }
  update(data: any, encoding?: any): this {
    this.#live();
    const b = updateBytes(data, encoding);
    this.#live();
    this.#parts.push(b);
    return this;
  }
  digest(encoding?: any): any {
    this.#live();
    const d = compute(this.#alg, this.#key, concat(this.#parts));
    if (this.#key !== null) this.#done = true;
    else this.#parts = [];
    return output(d, encoding);
  }
  copy(): CryptoHasher {
    this.#live();
    const c = new CryptoHasher(this.#alg);
    c.#key = this.#key;
    c.#parts = this.#parts.slice();
    return c;
  }
  static get algorithms(): string[] {
    return algorithms.slice();
  }
  static hash(algorithm: any, input: any, encoding?: any): any {
    if (typeof algorithm !== "string") throw typeError("ERR_INVALID_ARG_TYPE", "algorithm must be a string");
    const a = algName(algorithm);
    if (!algorithmSet.has(a)) throw typeError("ERR_INVALID_ARG_TYPE", 'Unsupported algorithm "' + algorithm + '"');
    encoding = encodingOf(encoding);
    return output(compute(a, null, updateBytes(input, undefined)), encoding);
  }
  get [Symbol.toStringTag]() {
    return "CryptoHasher";
  }
}

// named: Bun's class of one algorithm (new X().update(...).digest(...), X.hash(input, encodingOrTypedArray), X.byteLength)
function named(cls: string, alg: string): any {
  const C = {
    [cls]: class {
      #parts: Uint8Array[] = [];
      #done = false;
      update(data: any, encoding?: any): any {
        if (this.#done) throw stateError(cls + " hasher already digested, create a new instance to update");
        const b = updateBytes(data, encoding);
        // the input's conversion may have run user code that digested this hasher
        if (this.#done) throw stateError(cls + " hasher already digested, create a new instance to update");
        this.#parts.push(b);
        return this;
      }
      digest(encoding?: any): any {
        if (this.#done) throw stateError(cls + " hasher already digested, create a new instance to digest again");
        const d = compute(alg, null, concat(this.#parts));
        this.#done = true;
        return output(d, encoding);
      }
      get byteLength(): number {
        return hn.size(alg);
      }
      static get byteLength(): number {
        return hn.size(alg);
      }
      static hash(input: any, encoding?: any): any {
        encoding = encodingOf(encoding);
        return output(compute(alg, null, updateBytes(input, undefined)), encoding);
      }
    },
  }[cls];
  Object.defineProperty(C.prototype, Symbol.toStringTag, { value: cls, configurable: true });
  return C;
}

export const MD4 = named("MD4", "md4");
export const MD5 = named("MD5", "md5");
export const SHA1 = named("SHA1", "sha1");
export const SHA224 = named("SHA224", "sha224");
export const SHA256 = named("SHA256", "sha256");
export const SHA384 = named("SHA384", "sha384");
export const SHA512 = named("SHA512", "sha512");
export const SHA512_256 = named("SHA512_256", "sha512-256");

// Bun.sha: SHA-512/256 of the input, as bytes, in an encoding or into a TypedArray
export function sha(input: any, encoding?: any): any {
  encoding = encodingOf(encoding);
  return output(compute("sha512-256", null, updateBytes(input, undefined)), encoding);
}

export default { hash, CryptoHasher, MD4, MD5, SHA1, SHA224, SHA256, SHA384, SHA512, SHA512_256, sha };
