// Web Cryptography and node:crypto beside Bun's web-crypto.test.ts (JS11.4 CR). RSA-PSS's salt lengths: 0 is an empty salt
// (RFC 8017 §9.1; W3C Web Cryptography's RsaPssParams), so its signature is deterministic and a signature made with another salt
// does not verify under it; a length beyond an int or beyond the key is refused, not allocated.
import nodeCrypto from "node:crypto";

const subtle = crypto.subtle;
const data = new TextEncoder().encode("hello");
const outcome = (p: Promise<any>) =>
  p.then(
    (v) => (typeof v === "boolean" ? String(v) : "signed"),
    (e) => "rejected " + e.name,
  );

const { privateKey, publicKey } = await subtle.generateKey(
  { name: "RSA-PSS", modulusLength: 1024, publicExponent: new Uint8Array([1, 0, 1]), hash: "SHA-256" },
  true,
  ["sign", "verify"],
);
const pss = (saltLength: number) => ({ name: "RSA-PSS", saltLength });
const sig0 = await subtle.sign(pss(0), privateKey, data);
const sig0b = await subtle.sign(pss(0), privateKey, data);
const sig32 = await subtle.sign(pss(32), privateKey, data);
const same = (a: ArrayBuffer, b: ArrayBuffer) => Buffer.from(a).equals(Buffer.from(b));
console.log("pss salt 0 deterministic", same(sig0, sig0b), "salt 32 random", !same(sig32, await subtle.sign(pss(32), privateKey, data)));
console.log("pss verify salt 0 sig 0", await subtle.verify(pss(0), publicKey, sig0, data));
console.log("pss verify salt 0 sig 32", await subtle.verify(pss(0), publicKey, sig32, data));
console.log("pss verify salt 32 sig 0", await subtle.verify(pss(32), publicKey, sig0, data));
console.log("pss verify salt 32 sig 32", await subtle.verify(pss(32), publicKey, sig32, data));
console.log("pss verify salt 0 other data", await subtle.verify(pss(0), publicKey, sig0, new TextEncoder().encode("hellp")));
const flipped = new Uint8Array(sig0).slice();
flipped[flipped.length - 1] ^= 1;
console.log("pss verify salt 0 flipped", await subtle.verify(pss(0), publicKey, flipped, data));
for (const n of [2 ** 32 - 1, 2 ** 32 - 2, 2 ** 31, 2 ** 31 - 1, 95, 94]) console.log("pss sign salt", n, await outcome(subtle.sign(pss(n), privateKey, data)));
for (const n of [2 ** 32 - 1, 2 ** 31, 95, 20]) console.log("pss verify salt", n, await outcome(subtle.verify(pss(n), publicKey, sig32, data)));

// node:crypto over the same keys: saltLength 0 is an empty salt there too, RSA_PSS_SALTLEN_AUTO any salt
const priv = nodeCrypto.createPrivateKey({ key: Buffer.from(await subtle.exportKey("pkcs8", privateKey)), format: "der", type: "pkcs8" });
const pub = nodeCrypto.createPublicKey({ key: Buffer.from(await subtle.exportKey("spki", publicKey)), format: "der", type: "spki" });
const opts = (key: any, saltLength?: number) => ({ key, padding: nodeCrypto.constants.RSA_PKCS1_PSS_PADDING, saltLength });
const nsig0 = nodeCrypto.sign("sha256", data, opts(priv, 0));
console.log("node salt 0 equals web's", Buffer.from(sig0).equals(nsig0));
console.log("node verify salt 0 sig 0", nodeCrypto.verify("sha256", data, opts(pub, 0), nsig0));
console.log("node verify salt 0 sig 32", nodeCrypto.verify("sha256", data, opts(pub, 0), Buffer.from(sig32)));
console.log("node verify auto sig 0", nodeCrypto.verify("sha256", data, opts(pub, nodeCrypto.constants.RSA_PSS_SALTLEN_AUTO), nsig0));
console.log("node verify auto sig 32", nodeCrypto.verify("sha256", data, opts(pub, nodeCrypto.constants.RSA_PSS_SALTLEN_AUTO), Buffer.from(sig32)));
console.log("node verify default sig 32", nodeCrypto.verify("sha256", data, opts(pub), Buffer.from(sig32)));
console.log("node verify digest sig 32", nodeCrypto.verify("sha256", data, opts(pub, nodeCrypto.constants.RSA_PSS_SALTLEN_DIGEST), Buffer.from(sig32)));

// ML-DSA and ML-KEM in SubtleCrypto (the Modern Algorithms draft's, Bun's AKP keys): generateKey, sign and verify under a
// context, the formats spki, pkcs8, raw-public, raw-seed and jwk round-tripped, getPublicKey, the KEM operations
const u8 = (b: ArrayBuffer) => new Uint8Array(b);
const eq = (a: ArrayBuffer, b: ArrayBuffer) => Buffer.from(a).equals(Buffer.from(b));
const why = (p: Promise<any>) => p.then(() => "resolved", (e) => e.name + ": " + e.message);
const dsa = (await subtle.generateKey("ML-DSA-65", true, ["sign", "verify"])) as CryptoKeyPair;
console.log("ml-dsa", dsa.publicKey.type, dsa.publicKey.usages, dsa.privateKey.type, dsa.privateKey.usages, JSON.stringify(dsa.privateKey.algorithm));
const ctx = new TextEncoder().encode("ctx");
const dsig = await subtle.sign({ name: "ML-DSA-65", context: ctx }, dsa.privateKey, data);
console.log("ml-dsa signature bytes", dsig.byteLength,
  "verify", await subtle.verify({ name: "ML-DSA-65", context: ctx }, dsa.publicKey, dsig, data),
  "other context", await subtle.verify({ name: "ML-DSA-65" }, dsa.publicKey, dsig, data));
for (const f of ["spki", "raw-public", "jwk"]) {
  const x = await subtle.exportKey(f, dsa.publicKey);
  const back = await subtle.importKey(f, x, "ML-DSA-65", true, ["verify"]);
  console.log("ml-dsa public", f, eq(await subtle.exportKey("spki", back), await subtle.exportKey("spki", dsa.publicKey)), await subtle.verify({ name: "ML-DSA-65", context: ctx }, back, dsig, data));
}
for (const f of ["pkcs8", "raw-seed", "jwk"]) {
  const x = await subtle.exportKey(f, dsa.privateKey);
  const back = await subtle.importKey(f, x, "ML-DSA-65", true, ["sign"]);
  console.log("ml-dsa private", f, eq(await subtle.exportKey("pkcs8", back), await subtle.exportKey("pkcs8", dsa.privateKey)));
}
const spki = u8(await subtle.exportKey("spki", dsa.publicKey));
console.log("ml-dsa spki head", Buffer.from(spki.subarray(0, 22)).toString("hex"), "seed bytes", (await subtle.exportKey("raw-seed", dsa.privateKey)).byteLength);
console.log("ml-dsa as ml-kem", await why(subtle.importKey("spki", spki, "ML-KEM-768", true, ["encapsulateBits"])));
console.log("ml-dsa getPublicKey", eq(await subtle.exportKey("spki", await subtle.getPublicKey(dsa.privateKey, ["verify"])), spki));
const kem = (await subtle.generateKey("ML-KEM-768", true, ["encapsulateBits", "decapsulateBits", "encapsulateKey", "decapsulateKey"])) as CryptoKeyPair;
console.log("ml-kem", kem.publicKey.usages, kem.privateKey.usages);
const enc = await subtle.encapsulateBits({ name: "ML-KEM-768" }, kem.publicKey);
console.log("ml-kem bits", Object.keys(enc), enc.sharedKey.byteLength, enc.ciphertext.byteLength,
  eq(await subtle.decapsulateBits({ name: "ML-KEM-768" }, kem.privateKey, enc.ciphertext), enc.sharedKey));
const encKey = await subtle.encapsulateKey({ name: "ML-KEM-768" }, kem.publicKey, "HKDF", false, ["deriveBits"]);
const decKey = await subtle.decapsulateKey({ name: "ML-KEM-768" }, kem.privateKey, encKey.ciphertext, "HKDF", false, ["deriveBits"]);
const hk = { name: "HKDF", hash: "SHA-256", salt: new Uint8Array(0), info: new Uint8Array(0) };
console.log("ml-kem key", Object.keys(encKey), eq(await subtle.deriveBits(hk, encKey.sharedKey, 128), await subtle.deriveBits(hk, decKey, 128)));
console.log("ml-kem public decapsulates", await why(subtle.decapsulateBits({ name: "ML-KEM-768" }, kem.publicKey, enc.ciphertext)));

// structuredClone of CryptoKeys: a new key with the same slots, usable
const chacha = await subtle.importKey("raw-secret", new Uint8Array(32).fill(7), "ChaCha20-Poly1305", false, ["encrypt", "decrypt"]);
const cc = structuredClone(chacha);
const iv = new Uint8Array(12);
const ct = await subtle.encrypt({ name: "ChaCha20-Poly1305", iv }, cc, new Uint8Array([1, 2, 3]));
console.log("clone chacha", cc !== chacha, cc.type, cc.extractable, JSON.stringify(cc.algorithm), cc.usages, Array.from(u8(await subtle.decrypt({ name: "ChaCha20-Poly1305", iv }, chacha, ct))));
const dc = structuredClone(dsa);
console.log("clone ml-dsa pair", await subtle.verify({ name: "ML-DSA-65", context: ctx }, dc.publicKey, await subtle.sign({ name: "ML-DSA-65", context: ctx }, dc.privateKey, data), data));
console.log("clone in a map", structuredClone(new Map([["k", chacha]])).get("k").algorithm.name);

// AES-KW wraps a JWK padded with spaces to a multiple of 8 bytes; a raw key is not padded
const kw = await subtle.importKey("raw", new Uint8Array(32).fill(3), "AES-KW", false, ["wrapKey", "unwrapKey"]);
const hmac = await subtle.importKey("raw", new Uint8Array(32).fill(5), { name: "HMAC", hash: "SHA-384" }, true, ["sign"]);
const wrapped = await subtle.wrapKey("jwk", hmac, kw, "AES-KW");
const unwrapped = await subtle.unwrapKey("jwk", wrapped, kw, "AES-KW", { name: "HMAC", hash: "SHA-384" }, true, ["sign"]);
console.log("kw jwk", wrapped.byteLength, (await subtle.exportKey("jwk", unwrapped)).k);
const short = await subtle.importKey("raw", new Uint8Array(7), { name: "HMAC", hash: "SHA-256" }, true, ["sign"]);
console.log("kw raw 7 bytes", await why(subtle.wrapKey("raw", short, kw, "AES-KW")));

// the KDFs' keys have no length: deriveKey into HKDF takes the whole ECDH secret
const e1 = (await subtle.generateKey({ name: "ECDH", namedCurve: "P-256" }, true, ["deriveBits", "deriveKey"])) as CryptoKeyPair;
const e2 = (await subtle.generateKey({ name: "ECDH", namedCurve: "P-256" }, true, ["deriveBits"])) as CryptoKeyPair;
const viaKey = await subtle.deriveKey({ name: "ECDH", public: e2.publicKey }, e1.privateKey, { name: "HKDF" }, false, ["deriveBits"]);
const whole = await subtle.importKey("raw", await subtle.deriveBits({ name: "ECDH", public: e2.publicKey }, e1.privateKey), "HKDF", false, ["deriveBits"]);
console.log("hkdf from ecdh", eq(await subtle.deriveBits(hk, viaKey, 256), await subtle.deriveBits(hk, whole, 256)));

// Bun's (Node's) refusals
const rsa = (await subtle.generateKey({ name: "RSA-PSS", modulusLength: 1024, publicExponent: new Uint8Array([1, 0, 1]), hash: "SHA-256" }, true, ["sign", "verify"])) as CryptoKeyPair;
const ed = (await subtle.generateKey("Ed25519", true, ["sign", "verify"])) as CryptoKeyPair;
const x = (await subtle.generateKey("X25519", true, ["deriveBits"])) as CryptoKeyPair;
const k32 = Buffer.alloc(32, 1).toString("base64url");
const refusals: [string, () => Promise<any>][] = [
  ["bogus digest", () => subtle.digest("bogus", data)],
  ["bogus nested hash", () => subtle.importKey("raw", new Uint8Array(16), { name: "HMAC", hash: "bogus" }, false, ["sign"])],
  ["rsaes", () => subtle.generateKey({ name: "RSAES-PKCS1-v1_5", modulusLength: 1024, publicExponent: new Uint8Array([1, 0, 1]) }, true, ["encrypt"])],
  ["aes usage", () => subtle.generateKey({ name: "AES-CBC", length: 128 }, true, ["sign"])],
  ["rsa generate usage", () => subtle.generateKey({ name: "RSA-OAEP", modulusLength: 1024, publicExponent: new Uint8Array([1, 0, 1]), hash: "SHA-1" }, true, ["encapsulateKey"])],
  ["rsa import usage", async () => subtle.importKey("spki", await subtle.exportKey("spki", rsa.publicKey), { name: "RSA-PSS", hash: "SHA-256" }, true, ["encrypt"])],
  ["rsa raw-public", () => subtle.importKey("raw-public", new Uint8Array(32), { name: "RSA-OAEP", hash: "SHA-256" }, false, [])],
  ["ed spki as x25519", async () => subtle.importKey("spki", await subtle.exportKey("spki", ed.publicKey), "X25519", true, [])],
  ["ed pkcs8 as ecdsa", async () => subtle.importKey("pkcs8", await subtle.exportKey("pkcs8", ed.privateKey), { name: "ECDSA", namedCurve: "P-256" }, true, ["sign"])],
  ["x25519 with ecdh public", () => subtle.deriveBits({ name: "X25519", public: e2.publicKey }, x.privateKey, 256)],
  ["import empty usages", () => subtle.importKey("raw", new Uint8Array(16), "AES-GCM", false, [])],
  ["jwk use", () => subtle.importKey("jwk", { kty: "oct", k: k32, use: "enc", key_ops: ["sign", "sign"] }, { name: "HMAC", hash: "SHA-256" }, true, ["sign"])],
  ["jwk duplicate key_ops", () => subtle.importKey("jwk", { kty: "oct", k: k32, key_ops: ["verify", "verify"] }, { name: "HMAC", hash: "SHA-256" }, true, ["sign"])],
  ["jwk key_ops", () => subtle.importKey("jwk", { kty: "oct", k: k32, key_ops: ["verify"] }, { name: "HMAC", hash: "SHA-256" }, true, ["sign"])],
  ["jwk ext", () => subtle.importKey("jwk", { kty: "oct", k: k32, ext: false }, { name: "HMAC", hash: "SHA-256" }, true, ["sign"])],
  ["jwk zero-length k", () => subtle.importKey("jwk", { kty: "oct", k: "!!!" }, { name: "HMAC", hash: "SHA-256" }, true, ["sign"])],
  ["chacha iv", () => subtle.encrypt({ name: "ChaCha20-Poly1305", iv: new Uint8Array(16) }, chacha, data)],
  ["unwrap not json", async () => {
    const notJson = await subtle.importKey("raw", new TextEncoder().encode("definitely-not-a"), { name: "HMAC", hash: "SHA-256" }, true, ["sign"]);
    return subtle.unwrapKey("jwk", await subtle.wrapKey("raw", notJson, kw, "AES-KW"), kw, "AES-KW", { name: "HMAC", hash: "SHA-256" }, true, ["sign"]);
  }],
];
for (const [what, f] of refusals) console.log("refused", what, await why(f()));
const coded = async (f: () => Promise<any>) => f().then(() => "resolved", (e) => e.constructor.name + " " + e.code);
console.log("raw of a plain object", await coded(() => subtle.importKey("raw", {} as any, "AES-GCM", true, ["encrypt"])));
console.log("bogus format", await coded(() => subtle.importKey("bogus" as any, new Uint8Array(16), "AES-GCM", true, ["encrypt"])));
const jwkEd = await subtle.exportKey("jwk", ed.privateKey);
const seed = Buffer.from(jwkEd.d!, "base64url"), pubEd = Buffer.from(jwkEd.x!, "base64url");
console.log("ed25519 d seed and public", await why(subtle.importKey("jwk", { ...jwkEd, d: Buffer.concat([seed, pubEd]).toString("base64url") }, "Ed25519", true, ["sign"])),
  "seed and zeros", await why(subtle.importKey("jwk", { ...jwkEd, d: Buffer.concat([seed, Buffer.alloc(32)]).toString("base64url") }, "Ed25519", true, ["sign"])));
for (const v of [new Float32Array(2), new DataView(new ArrayBuffer(2)), new Uint16Array(2)]) {
  let r = "accepted";
  try { crypto.getRandomValues(v as any); } catch (e: any) { r = e.name + ": " + e.message; }
  console.log("getRandomValues", Object.prototype.toString.call(v), r);
}

// node:crypto's KeyObject.toCryptoKey: through SubtleCrypto's import; AES-CFB refused as Node refuses it
const sk = nodeCrypto.createSecretKey(Buffer.alloc(16, 9));
const ck = sk.toCryptoKey({ name: "AES-GCM" }, true, ["encrypt"]) as CryptoKey;
console.log("toCryptoKey secret", ck.type, JSON.stringify(ck.algorithm), Buffer.from(await subtle.exportKey("raw", ck)).toString("hex"));
const pk = (pub as any).toCryptoKey({ name: "RSA-PSS", hash: "SHA-256" }, true, ["verify"]) as CryptoKey;
console.log("toCryptoKey public", pk.type, await subtle.verify(pss(0), pk, sig0, data));
for (const alg of ["AES-CFB", "AES-CFB-8", "bogus"]) {
  try {
    sk.toCryptoKey(alg, true, ["encrypt"]);
    console.log("toCryptoKey", alg, "accepted");
  } catch (e: any) {
    console.log("toCryptoKey", alg, e instanceof DOMException, e.name, e.message);
  }
}
