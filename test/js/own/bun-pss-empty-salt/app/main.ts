// Queue 695: an RSA-PSS signature with an empty salt (WebCrypto's and node:crypto's saltLength 0) is Go's own (fips140/rsa,
// its private operation in constant time) through crypto/rsa's SaltLength that Arbace's overlay gives it. The signature
// is deterministic, verifies with saltLength 0 and with node's auto, not with another length, and is em^d mod n for
// EMSA-PSS-ENCODE's em (RFC 8017 §9.1.1, an empty salt) computed here from the JWK with BigInt.
import crypto from "node:crypto";

const subtle = globalThis.crypto.subtle;
const data = new TextEncoder().encode("queue 695: an empty salt");
const b64 = (s: string) => Buffer.from(s, "base64url");
const big = (b: Uint8Array) => BigInt("0x" + (Buffer.from(b).toString("hex") || "0"));
const modPow = (b: bigint, e: bigint, m: bigint) => {
  let r = 1n;
  b %= m;
  for (; e > 0n; e >>= 1n, b = (b * b) % m) if (e & 1n) r = (r * b) % m;
  return r;
};
const sha = async (name: string, ...parts: Uint8Array[]) => new Uint8Array(await subtle.digest(name, Buffer.concat(parts)));

// EMSA-PSS-ENCODE with an empty salt: M' = 8 zero bytes || mHash, H = Hash(M'), DB = PS || 0x01, EM = maskedDB || H || 0xbc
async function encode(hash: string, msg: Uint8Array, emBits: number) {
  const mHash = await sha(hash, msg);
  const hLen = mHash.length, emLen = Math.ceil(emBits / 8);
  const h = await sha(hash, new Uint8Array(8), mHash);
  const db = new Uint8Array(emLen - hLen - 1);
  db[db.length - 1] = 1;
  const mask = new Uint8Array(db.length);
  for (let c = 0, off = 0; off < mask.length; c++, off += hLen) {
    const ctr = new Uint8Array([c >>> 24, (c >>> 16) & 255, (c >>> 8) & 255, c & 255]);
    mask.set((await sha(hash, h, ctr)).subarray(0, Math.min(hLen, mask.length - off)), off);
  }
  for (let i = 0; i < db.length; i++) db[i] ^= mask[i];
  db[0] &= 255 >> (8 * emLen - emBits);
  return Buffer.concat([db, h, new Uint8Array([0xbc])]);
}

for (const [hash, bits] of [["SHA-256", 1024], ["SHA-384", 2048]] as const) {
  const kp = await subtle.generateKey(
    { name: "RSA-PSS", modulusLength: bits, publicExponent: new Uint8Array([1, 0, 1]), hash }, true, ["sign", "verify"]);
  const alg = { name: "RSA-PSS", saltLength: 0 };
  const s1 = new Uint8Array(await subtle.sign(alg, kp.privateKey, data));
  const s2 = new Uint8Array(await subtle.sign(alg, kp.privateKey, data));
  const jwk = await subtle.exportKey("jwk", kp.privateKey);
  const n = big(b64(jwk.n!)), d = big(b64(jwk.d!));
  const em = big(await encode(hash, data, bits - 1));
  console.log(hash, bits, "subtle:", "length", s1.length, "deterministic", Buffer.compare(s1, s2) === 0,
    "em^d", big(s1) === modPow(em, d, n),
    "verify 0", await subtle.verify(alg, kp.publicKey, s1, data),
    "verify 20", await subtle.verify({ name: "RSA-PSS", saltLength: 20 }, kp.publicKey, s1, data));

  const key = crypto.createPrivateKey({ key: jwk, format: "jwk" }), pub = crypto.createPublicKey(key);
  const nodeHash = hash.replace("-", "").toLowerCase();
  const opt = (k: crypto.KeyObject, saltLength: number) => ({ key: k, padding: crypto.constants.RSA_PKCS1_PSS_PADDING, saltLength });
  const n1 = crypto.sign(nodeHash, data, opt(key, 0));
  console.log(hash, bits, "node:", "same as subtle", Buffer.compare(n1, s1) === 0,
    "verify 0", crypto.verify(nodeHash, data, opt(pub, 0), n1),
    "verify auto", crypto.verify(nodeHash, data, opt(pub, crypto.constants.RSA_PSS_SALTLEN_AUTO), n1),
    "verify 32", crypto.verify(nodeHash, data, opt(pub, 32), n1));
}

// node:crypto alone, a 512-bit key (Bun's node:crypto signs with one; the driver's rsa1024min=0)
{
  const { privateKey, publicKey } = crypto.generateKeyPairSync("rsa", { modulusLength: 512 });
  const opt = (k: crypto.KeyObject, saltLength: number) => ({ key: k, padding: crypto.constants.RSA_PKCS1_PSS_PADDING, saltLength });
  const s1 = crypto.sign("sha256", data, opt(privateKey, 0)), s2 = crypto.sign("sha256", data, opt(privateKey, 0));
  const jwk = privateKey.export({ format: "jwk" });
  const em = big(await encode("SHA-256", data, 511));
  console.log("SHA-256 512 node:", "length", s1.length, "deterministic", Buffer.compare(s1, s2) === 0,
    "em^d", big(s1) === modPow(em, big(b64(jwk.d!)), big(b64(jwk.n!))),
    "verify 0", crypto.verify("sha256", data, opt(publicKey, 0), s1),
    "verify 20", crypto.verify("sha256", data, opt(publicKey, 20), s1));
}
