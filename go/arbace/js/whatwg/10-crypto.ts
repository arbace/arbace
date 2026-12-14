// The Web Cryptography API (W3C, Level 2 with the secure curves Ed25519 and X25519): Crypto (getRandomValues, randomUUID,
// subtle), SubtleCrypto and CryptoKey over the natives (Go's crypto): digest; HMAC; AES-GCM, AES-CBC, AES-CTR, AES-KW, AES-CFB-8
// (the Bun host's), ChaCha20-Poly1305; ECDSA, ECDH (P-256, P-384, P-521); Ed25519, X25519; RSASSA-PKCS1-v1_5, RSA-PSS, RSA-OAEP;
// PBKDF2, HKDF; the formats raw, raw-secret, spki, pkcs8 and jwk; wrapKey and unwrapKey. Every operation runs synchronously in a
// promise's job; its errors are the standard's DOMExceptions (NotSupportedError, SyntaxError, InvalidAccessError, DataError,
// OperationError).

const algNames = ["SHA-1", "SHA-256", "SHA-384", "SHA-512", "SHA3-256", "SHA3-384", "SHA3-512", "HMAC", "AES-GCM", "AES-CBC", "AES-CTR", "AES-KW", "ECDSA", "ECDH", "Ed25519", "X25519",
  "RSASSA-PKCS1-v1_5", "RSA-PSS", "RSA-OAEP", "PBKDF2", "HKDF", "ChaCha20-Poly1305", ...(host.bun ? ["AES-CFB-8"] : []),
  "ML-DSA-44", "ML-DSA-65", "ML-DSA-87", "ML-KEM-768", "ML-KEM-1024"];
// JS11.4 CR: ML-DSA (FIPS 204) and ML-KEM (FIPS 203) as the Modern Algorithms draft has them (Bun's AKP keys: ML-KEM-512 is not
// one, BoringSSL has none), over the natives' crypto/mldsa and crypto/mlkem: a private key its seed and its public key
const mldsaNames = ["ML-DSA-44", "ML-DSA-65", "ML-DSA-87"];
const mlkemNames = ["ML-KEM-768", "ML-KEM-1024"];
const akpNames = [...mldsaNames, ...mlkemNames];
// SHA-3 (FIPS 202) as the Modern Algorithms draft names it (JS11.4e): its keys' JWKs carry no alg.
const hashNames = ["SHA-1", "SHA-256", "SHA-384", "SHA-512", "SHA3-256", "SHA3-384", "SHA3-512"];
const rsaNames = ["RSASSA-PKCS1-v1_5", "RSA-PSS", "RSA-OAEP"];
// JS11.4t: AES-CFB-8 (the Bun host's alone, as Bun's Web Crypto has it: an AesCbcParams-like iv of 16 bytes, JWK alg A<bits>CFB8)
const aesNames = ["AES-GCM", "AES-CBC", "AES-CTR", "AES-KW", ...(host.bun ? ["AES-CFB-8"] : [])];
// JS11.4t: the ciphers beside AES-KW that encrypt and wrap: ChaCha20-Poly1305 (the Modern Algorithms draft: a 256-bit key
// imported as raw-secret or jwk, alg C20P; a 12-byte iv, additionalData, tagLength 128 only)
const cipherNames = ["AES-GCM", "AES-CBC", "AES-CTR", ...(host.bun ? ["AES-CFB-8"] : []), "ChaCha20-Poly1305"];
const curveNames = ["P-256", "P-384", "P-521"];

// the usages each algorithm's keys may have: [secret, public, private]
const usagesFor: Record<string, [string[], string[], string[]]> = {
  "HMAC": [["sign", "verify"], [], []],
  "AES-GCM": [["encrypt", "decrypt", "wrapKey", "unwrapKey"], [], []],
  "AES-CBC": [["encrypt", "decrypt", "wrapKey", "unwrapKey"], [], []],
  "AES-CTR": [["encrypt", "decrypt", "wrapKey", "unwrapKey"], [], []],
  "AES-KW": [["wrapKey", "unwrapKey"], [], []],
  "AES-CFB-8": [["encrypt", "decrypt", "wrapKey", "unwrapKey"], [], []],
  "ChaCha20-Poly1305": [["encrypt", "decrypt", "wrapKey", "unwrapKey"], [], []],
  "ECDSA": [[], ["verify"], ["sign"]],
  "Ed25519": [[], ["verify"], ["sign"]],
  "RSASSA-PKCS1-v1_5": [[], ["verify"], ["sign"]],
  "RSA-PSS": [[], ["verify"], ["sign"]],
  "RSA-OAEP": [[], ["encrypt", "wrapKey"], ["decrypt", "unwrapKey"]],
  "ECDH": [[], [], ["deriveKey", "deriveBits"]],
  "X25519": [[], [], ["deriveKey", "deriveBits"]],
  "PBKDF2": [["deriveKey", "deriveBits"], [], []],
  "HKDF": [["deriveKey", "deriveBits"], [], []],
  "ML-DSA-44": [[], ["verify"], ["sign"]],
  "ML-DSA-65": [[], ["verify"], ["sign"]],
  "ML-DSA-87": [[], ["verify"], ["sign"]],
  "ML-KEM-768": [[], ["encapsulateKey", "encapsulateBits"], ["decapsulateKey", "decapsulateBits"]],
  "ML-KEM-1024": [[], ["encapsulateKey", "encapsulateBits"], ["decapsulateKey", "decapsulateBits"]],
};
// KeyUsage in the enumeration's order (the Modern Algorithms draft adds the KEM usages after unwrapKey)
const allUsages = ["encrypt", "decrypt", "sign", "verify", "deriveKey", "deriveBits", "wrapKey", "unwrapKey", "encapsulateKey", "encapsulateBits", "decapsulateKey", "decapsulateBits"];

function notSupported(what: string): never {
  throw domException("Unrecognized or unsupported algorithm: " + what, "NotSupportedError");
}

// unrecognized (JS11.4 CR): the normalization's failure, an algorithm not registered for the operation, in Node's and Bun's
// words; RSAES-PKCS1-v1_5 refused by name, as Bun refuses it
function unrecognized(name?: string): never {
  if (name !== undefined && name.toUpperCase() === "RSAES-PKCS1-V1_5") throw domException("RSAES-PKCS1-v1_5 support is deprecated", "NotSupportedError");
  throw domException("Unrecognized algorithm name", "NotSupportedError");
}

// codeError: a TypeError with Node's code (Bun's SubtleCrypto takes Node's argument checks)
function codeError(code: string, message: string): any {
  const e: any = new $TypeError(message);
  e.code = code;
  return e;
}

// usageError: a usage the algorithm's key cannot have, in Bun's words (generateKey's RSA "a RSA key", importKey's the name)
function usageError(name: string, op: string): any {
  let what = "an " + name;
  if (aesNames.includes(name)) what = "an AES";
  else if (rsaNames.includes(name)) what = op === "generateKey" ? "a RSA" : "an " + name;
  else if (name === "ChaCha20-Poly1305" || name === "PBKDF2" || name === "HKDF") what = "a " + name;
  return domException("Unsupported key usage for " + what + " key", "SyntaxError");
}

function cryptoBytes(v: any, what: string): Uint8Array {
  if (!isBufferSource(v)) throw new $TypeError("Failed to execute '" + what + "' on 'SubtleCrypto': the data is not a BufferSource.");
  return bytesCopy(v);
}

function canonicalName(name: any): string {
  const s = toDOMString(name);
  const n = s.toUpperCase();
  const found = algNames.find((a) => a.toUpperCase() === n);
  if (found === undefined) unrecognized(s);
  return found;
}

function normalizeHash(h: any): string {
  if (h === undefined) throw new $TypeError("Algorithm: hash: Missing or not an AlgorithmIdentifier");
  const n = canonicalName(isObject(h) ? h.name : h);
  if (!hashNames.includes(n)) unrecognized();
  return n;
}

// normalize: the algorithm for the operation as a record {name, ...its members converted}
function normalize(alg: any, op: string): any {
  if (typeof alg === "string") alg = { name: alg };
  if (!isObject(alg)) throw new $TypeError("Algorithm: Not an object");
  if (alg.name === undefined) throw new $TypeError("Algorithm: name: Missing or not a string");
  const name = canonicalName(alg.name);
  const r: any = { name };
  const need = (k: string) => {
    if (alg[k] === undefined) throw new $TypeError(name + ": " + k + ": Missing");
    return alg[k];
  };
  const supported: Record<string, string[]> = {
    digest: hashNames,
    sign: ["HMAC", "ECDSA", "Ed25519", "RSASSA-PKCS1-v1_5", "RSA-PSS", ...mldsaNames],
    verify: ["HMAC", "ECDSA", "Ed25519", "RSASSA-PKCS1-v1_5", "RSA-PSS", ...mldsaNames],
    encrypt: [...cipherNames, "RSA-OAEP"],
    decrypt: [...cipherNames, "RSA-OAEP"],
    generateKey: ["HMAC", ...aesNames, "ChaCha20-Poly1305", "ECDSA", "ECDH", "Ed25519", "X25519", ...rsaNames, ...akpNames],
    importKey: ["HMAC", ...aesNames, "ChaCha20-Poly1305", "ECDSA", "ECDH", "Ed25519", "X25519", ...rsaNames, "PBKDF2", "HKDF", ...akpNames],
    deriveBits: ["ECDH", "X25519", "PBKDF2", "HKDF"],
    // the KDFs' keys have no length: deriveKey takes the whole derived secret (JS11.4 CR)
    "get key length": ["HMAC", ...aesNames, "ChaCha20-Poly1305", "PBKDF2", "HKDF"],
    encapsulate: mlkemNames,
    decapsulate: mlkemNames,
    wrapKey: ["AES-KW", ...cipherNames, "RSA-OAEP"],
    unwrapKey: ["AES-KW", ...cipherNames, "RSA-OAEP"],
  };
  if (!supported[op].includes(name)) unrecognized();
  switch (op) {
    case "sign": case "verify":
      if (name === "ECDSA") r.hash = normalizeHash(need("hash"));
      if (name === "RSA-PSS") r.saltLength = toUnsignedLong(need("saltLength"));
      if (mldsaNames.includes(name) && alg.context !== undefined) r.context = cryptoBytes(alg.context, op);
      break;
    case "encrypt": case "decrypt": case "wrapKey": case "unwrapKey":
      if (name === "AES-GCM") {
        r.iv = cryptoBytes(need("iv"), op);
        r.additionalData = alg.additionalData === undefined ? new $Uint8Array(0) : cryptoBytes(alg.additionalData, op);
        r.tagLength = alg.tagLength === undefined ? 128 : toUnsignedLong(alg.tagLength);
      } else if (name === "AES-CBC" || name === "AES-CFB-8") {
        r.iv = cryptoBytes(need("iv"), op);
      } else if (name === "ChaCha20-Poly1305") {
        r.iv = cryptoBytes(need("iv"), op);
        r.additionalData = alg.additionalData === undefined ? new $Uint8Array(0) : cryptoBytes(alg.additionalData, op);
        if (alg.tagLength !== undefined) r.tagLength = toUnsignedLong(alg.tagLength);
      } else if (name === "AES-CTR") {
        r.counter = cryptoBytes(need("counter"), op);
        r.length = toUnsignedLong(need("length"));
      } else if (name === "RSA-OAEP") {
        r.label = alg.label === undefined ? new $Uint8Array(0) : cryptoBytes(alg.label, op);
      }
      break;
    case "generateKey":
      if (name === "HMAC") {
        r.hash = normalizeHash(need("hash"));
        if (alg.length !== undefined) r.length = toUnsignedLong(alg.length);
      } else if (aesNames.includes(name)) {
        r.length = toUnsignedLong(need("length"));
      } else if (name === "ECDSA" || name === "ECDH") {
        r.namedCurve = toDOMString(need("namedCurve"));
      } else if (rsaNames.includes(name)) {
        r.modulusLength = toUnsignedLong(need("modulusLength"));
        r.publicExponent = cryptoBytes(need("publicExponent"), op);
        r.hash = normalizeHash(need("hash"));
      }
      break;
    case "importKey":
      if (name === "HMAC") {
        r.hash = normalizeHash(need("hash"));
        if (alg.length !== undefined) r.length = toUnsignedLong(alg.length);
      } else if (name === "ECDSA" || name === "ECDH") {
        r.namedCurve = toDOMString(need("namedCurve"));
      } else if (rsaNames.includes(name)) {
        r.hash = normalizeHash(need("hash"));
      }
      break;
    case "deriveBits":
      if (name === "ECDH" || name === "X25519") {
        const pub = need("public");
        if (!keySlot.has(pub)) throw new $TypeError(name + ": public: Not a CryptoKey");
        r.public = pub;
      } else if (name === "PBKDF2") {
        r.salt = cryptoBytes(need("salt"), op);
        r.iterations = toUnsignedLong(need("iterations"));
        r.hash = normalizeHash(need("hash"));
      } else if (name === "HKDF") {
        r.hash = normalizeHash(need("hash"));
        r.salt = cryptoBytes(need("salt"), op);
        r.info = cryptoBytes(need("info"), op);
      }
      break;
    case "get key length":
      if (name === "HMAC") {
        r.hash = normalizeHash(need("hash"));
        if (alg.length !== undefined) r.length = toUnsignedLong(alg.length);
      } else if (name === "ChaCha20-Poly1305") {
        r.length = 256;
      } else if (name === "PBKDF2" || name === "HKDF") {
        r.length = null;
      } else {
        r.length = toUnsignedLong(need("length"));
      }
      break;
  }
  return r;
}

function toUnsignedLong(v: any): number {
  const n = Number(v);
  if (!Number.isFinite(n)) return 0;
  return ((Math.trunc(n) % 4294967296) + 4294967296) % 4294967296;
}

// ---- CryptoKey

const keySlot = new WeakMap<object, any>();
let constructingKey = false;

function keyOf(k: any): any {
  const s = keySlot.get(k);
  if (!s) illegal("CryptoKey");
  return s;
}

class CryptoKey {
  constructor() {
    if (!constructingKey) throw new $TypeError("Illegal constructor");
  }
  get type() { return keyOf(this).type; }
  get extractable() { return keyOf(this).extractable; }
  get algorithm() {
    const s = keyOf(this);
    if (s.algObj === undefined) s.algObj = algorithmObject(s.algorithm);
    return s.algObj;
  }
  get usages() {
    const s = keyOf(this);
    if (s.usagesObj === undefined) s.usagesObj = s.usages.slice();
    return s.usagesObj;
  }
}
idlEnumerable(CryptoKey);
setToStringTag(CryptoKey, "CryptoKey");
// Node's inspection of a key (the Bun host's alone, JS11.4 INSPECT)
if (host.bun) {
  $defineProperty(CryptoKey.prototype, $Symbol.for("nodejs.util.inspect.custom"), {
    value: function (this: any, depth: any, options: any, inspect: any) {
      return inspectData(this, "CryptoKey", depth, options, inspect, () => ({ type: this.type, extractable: this.extractable, algorithm: this.algorithm, usages: this.usages }));
    },
    writable: true, configurable: true,
  });
}

function algorithmObject(a: any): any {
  const o: any = { name: a.name };
  if (a.length !== undefined) o.length = a.length;
  if (a.namedCurve !== undefined) o.namedCurve = a.namedCurve;
  if (a.modulusLength !== undefined) {
    o.modulusLength = a.modulusLength;
    o.publicExponent = new $Uint8Array(a.publicExponent);
  }
  if (a.hash !== undefined) o.hash = { name: a.hash };
  return o;
}

function newKey(type: string, extractable: boolean, algorithm: any, usages: string[], material: any): any {
  constructingKey = true;
  let k: any;
  try {
    k = new CryptoKey();
  } finally {
    constructingKey = false;
  }
  // usages in the standard's order, without repeats
  const us = allUsages.filter((u) => usages.includes(u));
  keySlot.set(k, { type, extractable, algorithm, usages: us, material });
  return k;
}

function checkUsages(usages: any): string[] {
  if (!isObject(usages) || typeof usages[$Symbol.iterator] !== "function") throw new $TypeError("Failed to execute on 'SubtleCrypto': keyUsages is not a sequence.");
  const out: string[] = [];
  for (const u of usages) {
    const s = toDOMString(u);
    if (!allUsages.includes(s)) throw new $TypeError("Failed to execute on 'SubtleCrypto': '" + s + "' is not a valid enum value of type KeyUsage.");
    out.push(s);
  }
  return out;
}

function allowed(usages: string[], ok: string[], name: string, op: string) {
  for (const u of usages) if (!ok.includes(u)) throw usageError(name, op);
}

function requireUsage(key: any, usage: string, name: string) {
  const s = keyOf(key);
  if (s.algorithm.name !== name) throw domException("The requested operation is not valid for the provided key", "InvalidAccessError");
  if (!s.usages.includes(usage)) throw domException("key.usages does not permit this operation", "InvalidAccessError");
}

// ---- base64url for JWK

// JS11.4t: the engine's Uint8Array.prototype.toBase64 (ES2026's), base64url without padding, taken as the layer loads; a
// byte at a time in script took seconds for a megabyte's key (Bun's web-crypto.test.ts, "oversized outputs")
const $u8ToBase64 = ($Uint8Array.prototype as any).toBase64;
function b64uEncode(b: Uint8Array): string {
  return $apply($u8ToBase64, b, [{ alphabet: "base64url", omitPadding: true }]);
}

// b64uDecodeLoose: an oct JWK's k as Node's and Bun's base64url decoder reads it: characters outside the alphabet skipped, a
// final lone character dropped ("!!!" is no bytes, which the length checks refuse)
function b64uDecodeLoose(s: any): Uint8Array {
  if (typeof s !== "string") throw domException("Invalid keyData", "DataError");
  let t = s.replace(/[^A-Za-z0-9_\-+/]/g, "").replace(/\+/g, "-").replace(/\//g, "_");
  if (t.length % 4 === 1) t = t.slice(0, -1);
  return b64uDecode(t);
}

function b64uDecode(s: any): Uint8Array {
  // RFC 7515's base64url without padding; a final group of two or three characters may carry trailing bits that are not zero
  // (Deno's and Bun's WebCrypto take them and drop them), a length of 1 mod 4 is no encoding
  if (typeof s === "string") s = s.replace(/={1,2}$/, ""); // and up to two "=" of padding
  if (typeof s !== "string" || /[^A-Za-z0-9_-]/.test(s) || s.length % 4 === 1) throw domException("Invalid base64url in the JWK", "DataError");
  const abc = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";
  const out = new $Uint8Array(Math.floor((s.length * 6) / 8));
  let acc = 0, bits = 0, j = 0;
  for (let i = 0; i < s.length; i++) {
    acc = (acc << 6) | abc.indexOf(s[i]);
    bits += 6;
    if (bits >= 8) {
      bits -= 8;
      out[j++] = (acc >> bits) & 0xff;
      acc &= (1 << bits) - 1;
    }
  }
  return out;
}

const jwkAlgSuffix: Record<string, string> = { "SHA-1": "1", "SHA-256": "256", "SHA-384": "384", "SHA-512": "512" };

function jwkAlgOf(name: string, a: any): string | undefined {
  if (a.hash !== undefined && jwkAlgSuffix[a.hash] === undefined) return undefined;
  const bits = a.length;
  switch (name) {
    case "HMAC": return "HS" + jwkAlgSuffix[a.hash];
    case "AES-GCM": return "A" + bits + "GCM";
    case "AES-CBC": return "A" + bits + "CBC";
    case "AES-CTR": return "A" + bits + "CTR";
    case "AES-KW": return "A" + bits + "KW";
    case "AES-CFB-8": return "A" + bits + "CFB8";
    case "ChaCha20-Poly1305": return "C20P";
    case "RSASSA-PKCS1-v1_5": return "RS" + jwkAlgSuffix[a.hash];
    case "RSA-PSS": return "PS" + jwkAlgSuffix[a.hash];
    case "RSA-OAEP": return a.hash === "SHA-1" ? "RSA-OAEP" : "RSA-OAEP-" + jwkAlgSuffix[a.hash];
    case "ECDSA": return { "P-256": "ES256", "P-384": "ES384", "P-521": "ES512" }[a.namedCurve as "P-256"];
    case "Ed25519": return "EdDSA";
  }
  return undefined;
}

// jwkMembers: the JsonWebKey dictionary's members in their (lexicographic) order, each read once (a getter's error propagates);
// key_ops a sequence of KeyUsage, an entry beyond the enumeration a TypeError (Bun's)
const jwkMemberNames = ["alg", "crv", "d", "dp", "dq", "e", "ext", "k", "key_ops", "kty", "n", "oth", "p", "priv", "pub", "q", "qi", "use", "x", "y"];
function jwkMembers(v: any): any {
  if (!isObject(v)) throw new $TypeError("Failed to execute 'importKey': the key data is not a JsonWebKey.");
  const out: any = {};
  for (const m of jwkMemberNames) {
    const x = v[m];
    if (x !== undefined) out[m] = x;
  }
  if (out.key_ops !== undefined) {
    if (!isObject(out.key_ops) || typeof out.key_ops[$Symbol.iterator] !== "function") throw new $TypeError("key_ops is not a sequence");
    const ops = [...out.key_ops];
    for (const u of ops) if (typeof u !== "string" || !allUsages.includes(u)) throw new $TypeError("value must be enumeration (string)");
    out.key_ops = ops;
  }
  return out;
}

// checkJwk: Bun's (Node's) checks of an imported JWK in their order: kty, use, key_ops (a repeated operation first, then the
// usages), ext, alg
function checkJwk(jwk: any, kty: string, alg: any, usages: string[], extractable: boolean) {
  if (jwk.kty !== kty) throw domException(jwk.kty === undefined ? "Invalid keyData" : 'Invalid JWK "kty" Parameter', "DataError");
  if (usages.length > 0 && jwk.use !== undefined && jwk.use !== (usages.some((u) => u === "sign" || u === "verify") ? "sig" : "enc")) {
    throw domException('Invalid JWK "use" Parameter', "DataError");
  }
  if (jwk.key_ops !== undefined) {
    const seen = new Set<string>();
    for (const u of jwk.key_ops) {
      if (seen.has(u)) throw domException("Duplicate key operation", "DataError");
      seen.add(u);
    }
    for (const u of usages) if (!jwk.key_ops.includes(u)) throw domException("Key operations and usage mismatch", "DataError");
  }
  if (jwk.ext === false && extractable) throw domException('JWK "ext" Parameter and extractable mismatch', "DataError");
  const want = jwkAlgOf(alg.name, alg);
  if (jwk.alg !== undefined && want !== undefined && jwk.alg !== want) throw domException('JWK "alg" does not match the requested algorithm', "DataError");
}

// ---- the operations

function run(f: () => any): any {
  try {
    return resolvedWith(f());
  } catch (e) {
    return rejectedWith(e);
  }
}

function checkKeyLength(name: string, bits: number) {
  if (name === "HMAC") {
    if (bits === 0) throw domException("The HMAC key length is 0", "DataError");
    return;
  }
  if (bits !== 128 && bits !== 192 && bits !== 256) throw domException("AES key data must be 128 or 256 bits", "DataError");
}

function hmacLength(a: any): number {
  return a.length !== undefined ? a.length : native.hashLength(a.hash);
}

function secretKey(name: string, a: any, bytes: Uint8Array, extractable: boolean, usages: string[]): any {
  const alg: any = { name };
  if (name === "HMAC") {
    alg.hash = a.hash;
    let bits = bytes.length * 8;
    if (a.length !== undefined) {
      if (a.length > bits || a.length <= bits - 8) throw domException("The key length does not match the data", "DataError");
      bits = a.length;
    }
    if (bits === 0) throw domException("The HMAC key length is 0", "DataError");
    alg.length = bits;
  } else if (aesNames.includes(name)) {
    checkKeyLength(name, bytes.length * 8);
    alg.length = bytes.length * 8;
  } else if (name === "ChaCha20-Poly1305" && bytes.length !== 32) {
    throw domException("ChaCha20-Poly1305 key data must be 256 bits", "DataError");
  }
  return newKey("secret", extractable, alg, usages, bytes);
}

function asymmetricAlg(a: any, handle: any): any {
  const alg: any = { name: a.name };
  const [curve, modulus, exp] = native.keyInfo(handle);
  if (a.name === "ECDSA" || a.name === "ECDH") alg.namedCurve = curve;
  if (rsaNames.includes(a.name)) {
    alg.modulusLength = modulus;
    alg.publicExponent = exp;
    alg.hash = a.hash;
  }
  return alg;
}

function nativeKind(name: string): string {
  return rsaNames.includes(name) ? "RSA" : name;
}

// keyTypeOf: the algorithm family of an spki's or pkcs8's AlgorithmIdentifier (its OID), "" when the DER is not one or its
// algorithm is not known here (the natives judge it)
const keyOids: Record<string, string> = {
  "2a864886f70d010101": "RSA", "2a864886f70d01010a": "RSA", "2a8648ce3d0201": "EC", "2b6570": "Ed25519", "2b656e": "X25519",
  "608648016503040311": "ML-DSA-44", "608648016503040312": "ML-DSA-65", "608648016503040313": "ML-DSA-87",
  "608648016503040402": "ML-KEM-768", "608648016503040403": "ML-KEM-1024",
};
function derAt(b: Uint8Array, i: number): { tag: number; start: number; end: number } {
  if (i + 2 > b.length) throw domException("Invalid keyData", "DataError");
  const tag = b[i];
  let len = b[i + 1], at = i + 2;
  if (len & 0x80) {
    const n = len & 0x7f;
    if (n === 0 || n > 3 || at + n > b.length) throw domException("Invalid keyData", "DataError");
    len = 0;
    for (let j = 0; j < n; j++) len = len * 256 + b[at + j];
    at += n;
  }
  if (at + len > b.length) throw domException("Invalid keyData", "DataError");
  return { tag, start: at, end: at + len };
}
function derTLV(tag: number, body: Uint8Array): Uint8Array {
  const n = body.length;
  const head = n < 128 ? [tag, n] : n < 256 ? [tag, 0x81, n] : n < 65536 ? [tag, 0x82, n >> 8, n & 0xff] : [tag, 0x83, n >> 16, (n >> 8) & 0xff, n & 0xff];
  const out = new $Uint8Array(head.length + n);
  out.set(head, 0);
  out.set(body, head.length);
  return out;
}
function derCat(...parts: Uint8Array[]): Uint8Array {
  let n = 0;
  for (const p of parts) n += p.length;
  const out = new $Uint8Array(n);
  let at = 0;
  for (const p of parts) { out.set(p, at); at += p.length; }
  return out;
}
function keyTypeOf(format: string, der: Uint8Array): string {
  try {
    const seq = derAt(der, 0);
    let e = derAt(der, seq.start);
    if (format === "pkcs8") e = derAt(der, e.end);
    const oid = derAt(der, e.start);
    if (oid.tag !== 0x06) return "";
    let hex = "";
    for (let i = oid.start; i < oid.end; i++) hex += (der[i] < 16 ? "0" : "") + der[i].toString(16);
    return keyOids[hex] || "";
  } catch {
    return "";
  }
}
const familyOf = (name: string) => (rsaNames.includes(name) ? "RSA" : name === "ECDSA" || name === "ECDH" ? "EC" : name);

// the AKP keys (JS11.4 CR): {seed, pub} (a public key's seed undefined), SPKI and PKCS#8 as RFC 9881 and
// draft-ietf-lamps-kyber-certificates write them (the private key the seed, [0], as node:crypto's layer writes it too), JWK kty
// AKP (pub, priv the seed), raw-public and raw-seed
const akpOid = (name: string) => {
  const hex = Object.keys(keyOids).find((o) => keyOids[o] === name)!;
  const b = new $Uint8Array(hex.length / 2);
  for (let i = 0; i < b.length; i++) b[i] = parseInt(hex.slice(2 * i, 2 * i + 2), 16);
  return derTLV(0x06, b);
};
const akpSeedLength = (name: string) => (mldsaNames.includes(name) ? 32 : 64);
const mldsaLevel = (name: string) => Number(name.slice(7));
const mlkemBits = (name: string) => Number(name.slice(7));
function akpFromSeed(name: string, seed: Uint8Array): any {
  if (seed.length !== akpSeedLength(name)) throw domException("Invalid keyData", "DataError");
  const [sd, pub] = nativeResult(mldsaNames.includes(name) ? native.mldsaKeys(mldsaLevel(name), seed) : native.mlkemKeys(mlkemBits(name), seed));
  return { seed: sd, pub };
}
function akpFromPublic(name: string, pub: Uint8Array): any {
  const none = new $Uint8Array(0);
  try {
    if (mldsaNames.includes(name)) nativeResult(native.mldsaVerify(mldsaLevel(name), pub, none, none, none));
    else nativeResult(native.mlkemEncapsulate(mlkemBits(name), pub));
  } catch {
    throw domException("Invalid keyData", "DataError");
  }
  return { seed: undefined, pub };
}
function akpImport(name: string, format: string, data: any): any {
  switch (format) {
    case "raw-public": return akpFromPublic(name, data);
    case "raw-seed": return akpFromSeed(name, data);
    case "spki": {
      if (keyTypeOf("spki", data) !== name) throw domException(keyTypeOf("spki", data) === "" ? "Invalid keyData" : "Invalid key type", "DataError");
      const seq = derAt(data, 0), id = derAt(data, seq.start), bits = derAt(data, id.end);
      if (bits.tag !== 0x03 || data[bits.start] !== 0) throw domException("Invalid keyData", "DataError");
      return akpFromPublic(name, data.slice(bits.start + 1, bits.end));
    }
    case "pkcs8": {
      if (keyTypeOf("pkcs8", data) !== name) throw domException(keyTypeOf("pkcs8", data) === "" ? "Invalid keyData" : "Invalid key type", "DataError");
      const seq = derAt(data, 0), ver = derAt(data, seq.start), id = derAt(data, ver.end), body = derAt(data, id.end);
      const inner = data.subarray(body.start, body.end), c = derAt(inner, 0);
      let seed: Uint8Array | undefined;
      if (c.tag === 0x80) seed = inner.slice(c.start, c.end);
      else if (c.tag === 0x30) {
        const x = derAt(inner, c.start);
        if (x.tag === 0x04) seed = inner.slice(x.start, x.end);
      }
      if (seed === undefined) throw domException("Importing an " + name + " PKCS#8 key without a seed is not supported", "NotSupportedError");
      return akpFromSeed(name, seed);
    }
    case "jwk": {
      if (data.alg !== name) throw domException('JWK "alg" Parameter and algorithm name mismatch', "DataError");
      if (typeof data.pub !== "string") throw domException("Invalid keyData", "DataError");
      const pub = b64uDecode(data.pub);
      if (data.priv === undefined) return akpFromPublic(name, pub);
      const k = akpFromSeed(name, b64uDecode(data.priv));
      if (k.pub.length !== pub.length || k.pub.some((x: number, i: number) => x !== pub[i])) throw domException("Invalid keyData", "DataError");
      return k;
    }
  }
  throw domException("Unable to import " + name + " using " + format + " format", "NotSupportedError");
}
function akpExport(name: string, type: string, m: any, format: string): any {
  if (format === "raw-public" && type === "public") return new $Uint8Array(m.pub);
  if (format === "raw-seed" && type === "private") return new $Uint8Array(m.seed);
  if (format === "spki" && type === "public") return derTLV(0x30, derCat(derTLV(0x30, akpOid(name)), derTLV(0x03, derCat(new $Uint8Array([0]), m.pub))));
  if (format === "pkcs8" && type === "private") {
    return derTLV(0x30, derCat(new $Uint8Array([0x02, 0x01, 0x00]), derTLV(0x30, akpOid(name)), derTLV(0x04, derTLV(0x80, m.seed))));
  }
  if (format === "jwk") {
    const jwk: any = { kty: "AKP", alg: name, pub: b64uEncode(m.pub) };
    if (type === "private") jwk.priv = b64uEncode(m.seed);
    return jwk;
  }
  throw domException("Unable to export " + name + " " + type + " key using " + format + " format", "NotSupportedError");
}

// the raw formats' aliases (Node's and Bun's): raw-public and raw-secret are raw for every algorithm that has a raw format
function rawAlias(format: string, name: string): string {
  if (akpNames.includes(name) || name === "ChaCha20-Poly1305") return format;
  return format === "raw-public" || format === "raw-secret" ? "raw" : format;
}

function emptyUsages(type: string): any {
  return domException("Usages cannot be empty when importing a " + type + " key.", "SyntaxError");
}

function importKeyNow(format: string, keyData: any, a: any, extractable: boolean, usages: string[]): any {
  const name = a.name;
  const [secretUses, pubUses, privUses] = usagesFor[name];
  if (format === "jwk") keyData = jwkMembers(keyData);
  if (secretUses.length > 0) {
    format = rawAlias(format, name);
    if (name === "PBKDF2" || name === "HKDF") {
      if (format !== "raw") throw domException("Unable to import " + name + " using " + format + " format", "NotSupportedError");
      if (extractable) throw domException(name + " keys are not extractable", "SyntaxError");
      allowed(usages, secretUses, name, "importKey");
      if (usages.length === 0) throw emptyUsages("secret");
      return newKey("secret", false, { name }, usages, cryptoBytes(keyData, "importKey"));
    }
    allowed(usages, secretUses, name, "importKey");
    let bytes: Uint8Array;
    if (format === "raw-secret" || (format === "raw" && name !== "ChaCha20-Poly1305")) bytes = cryptoBytes(keyData, "importKey");
    else if (format === "jwk") {
      checkJwk(keyData, "oct", { ...a, length: typeof keyData.k === "string" ? b64uDecodeLoose(keyData.k).length * 8 : 0 }, usages, extractable);
      bytes = b64uDecodeLoose(keyData.k);
      if (name === "HMAC" && bytes.length === 0) throw domException("Zero-length key is not supported", "DataError");
    } else throw domException("Unable to import " + name + " using " + format + " format", "NotSupportedError");
    if (usages.length === 0) throw emptyUsages("secret");
    return secretKey(name, a, bytes, extractable, usages);
  }
  if (akpNames.includes(name)) {
    if (format === "jwk") checkJwk(keyData, "AKP", a, usages, extractable);
    const m = akpImport(name, format, format === "jwk" ? keyData : cryptoBytes(keyData, "importKey"));
    const type = m.seed !== undefined ? "private" : "public";
    allowed(usages, type === "private" ? privUses : pubUses, name, "importKey");
    if (type === "private" && usages.length === 0) throw emptyUsages("private");
    return newKey(type, extractable, { name }, usages, m);
  }
  format = rawAlias(format, name);
  let data: any;
  if (format === "jwk") {
    const kty = rsaNames.includes(name) ? "RSA" : name === "ECDSA" || name === "ECDH" ? "EC" : "OKP";
    checkJwk(keyData, kty, a, usages, extractable);
    if (kty === "EC" && keyData.crv !== a.namedCurve) throw domException('JWK "crv" does not match the requested algorithm', "DataError");
    if (kty === "OKP" && keyData.crv !== name) throw domException('JWK "crv" Parameter and algorithm name mismatch', "DataError");
    data = keyData;
    // Ed25519's d may be the seed and its public key (64 bytes): the trailing half must be the key the seed derives
    if (name === "Ed25519" && typeof data.d === "string") {
      const d = b64uDecode(data.d);
      if (d.length === 64) {
        const [h] = nativeResult(native.importKey("Ed25519", "", "jwk", { ...data, d: b64uEncode(d.subarray(0, 32)) }));
        const derived = b64uDecode(nativeResult(native.exportKey(h, "jwk")).x);
        if (derived.some((x: number, i: number) => x !== d[32 + i])) throw domException("Invalid keyData", "DataError");
        data = { ...data, d: b64uEncode(d.subarray(0, 32)) };
      }
    }
  } else if (format === "raw" || format === "spki" || format === "pkcs8") {
    if (format === "raw" && rsaNames.includes(name)) throw domException("Unable to import " + name + " using raw format", "NotSupportedError");
    data = cryptoBytes(keyData, "importKey");
    if (format !== "raw") {
      const t = keyTypeOf(format, data);
      if (t !== "" && t !== familyOf(name)) throw domException("Invalid key type", "DataError");
    }
  } else {
    throw domException("Unable to import " + name + " using " + format + " format", "NotSupportedError");
  }
  const [handle, isPrivate] = nativeResult(native.importKey(nativeKind(name), a.namedCurve || "", format, data));
  const type = isPrivate ? "private" : "public";
  allowed(usages, isPrivate ? privUses : pubUses, name, "importKey");
  if (isPrivate && usages.length === 0) throw emptyUsages("private");
  return newKey(type, extractable, asymmetricAlg(a, handle), usages, handle);
}

function exportKeyNow(format: string, key: any): any {
  const s = keyOf(key);
  if (!s.extractable) throw domException("key is not extractable", "InvalidAccessError");
  const name = s.algorithm.name;
  if (akpNames.includes(name)) {
    const v = akpExport(name, s.type, s.material, format);
    if (format !== "jwk") return v.buffer;
    v.key_ops = s.usages.slice();
    v.ext = s.extractable;
    return v;
  }
  format = rawAlias(format, name);
  if (s.type === "secret") {
    if (name === "PBKDF2" || name === "HKDF") notSupported("exporting " + name + " keys");
    if (format === "raw-secret" || (format === "raw" && name !== "ChaCha20-Poly1305")) return new $Uint8Array(s.material).buffer;
    if (format === "jwk") {
      const jwk: any = { kty: "oct", k: b64uEncode(s.material) };
      // JS11.4t: the synthetic allocation limit (05-blob.ts, the Bun host's) bounds the JWK's k as Bun's output buffers
      if (jwk.k.length > allocationLimit()) throw overBufferLimit();
      const alg = jwkAlgOf(name, s.algorithm);
      if (alg !== undefined) jwk.alg = alg;
      jwk.key_ops = s.usages.slice();
      jwk.ext = s.extractable;
      return jwk;
    }
    throw domException("Unable to export " + name + " secret key using " + format + " format", "NotSupportedError");
  }
  if (format === "raw-seed" || format === "raw-private" || format === "raw-secret") {
    throw domException("Unable to export " + name + " " + s.type + " key using " + format + " format", "NotSupportedError");
  }
  const v = nativeResult(native.exportKey(s.material, format));
  if (format === "jwk") {
    const alg = jwkAlgOf(name, s.algorithm);
    if (alg !== undefined && name !== "ECDH") v.alg = alg;
    v.key_ops = s.usages.slice();
    v.ext = s.extractable;
    return v;
  }
  return v.buffer.byteLength === v.length ? v.buffer : v.slice().buffer;
}

function generateKeyNow(a: any, extractable: boolean, usages: string[]): any {
  const name = a.name;
  const [secretUses, pubUses, privUses] = usagesFor[name];
  if (secretUses.length > 0) {
    allowed(usages, secretUses, name, "generateKey");
    if (usages.length === 0) throw domException("Usages cannot be empty when creating a key.", "SyntaxError");
    let bits: number;
    if (name === "HMAC") bits = hmacLength(a);
    else bits = name === "ChaCha20-Poly1305" ? 256 : a.length;
    checkKeyLength(name, bits);
    if (name !== "HMAC" && bits !== 128 && bits !== 192 && bits !== 256) throw domException("AES key length must be 128, 192 or 256 bits", "OperationError");
    const bytes = native.random(Math.ceil(bits / 8));
    if (bits % 8 !== 0) bytes[bytes.length - 1] &= 0xff << (8 - (bits % 8));
    const alg: any = name === "ChaCha20-Poly1305" ? { name } : { name, length: bits };
    if (name === "HMAC") alg.hash = a.hash;
    return newKey("secret", extractable, alg, usages, bytes);
  }
  allowed(usages, [...pubUses, ...privUses], name, "generateKey");
  const privUsages = usages.filter((u) => privUses.includes(u));
  if (akpNames.includes(name)) {
    if (privUsages.length === 0) throw domException("Usages cannot be empty when creating a key.", "SyntaxError");
    const m = akpFromSeed(name, native.random(akpSeedLength(name)));
    return {
      publicKey: newKey("public", true, { name }, usages.filter((u) => pubUses.includes(u)), { seed: undefined, pub: m.pub }),
      privateKey: newKey("private", extractable, { name }, privUsages, m),
    };
  }
  if (name === "ECDSA" || name === "ECDH") {
    if (!curveNames.includes(a.namedCurve)) notSupported("the curve " + a.namedCurve);
  }
  const [pub, priv] = nativeResult(native.generate(nativeKind(name), a.namedCurve || "", a.modulusLength || 0, a.publicExponent || new $Uint8Array(0)));
  if (privUsages.length === 0) throw domException("Usages cannot be empty when creating a key.", "SyntaxError");
  const alg = asymmetricAlg(a, priv);
  return {
    publicKey: newKey("public", true, alg, usages.filter((u) => pubUses.includes(u)), pub),
    privateKey: newKey("private", extractable, { ...alg }, privUsages, priv),
  };
}

// AES-CTR with Web Crypto's counter: only the low `length` bits of the counter block count, and wrap around to zero without a
// carry into the bits above them. The native cipher counts all 128 bits, so the data is cut where the low bits wrap and each
// piece starts from the counter with them zeroed.
function aesCtr(enc: boolean, material: any, counter: Uint8Array, length: number, data: Uint8Array): Uint8Array {
  const cap = 1n << BigInt(length);
  const c = new $Uint8Array(counter);
  const pieces: Uint8Array[] = [];
  let off = 0;
  do {
    let low = 0n;
    for (let i = 0; i < 16; i++) low = (low << 8n) | BigInt(c[i]);
    low &= cap - 1n;
    const room = cap - low; // the blocks the counter can still give before its low bits wrap
    const rest = data.length - off;
    const blocks = BigInt(Math.ceil(rest / 16));
    const take = room >= blocks ? rest : Number(room) * 16;
    pieces.push(nativeResult(native.aes("AES-CTR", enc, material, c, data.subarray(off, off + take), new $Uint8Array(0), length)));
    off += take;
    // zero the low `length` bits
    for (let bit = 0; bit < length; bit += 8) {
      const idx = 15 - bit / 8;
      const keep = length - bit >= 8 ? 0 : 0xff << (length - bit) & 0xff;
      c[idx] &= keep;
    }
  } while (off < data.length);
  if (pieces.length === 1) return pieces[0];
  let total = 0;
  for (const p of pieces) total += p.length;
  const out = new $Uint8Array(total);
  let at = 0;
  for (const p of pieces) { out.set(p, at); at += p.length; }
  return out;
}

function cipherNow(enc: boolean, a: any, key: any, data: Uint8Array, usage: string): ArrayBuffer {
  requireUsage(key, usage, a.name);
  const s = keyOf(key);
  let out: Uint8Array;
  switch (a.name) {
    case "AES-GCM": {
      if (![32, 64, 96, 104, 112, 120, 128].includes(a.tagLength)) throw domException("The tag length is not valid", "OperationError");
      out = nativeResult(native.aes("AES-GCM", enc, s.material, a.iv, data, a.additionalData, a.tagLength / 8));
      break;
    }
    case "AES-CBC":
      if (a.iv.length !== 16) throw domException("The IV must be 16 bytes", "OperationError");
      out = nativeResult(native.aes("AES-CBC", enc, s.material, a.iv, data, new $Uint8Array(0), 0));
      break;
    case "AES-CTR":
      if (a.counter.length !== 16) throw domException("The counter must be 16 bytes", "OperationError");
      if (a.length === 0 || a.length > 128) throw domException("The counter length must be 1 to 128 bits", "OperationError");
      out = aesCtr(enc, s.material, a.counter, a.length, data);
      break;
    case "AES-KW":
      out = nativeResult(native.aes("AES-KW", enc, s.material, new $Uint8Array(0), data, new $Uint8Array(0), 0));
      break;
    case "AES-CFB-8":
      if (a.iv.length !== 16) throw domException("The IV must be 16 bytes", "OperationError");
      out = nativeResult(native.aes("AES-CFB-8", enc, s.material, a.iv, data, new $Uint8Array(0), 0));
      break;
    case "ChaCha20-Poly1305":
      if (a.iv.length !== 12) throw domException("algorithm.iv must contain exactly 12 bytes", "OperationError");
      if (a.tagLength !== undefined && a.tagLength !== 128) throw domException("The tag length is not valid", "OperationError");
      out = nativeResult(native.aes("ChaCha20-Poly1305", enc, s.material, a.iv, data, a.additionalData, 16));
      break;
    case "RSA-OAEP":
      if (s.type !== (enc ? "public" : "private")) throw domException("The key is not a " + (enc ? "public" : "private") + " key", "InvalidAccessError");
      out = nativeResult(native.rsaOaep(enc, s.material, s.algorithm.hash, a.label, data));
      break;
    default:
      notSupported(a.name);
  }
  if (out.length > allocationLimit()) throw overBufferLimit();
  return out.buffer.byteLength === out.length ? out.buffer : out.slice().buffer;
}

// overBufferLimit (JS11.4t): an output past the synthetic allocation limit (05-blob.ts's allocationLimit, set by
// bun:internal-for-testing; none on the page host) fails the operation as Bun's output buffer limit does (Bun's
// web-crypto.test.ts, "oversized outputs"): a ciphertext or a wrapped key over it, a JWK whose k or whose text is over it
function overBufferLimit(): any {
  return domException("The output is larger than the buffer limit", "OperationError");
}

// checkSaltLength (JS11.4 CR): RSA-PSS's saltLength is an unsigned long, but one beyond an int's range is no salt length a key
// can hold (Bun's: OpenSSL's setter takes an int, whose negative values would select a length); the natives check the rest
// against the key, and take 0 as an empty salt (RFC 8017 §9.1), not "any length"
function checkSaltLength(a: any) {
  if (a.name === "RSA-PSS" && a.saltLength > 0x7fffffff) throw domException("The salt length does not fit the key", "OperationError");
}

function signNow(a: any, key: any, data: Uint8Array): ArrayBuffer {
  requireUsage(key, "sign", a.name);
  const s = keyOf(key);
  if (a.name === "HMAC") return native.hmac(s.algorithm.hash, s.material, data).buffer;
  if (s.type !== "private") throw domException("The key is not a private key", "InvalidAccessError");
  if (mldsaNames.includes(a.name)) {
    return nativeResult(native.mldsaSign(mldsaLevel(a.name), s.material.seed, data, a.context || new $Uint8Array(0))).slice().buffer;
  }
  const hash = a.name === "ECDSA" ? a.hash : s.algorithm.hash || "";
  checkSaltLength(a);
  return nativeResult(native.sign(a.name, s.material, hash, a.saltLength || 0, data)).buffer;
}

function verifyNow(a: any, key: any, sig: Uint8Array, data: Uint8Array): boolean {
  requireUsage(key, "verify", a.name);
  const s = keyOf(key);
  if (a.name === "HMAC") {
    const mac = native.hmac(s.algorithm.hash, s.material, data);
    if (mac.length !== sig.length) return false;
    let diff = 0;
    for (let i = 0; i < mac.length; i++) diff |= mac[i] ^ sig[i];
    return diff === 0;
  }
  if (s.type !== "public") throw domException("The key is not a public key", "InvalidAccessError");
  if (mldsaNames.includes(a.name)) {
    return nativeResult(native.mldsaVerify(mldsaLevel(a.name), s.material.pub, data, sig, a.context || new $Uint8Array(0)));
  }
  const hash = a.name === "ECDSA" ? a.hash : s.algorithm.hash || "";
  checkSaltLength(a);
  // the deliberate fault pss-salt-zero-any (the driver's --fault, a control's): saltLength 0 verified as "any salt" (the natives'
  // -2), the defect JS11.4 CR fixed
  const salt = a.saltLength === 0 && faults.has("pss-salt-zero-any") ? -2 : a.saltLength || 0;
  return nativeResult(native.verify(a.name, s.material, hash, salt, sig, data));
}

function deriveBitsNow(a: any, key: any, length: number | null, usage: string): Uint8Array {
  requireUsage(key, usage, a.name);
  const s = keyOf(key);
  let bits: Uint8Array;
  switch (a.name) {
    case "ECDH": case "X25519": {
      const p = keyOf(a.public);
      if (p.type !== "public") throw domException("The public member is not a public key", "InvalidAccessError");
      if (p.algorithm.name !== a.name) throw domException("key algorithm mismatch", "InvalidAccessError");
      if (a.name === "ECDH" && p.algorithm.namedCurve !== s.algorithm.namedCurve) throw domException("Named curve mismatch", "InvalidAccessError");
      if (s.type !== "private") throw domException("The base key is not a private key", "InvalidAccessError");
      bits = nativeResult(native.derive(s.material, p.material));
      if (length === null) return bits;
      if (length > bits.length * 8) throw domException("The length is too long for the shared secret", "OperationError");
      break;
    }
    case "PBKDF2":
      if (length === null || length % 8 !== 0) throw domException("PBKDF2's length must be a multiple of 8", "OperationError");
      if (a.iterations === 0) throw domException("PBKDF2's iterations must not be 0", "OperationError");
      if (length === 0) return new $Uint8Array(0);
      return nativeResult(native.pbkdf2(a.hash, s.material, a.salt, a.iterations, length / 8));
    case "HKDF":
      if (length === null || length % 8 !== 0) throw domException("HKDF's length must be a multiple of 8", "OperationError");
      if (length === 0) return new $Uint8Array(0);
      return nativeResult(native.hkdf(a.hash, s.material, a.salt, a.info, length / 8));
    default:
      notSupported(a.name);
  }
  const out = bits.slice(0, Math.ceil(length / 8));
  if (length % 8 !== 0) out[out.length - 1] &= 0xff << (8 - (length % 8));
  return out;
}

function keyLengthOf(a: any): number | null {
  if (a.name === "PBKDF2" || a.name === "HKDF") return null;
  if (a.name === "HMAC") return hmacLength(a);
  if (a.name === "ChaCha20-Poly1305") return 256;
  if (a.length !== 128 && a.length !== 192 && a.length !== 256) throw domException("AES key length must be 128, 192 or 256 bits", "OperationError");
  return a.length;
}

// KeyFormat with the Modern Algorithms draft's raw formats; a value beyond it Node's ERR_INVALID_ARG_VALUE (coerced once)
function keyFormat(f: any): string {
  const s = toDOMString(f);
  if (!["raw", "raw-secret", "raw-public", "raw-private", "raw-seed", "spki", "pkcs8", "jwk"].includes(s)) {
    throw codeError("ERR_INVALID_ARG_VALUE", "Failed to execute on 'SubtleCrypto': '" + s + "' is not a valid enum value of type KeyFormat.");
  }
  return s;
}

function jwkToBytes(jwk: any): Uint8Array {
  const order = (o: any): any => {
    if (Array.isArray(o)) return o.map(order);
    if (isObject(o)) {
      const r: any = {};
      for (const k of Object.keys(o).sort()) r[k] = order(o[k]);
      return r;
    }
    return o;
  };
  return utf8Encode(JSON.stringify(order(jwk)));
}

// ---- SubtleCrypto and Crypto

let constructingCrypto = false;

class SubtleCrypto {
  constructor() {
    if (!constructingCrypto) throw new $TypeError("Illegal constructor");
  }
  digest(algorithm: any, data: any) {
    return run(() => {
      const a = normalize(algorithm, "digest");
      return native.digest(a.name, cryptoBytes(data, "digest")).buffer;
    });
  }
  encrypt(algorithm: any, key: any, data: any) {
    return run(() => cipherNow(true, normalize(algorithm, "encrypt"), key, cryptoBytes(data, "encrypt"), "encrypt"));
  }
  decrypt(algorithm: any, key: any, data: any) {
    return run(() => cipherNow(false, normalize(algorithm, "decrypt"), key, cryptoBytes(data, "decrypt"), "decrypt"));
  }
  sign(algorithm: any, key: any, data: any) {
    return run(() => signNow(normalize(algorithm, "sign"), key, cryptoBytes(data, "sign")));
  }
  verify(algorithm: any, key: any, signature: any, data: any) {
    return run(() => verifyNow(normalize(algorithm, "verify"), key, cryptoBytes(signature, "verify"), cryptoBytes(data, "verify")));
  }
  generateKey(algorithm: any, extractable: any, keyUsages: any) {
    return run(() => generateKeyNow(normalize(algorithm, "generateKey"), !!extractable, checkUsages(keyUsages)));
  }
  importKey(format: any, keyData: any, algorithm: any, extractable: any, keyUsages: any) {
    return run(() => {
      const f = keyFormat(format);
      if (f === "jwk" && (!isObject(keyData) || isBufferSource(keyData))) {
        throw new $TypeError("Failed to execute 'importKey' on 'SubtleCrypto': the key data does not match the format " + f + ".");
      }
      // a buffer format's key data is a BufferSource, never read as a dictionary (Node's argument check)
      if (f !== "jwk" && !isBufferSource(keyData)) {
        throw codeError("ERR_INVALID_ARG_TYPE", "Failed to execute 'importKey' on 'SubtleCrypto': 2nd argument is not instance of ArrayBuffer, Buffer, TypedArray, or DataView.");
      }
      return importKeyNow(f, keyData, normalize(algorithm, "importKey"), !!extractable, checkUsages(keyUsages));
    });
  }
  exportKey(format: any, key: any) {
    return run(() => exportKeyNow(keyFormat(format), key));
  }
  deriveBits(algorithm: any, baseKey: any, length: any = null) {
    return run(() => deriveBitsNow(normalize(algorithm, "deriveBits"), baseKey, length === null || length === undefined ? null : toUnsignedLong(length), "deriveBits").buffer);
  }
  deriveKey(algorithm: any, baseKey: any, derivedKeyType: any, extractable: any, keyUsages: any) {
    return run(() => {
      const a = normalize(algorithm, "deriveBits");
      const imp = normalize(derivedKeyType, "importKey");
      const len = keyLengthOf(normalize(derivedKeyType, "get key length"));
      const usages = checkUsages(keyUsages);
      const bits = deriveBitsNow(a, baseKey, len, "deriveKey");
      return importKeyNow("raw-secret", bits, imp, !!extractable, usages);
    });
  }
  wrapKey(format: any, key: any, wrappingKey: any, wrapAlgorithm: any) {
    return run(() => {
      const f = keyFormat(format);
      const a = normalize(wrapAlgorithm, "wrapKey");
      if (!keyOf(key).extractable) throw domException("key is not extractable", "InvalidAccessError");
      const exported = exportKeyNow(f, key);
      let bytes = f === "jwk" ? jwkToBytes(exported) : new $Uint8Array(exported);
      // AES-KW (RFC 3394) wraps a multiple of 8 bytes: a JWK's JSON padded with spaces, as Node and Bun pad it (JSON.parse
      // takes the trailing whitespace back); a raw key is not padded
      // (the deliberate fault kw-jwk-no-pad, a control's: no padding)
      if (f === "jwk" && a.name === "AES-KW" && bytes.length % 8 !== 0 && !faults.has("kw-jwk-no-pad")) {
        const padded = new $Uint8Array(bytes.length + 8 - (bytes.length % 8)).fill(0x20);
        padded.set(bytes, 0);
        bytes = padded;
      }
      if (bytes.length > allocationLimit()) throw overBufferLimit();
      return cipherNow(true, a, wrappingKey, bytes, "wrapKey");
    });
  }
  unwrapKey(format: any, wrappedKey: any, unwrappingKey: any, unwrapAlgorithm: any, unwrappedKeyAlgorithm: any, extractable: any, keyUsages: any) {
    return run(() => {
      const f = keyFormat(format);
      const a = normalize(unwrapAlgorithm, "unwrapKey");
      const imp = normalize(unwrappedKeyAlgorithm, "importKey");
      const usages = checkUsages(keyUsages);
      const bytes = new $Uint8Array(cipherNow(false, a, unwrappingKey, cryptoBytes(wrappedKey, "unwrapKey"), "unwrapKey"));
      let data: any = bytes;
      if (f === "jwk") {
        try {
          data = JSON.parse(utf8Decode(bytes));
        } catch {
          throw domException("WrappedKey cannot be converted to a JSON object", "DataError");
        }
      }
      return importKeyNow(f, data, imp, !!extractable, usages);
    });
  }
  // getPublicKey (the Modern Algorithms draft's): a private key's public key, extractable, with the usages asked
  getPublicKey(key: any, keyUsages: any) {
    return run(() => {
      const s = keyOf(key);
      const usages = checkUsages(keyUsages);
      if (s.type !== "private") throw domException("key must be a private key", "InvalidAccessError");
      const name = s.algorithm.name;
      allowed(usages, usagesFor[name][1], name, "importKey");
      let m: any;
      if (akpNames.includes(name)) m = { seed: undefined, pub: s.material.pub };
      else {
        const jwk = nativeResult(native.exportKey(s.material, "jwk"));
        for (const k of ["d", "p", "q", "dp", "dq", "qi"]) delete jwk[k];
        [m] = nativeResult(native.importKey(nativeKind(name), s.algorithm.namedCurve || "", "jwk", jwk));
      }
      return newKey("public", true, s.algorithm, usages, m);
    });
  }
  // the KEM operations (the Modern Algorithms draft's; ML-KEM): encapsulateBits' result sharedKey first, encapsulateKey's
  // ciphertext first, as Node and Bun enumerate them
  encapsulateBits(algorithm: any, encapsulationKey: any) {
    return run(() => {
      const [sharedKey, ciphertext] = encapsulateNow(normalize(algorithm, "encapsulate"), encapsulationKey, "encapsulateBits");
      // (the deliberate fault kem-bits-order, a control's: the ciphertext enumerated first, as encapsulateKey's)
      if (faults.has("kem-bits-order")) return { ciphertext: ciphertext.slice().buffer, sharedKey: sharedKey.slice().buffer };
      return { sharedKey: sharedKey.slice().buffer, ciphertext: ciphertext.slice().buffer };
    });
  }
  encapsulateKey(algorithm: any, encapsulationKey: any, sharedKeyAlgorithm: any, extractable: any, keyUsages: any) {
    return run(() => {
      const a = normalize(algorithm, "encapsulate");
      const imp = normalize(sharedKeyAlgorithm, "importKey");
      const usages = checkUsages(keyUsages);
      const [sharedKey, ciphertext] = encapsulateNow(a, encapsulationKey, "encapsulateKey");
      return { ciphertext: ciphertext.slice().buffer, sharedKey: importKeyNow("raw-secret", sharedKey, imp, !!extractable, usages) };
    });
  }
  decapsulateBits(algorithm: any, decapsulationKey: any, ciphertext: any) {
    return run(() => decapsulateNow(normalize(algorithm, "decapsulate"), decapsulationKey, cryptoBytes(ciphertext, "decapsulateBits"), "decapsulateBits").slice().buffer);
  }
  decapsulateKey(algorithm: any, decapsulationKey: any, ciphertext: any, sharedKeyAlgorithm: any, extractable: any, keyUsages: any) {
    return run(() => {
      const a = normalize(algorithm, "decapsulate");
      const imp = normalize(sharedKeyAlgorithm, "importKey");
      const usages = checkUsages(keyUsages);
      const bits = decapsulateNow(a, decapsulationKey, cryptoBytes(ciphertext, "decapsulateKey"), "decapsulateKey");
      return importKeyNow("raw-secret", bits, imp, !!extractable, usages);
    });
  }
}
idlEnumerable(SubtleCrypto);

function encapsulateNow(a: any, key: any, usage: string): [Uint8Array, Uint8Array] {
  requireUsage(key, usage, a.name);
  const s = keyOf(key);
  if (s.type !== "public") throw domException("Key must be a public key", "InvalidAccessError");
  return nativeResult(native.mlkemEncapsulate(mlkemBits(a.name), s.material.pub));
}

function decapsulateNow(a: any, key: any, ct: Uint8Array, usage: string): Uint8Array {
  requireUsage(key, usage, a.name);
  const s = keyOf(key);
  if (s.type !== "private") throw domException("Key must be a private key", "InvalidAccessError");
  return nativeResult(native.mlkemDecapsulate(mlkemBits(a.name), s.material.seed, ct));
}
setToStringTag(SubtleCrypto, "SubtleCrypto");

const integerArrayTags = ["Int8Array", "Uint8Array", "Uint8ClampedArray", "Int16Array", "Uint16Array", "Int32Array", "Uint32Array", "BigInt64Array", "BigUint64Array"];

class Crypto {
  constructor() {
    if (!constructingCrypto) throw new $TypeError("Illegal constructor");
  }
  get subtle() {
    if (!(this instanceof Crypto)) illegal("Crypto");
    return subtle;
  }
  // [SameObject] and read-only, yet an assignment is ignored, not a TypeError (Bun's)
  set subtle(_v: any) {}
  getRandomValues(array: any) {
    if (!isTypedArray(array) || !integerArrayTags.includes($apply($taTag, array, []))) {
      throw domException("The data argument must be an integer-type TypedArray", "TypeMismatchError");
    }
    const n = $apply($taByteLength, array, []);
    // Bun does not enforce the 65536-byte quota (its test/js/node/test/parallel/test-webcrypto-random.js says so; fetch.test.ts and
    // fetch-compress.test.ts fill 600 KiB and 2 MiB buffers in one call)
    if (n > 65536 && !host.bun) throw domException("Failed to execute 'getRandomValues' on 'Crypto': The ArrayBufferView's byte length (" + n + ") exceeds the number of bytes of entropy available via this API (65536).", "QuotaExceededError");
    const b = native.random(n);
    new $Uint8Array($apply($taBuffer, array, []), $apply($taByteOffset, array, []), n).set(b);
    return array;
  }
  randomUUID() {
    return randomUUIDString();
  }
}
idlEnumerable(Crypto);
setToStringTag(Crypto, "Crypto");

constructingCrypto = true;
const subtle = new SubtleCrypto();
const crypto = new Crypto();
constructingCrypto = false;

exported("CryptoKey", CryptoKey);
exported("SubtleCrypto", SubtleCrypto);
exported("Crypto", Crypto);
exported("crypto", crypto);
// node:crypto's webcrypto and subtle (JS10.4 re-exports them): the same objects
exported("$subtle", subtle);
// JS11.4 CR: the CryptoKey seam: the Bun host's structuredClone (its prelude's) clones a CryptoKey as a new key with the same
// internal slots (HTML's serializable CryptoKey: type, extractable, algorithm, usages, material); node:crypto's
// KeyObject.toCryptoKey imports one synchronously, with SubtleCrypto.importKey's checks
exported("$cryptoKey", {
  // (the deliberate fault clone-key-plain, a control's: a CryptoKey cloned as a plain object, as before JS11.4 CR)
  has: (v: any) => isObject(v) && keySlot.has(v) && !faults.has("clone-key-plain"),
  clone: (v: any) => {
    const s = keyOf(v);
    return newKey(s.type, s.extractable, s.algorithm, s.usages, s.material);
  },
  importKey: (format: any, data: any, algorithm: any, extractable: any, usages: any) =>
    importKeyNow(keyFormat(format), data, normalize(algorithm, "importKey"), !!extractable, checkUsages(usages)),
});
// node:crypto's KeyObjects on the Bun host (JS11.4a): the asymmetric keys' natives, each call's value or its DOMException.
exported("$cryptoKeys", {
  generate: (kind: string, curve: string, bits: number, exp: Uint8Array) => nativeResult(native.generate(kind, curve, bits, exp)),
  importKey: (kind: string, curve: string, format: string, data: any) => nativeResult(native.importKey(kind, curve, format, data)),
  exportKey: (h: any, format: string) => nativeResult(native.exportKey(h, format)),
  keyInfo: (h: any) => native.keyInfo(h),
  sign: (name: string, h: any, hash: string, salt: number, data: Uint8Array) => nativeResult(native.sign(name, h, hash, salt, data)),
  verify: (name: string, h: any, hash: string, salt: number, sig: Uint8Array, data: Uint8Array) => nativeResult(native.verify(name, h, hash, salt, sig, data)),
  rsaOaep: (enc: boolean, h: any, hash: string, label: Uint8Array, data: Uint8Array) => nativeResult(native.rsaOaep(enc, h, hash, label, data)),
  derive: (priv: any, pub: any) => nativeResult(native.derive(priv, pub)),
  // JS11.4e: the derivations and Diffie-Hellman node:crypto asks beyond Web Cryptography (kdf.go)
  blake2b: (data: Uint8Array, len: number, key: Uint8Array) => native.blake2b(data, len, key),
  argon2: (type: number, pw: Uint8Array, salt: Uint8Array, secret: Uint8Array, ad: Uint8Array, p: number, m: number, t: number, len: number) =>
    native.argon2(type, pw, salt, secret, ad, p, m, t, len),
  scrypt: (pw: Uint8Array, salt: Uint8Array, n: number, r: number, p: number, len: number) => nativeResult(native.scrypt(pw, salt, n, r, p, len)),
  ecdhKeys: (curve: string, priv: Uint8Array) => nativeResult(native.ecdhKeys(curve, priv)),
  ecdhSecret: (curve: string, priv: Uint8Array, pub: Uint8Array) => nativeResult(native.ecdhSecret(curve, priv, pub)),
  ecPoint: (curve: string, pt: Uint8Array, form: string) => nativeResult(native.ecPoint(curve, pt, form)),
  modExp: (b: Uint8Array, e: Uint8Array, m: Uint8Array) => native.modExp(b, e, m),
  mlkemKeys: (bits: number, seed: Uint8Array) => nativeResult(native.mlkemKeys(bits, seed)),
  mlkemEncapsulate: (bits: number, ek: Uint8Array) => nativeResult(native.mlkemEncapsulate(bits, ek)),
  mlkemDecapsulate: (bits: number, seed: Uint8Array, ct: Uint8Array) => nativeResult(native.mlkemDecapsulate(bits, seed, ct)),
  // JS11.4o: ML-DSA (FIPS 204) over crypto/mldsa, a key its 32-byte seed and its public key
  mldsaKeys: (level: number, seed: Uint8Array) => nativeResult(native.mldsaKeys(level, seed)),
  mldsaSign: (level: number, seed: Uint8Array, data: Uint8Array, ctx: Uint8Array) => nativeResult(native.mldsaSign(level, seed, data, ctx)),
  mldsaVerify: (level: number, pub: Uint8Array, data: Uint8Array, sig: Uint8Array, ctx: Uint8Array) =>
    nativeResult(native.mldsaVerify(level, pub, data, sig, ctx)),
});
