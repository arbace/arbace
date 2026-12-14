// Bun.CSRF (doc/js/SPEC.md §17.2, JS11.4; Bun's documentation, docs/runtime/csrf.mdx): generate(secret?, options?) makes a
// token, verify(token, options?) says whether a token is one a secret made and not expired. A token is the creation time (a
// big-endian u64 of milliseconds), a nonce of 16 random bytes, the life it was given (u64, 0 for none) and the HMAC of those
// 32 bytes (and of the session id, when it is bound to one) by the algorithm, in the format asked (base64url, base64, hex).
// The HMAC is RFC 2104's over the hashers of Bun.CryptoHasher. Arbace's own, from the documentation and the tests' statements.
import * as errors from "arbace:layer/internal/errors";
import { CryptoHasher } from "arbace:layer/bun/hash";

const objectProto = Object.prototype;

// option(o, name): o's property by that name, its own or an inherited one but not Object.prototype's, its getter run with o
function option(o: any, name: string): any {
  for (let p = o; p !== null && p !== objectProto; p = Object.getPrototypeOf(p)) {
    if (Object.prototype.hasOwnProperty.call(p, name)) return Reflect.get(p, name, o);
  }
  return undefined;
}

const isObject = (v: any) => (typeof v === "object" && v !== null) || typeof v === "function";

function invalid(message: string): any {
  return errors.nodeError(TypeError, "ERR_INVALID_ARG_TYPE", message);
}

// the hash of each algorithm and its block size
const algorithms: Record<string, number> = {
  blake2b256: 128,
  blake2b512: 128,
  sha256: 64,
  sha384: 128,
  sha512: 128,
  "sha512-256": 128,
};

function hash(alg: string, ...parts: Uint8Array[]): Uint8Array {
  const h: any = new (CryptoHasher as any)(alg);
  for (const p of parts) h.update(p);
  return new Uint8Array(h.digest());
}

function hmac(alg: string, key: Uint8Array, msg: Uint8Array): Uint8Array {
  const block = algorithms[alg];
  if (key.length > block) key = hash(alg, key);
  const ipad = new Uint8Array(block).fill(0x36);
  const opad = new Uint8Array(block).fill(0x5c);
  for (let i = 0; i < key.length; i++) {
    ipad[i] ^= key[i];
    opad[i] ^= key[i];
  }
  return hash(alg, opad, hash(alg, ipad, msg));
}

// the default secret: 32 random bytes, one for the process
let defaultSecret: Uint8Array | undefined;
function theDefaultSecret(): Uint8Array {
  if (!defaultSecret) defaultSecret = crypto.getRandomValues(new Uint8Array(32));
  return defaultSecret;
}

const day = 24 * 60 * 60 * 1000;

// text(v, what): a string or a String object as its string (a String's toString, as a JS user sees it); anything else is
// the TypeError "WHAT must be a string"
function text(v: any, what: string): string {
  if (typeof v === "string") return v;
  if (v instanceof String) return String(v);
  throw invalid(what + " must be a string");
}

function format(v: any, what: string): string {
  if (v === undefined) return "base64url";
  const s = text(v, what).toLowerCase();
  return s;
}

function checkFormat(f: string): string {
  if (f === "") return "base64url";
  if (f !== "base64" && f !== "base64url" && f !== "hex") {
    throw new TypeError("Invalid format: must be 'base64', 'base64url', or 'hex'");
  }
  return f;
}

function algorithmOf(v: any, what: string): string {
  if (v === undefined) return "blake2b256";
  const a = text(v, what).toLowerCase();
  if (!(a in algorithms)) throw invalid("Algorithm not supported");
  return a;
}

function sessionBytes(s: string | undefined): Uint8Array {
  return s === undefined ? new Uint8Array(0) : new TextEncoder().encode(s);
}

function u64(n: number): Uint8Array {
  const b = new Uint8Array(8);
  new DataView(b.buffer).setBigUint64(0, BigInt(n));
  return b;
}

function encode(bytes: Uint8Array, f: string): string {
  return Buffer.from(bytes).toString(f as any);
}

function decode(s: string, f: string): Uint8Array | null {
  if (f === "hex" && (s.length % 2 !== 0 || !/^[0-9a-fA-F]*$/.test(s))) return null;
  if (f === "base64url" && !/^[A-Za-z0-9_-]*$/.test(s)) return null;
  if (f === "base64" && !/^[A-Za-z0-9+/]*={0,2}$/.test(s)) return null;
  return new Uint8Array(Buffer.from(s, f as any));
}

function generate(secret?: any, options?: any): string {
  let sec: string | undefined;
  if (secret !== undefined) sec = text(secret, "secret");
  let expiresIn = day;
  let sessionId: string | undefined;
  let encoding = "base64url";
  let algorithm = "blake2b256";
  if (isObject(options)) {
    // the options are read in this order, each once, and converted before any value is looked at
    const e = option(options, "expiresIn");
    if (e !== undefined) {
      errors.validateInteger(e, "CSRFGenerateOptions.expiresIn", 0, Number.MAX_SAFE_INTEGER);
      expiresIn = e;
    }
    const s = option(options, "sessionId");
    let sidText: string | undefined;
    if (s !== undefined) sidText = text(s, "CSRFGenerateOptions.sessionId");
    const enc = option(options, "encoding");
    const encText = format(enc, "CSRFGenerateOptions.encoding");
    const alg = option(options, "algorithm");
    const algText = alg === undefined ? undefined : text(alg, "CSRFGenerateOptions.algorithm");
    if (sec !== undefined && sec === "") throw invalid("Secret must be a non-empty string");
    if (sidText !== undefined) {
      if (sidText === "") throw invalid("sessionId must be a non-empty string");
      sessionId = sidText;
    }
    encoding = checkFormat(encText);
    algorithm = algText === undefined ? "blake2b256" : algorithmOf(algText, "");
  } else if (sec !== undefined && sec === "") throw invalid("Secret must be a non-empty string");
  const key = sec === undefined ? theDefaultSecret() : new TextEncoder().encode(sec);
  const nonce = crypto.getRandomValues(new Uint8Array(16));
  const head = new Uint8Array(32);
  head.set(u64(Date.now()), 0);
  head.set(nonce, 8);
  head.set(u64(expiresIn), 24);
  const msg = new Uint8Array(32 + sessionBytes(sessionId).length);
  msg.set(head, 0);
  msg.set(sessionBytes(sessionId), 32);
  const mac = hmac(algorithm, key, msg);
  const token = new Uint8Array(32 + mac.length);
  token.set(head, 0);
  token.set(mac, 32);
  return encode(token, encoding);
}

function verify(token?: any, options?: any): boolean {
  const tok = text(token, "token");
  let sec: string | undefined;
  let sessionId: string | undefined;
  let maxAge = day;
  let encoding = "base64url";
  let algorithm = "blake2b256";
  if (isObject(options)) {
    const s = option(options, "secret");
    if (s !== undefined) sec = text(s, "CSRFVerifyOptions.secret");
    const sid = option(options, "sessionId");
    let sidText: string | undefined;
    if (sid !== undefined) sidText = text(sid, "CSRFVerifyOptions.sessionId");
    const m = option(options, "maxAge");
    if (m !== undefined) {
      errors.validateInteger(m, "CSRFVerifyOptions.maxAge", 0, Number.MAX_SAFE_INTEGER);
      maxAge = m;
    }
    const enc = option(options, "encoding");
    const encText = format(enc, "CSRFVerifyOptions.encoding");
    const alg = option(options, "algorithm");
    const algText = alg === undefined ? undefined : text(alg, "CSRFVerifyOptions.algorithm");
    if (tok === "") throw invalid("Token must be a non-empty string");
    if (sec !== undefined && sec === "") throw invalid("Secret must be a non-empty string");
    if (sidText !== undefined) {
      if (sidText === "") throw invalid("sessionId must be a non-empty string");
      sessionId = sidText;
    }
    encoding = checkFormat(encText);
    algorithm = algText === undefined ? "blake2b256" : algorithmOf(algText, "");
  } else if (tok === "") throw invalid("Token must be a non-empty string");
  const key = sec === undefined ? theDefaultSecret() : new TextEncoder().encode(sec);
  const bytes = decode(tok, encoding);
  if (bytes === null || bytes.length <= 32) return false;
  const head = bytes.subarray(0, 32);
  const msg = new Uint8Array(32 + sessionBytes(sessionId).length);
  msg.set(head, 0);
  msg.set(sessionBytes(sessionId), 32);
  const want = hmac(algorithm, key, msg);
  const got = bytes.subarray(32);
  if (got.length !== want.length) return false;
  let diff = 0;
  for (let i = 0; i < want.length; i++) diff |= got[i] ^ want[i];
  if (diff !== 0) return false;
  const dv = new DataView(head.buffer, head.byteOffset, 32);
  const created = Number(dv.getBigUint64(0));
  const life = Number(dv.getBigUint64(24));
  const age = Date.now() - created;
  if (life !== 0 && age > life) return false;
  if (age > maxAge) return false;
  return true;
}

Object.defineProperty(generate, "length", { value: 0 });
Object.defineProperty(verify, "length", { value: 1 });
Object.defineProperty(generate, "name", { value: "generate" });
Object.defineProperty(verify, "name", { value: "verify" });

export const CSRF = { generate, verify };

export default { CSRF };
