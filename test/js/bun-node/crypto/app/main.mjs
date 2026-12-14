// node:crypto (doc/js/SPEC.md §17.2's JS10.4): hashes, HMAC, PBKDF2, HKDF, AES's modes, random values; webcrypto and
// subtle the realm's Web Crypto API (JS10.6's: the same objects as globalThis.crypto and its subtle). The known answers are
// the standards' test vectors.
import crypto from "node:crypto";
console.log(crypto.createHash("sha256").update("abc").digest("hex"));
console.log(crypto.createHash("md5").update("a").update("bc").digest("base64"), crypto.hash("sha1", "abc"), crypto.createHash("SHA512").update("").digest("hex").slice(0, 16));
console.log(crypto.createHash("sha3-256").update("abc").digest("hex"), crypto.createHash("shake128", { outputLength: 8 }).update("").digest("hex"));
const h = crypto.createHash("sha256").update("ab"); const h2 = h.copy(); h2.update("c"); console.log(h.digest("hex").slice(0, 8), h2.digest("hex").slice(0, 8));
console.log(crypto.createHmac("sha256", "key").update("The quick brown fox jumps over the lazy dog").digest("hex"));
console.log(crypto.pbkdf2Sync("password", "salt", 1, 20, "sha1").toString("hex"), Buffer.from(crypto.hkdfSync("sha256", "key", "salt", "info", 16)).toString("hex"));
const key = Buffer.from("000102030405060708090a0b0c0d0e0f", "hex"), iv = Buffer.alloc(16, 7);
for (const mode of ["aes-128-cbc", "aes-128-ecb", "aes-128-ctr", "aes-128-cfb", "aes-128-ofb"]) {
  const c = crypto.createCipheriv(mode, key, mode.endsWith("ecb") ? null : iv);
  const enc = Buffer.concat([c.update("hello world, this is aes", "utf8"), c.final()]);
  const d = crypto.createDecipheriv(mode, key, mode.endsWith("ecb") ? null : iv);
  console.log(mode, enc.length, d.update(enc, undefined, "utf8") + d.final("utf8"));
}
const k256 = Buffer.alloc(32, 1);
const c = crypto.createCipheriv("aes-256-cbc", k256, iv); c.setAutoPadding(false);
console.log(Buffer.concat([c.update(Buffer.alloc(16)), c.final()]).length);
try { const c2 = crypto.createCipheriv("aes-256-cbc", k256, iv); c2.setAutoPadding(false); c2.update("x"); c2.final() } catch (e) { console.log(e.message) }
const gk = Buffer.alloc(16), giv = Buffer.alloc(12);
const g = crypto.createCipheriv("aes-128-gcm", gk, giv);
const ge = Buffer.concat([g.update(Buffer.alloc(16)), g.final()]); const tag = g.getAuthTag();
console.log(ge.toString("hex"), tag.toString("hex"));
const gd = crypto.createDecipheriv("aes-128-gcm", gk, giv); gd.setAuthTag(tag);
console.log(gd.update(ge).toString("hex"), gd.final().length);
try { const b = crypto.createDecipheriv("aes-128-gcm", gk, giv); b.setAuthTag(Buffer.alloc(16)); b.update(ge); b.final() } catch (e) { console.log(e.message) }
for (const f of [() => crypto.createHash("nope"), () => crypto.createCipheriv("aes-128-cbc", Buffer.alloc(5), iv), () => crypto.createCipheriv("des-cbc", key, iv)]) {
  try { f(); console.log("no error") } catch (e) { console.log(e.code, e.message) }
}
console.log("subtle:", Object.prototype.toString.call(crypto.subtle), crypto.subtle === globalThis.crypto.subtle);
console.log("webcrypto:", crypto.webcrypto === globalThis.crypto, crypto.webcrypto.subtle === crypto.subtle, typeof crypto.webcrypto.getRandomValues, typeof crypto.webcrypto.randomUUID);
try { crypto.createCipher("aes-128-cbc", "pw"); console.log("no error") } catch (e) { console.log(e.code, e.message) }
console.log(crypto.randomBytes(8).length, /^[0-9a-f]{8}-[0-9a-f]{4}-4[0-9a-f]{3}-[89ab][0-9a-f]{3}-[0-9a-f]{12}$/.test(crypto.randomUUID()), crypto.timingSafeEqual(Buffer.from("a"), Buffer.from("a")));
const ri = crypto.randomInt(10, 12); console.log(ri === 10 || ri === 11, crypto.getRandomValues(new Uint32Array(4)).length, crypto.getHashes().includes("sha256"), crypto.getCiphers().includes("aes-256-gcm"));
crypto.randomBytes(4, (err, b) => console.log("callback:", err, b.length));
// JS10.13: the digest names as Bun takes them: SHAKE's hyphened spellings, RIPEMD-160 and BLAKE2 (Bun.CryptoHasher's), MD5-SHA1,
// the RSA- forms of SHA-2, and the WithRSAEncryption forms refused as Bun refuses them.
for (const name of ["shake-128", "rmd160", "BLAKE2s256", "RSA-SHA256", "sha256WithRSAEncryption"]) {
  try { console.log("digest", name, crypto.createHash(name).update("").digest("hex")); } catch (e) { console.log("digest", name, e.message); }
}
console.log("md5-sha1", crypto.hash("md5-sha1", "abc", "buffer").length, crypto.hash("md5-sha1", "abc").startsWith(crypto.hash("md5", "abc")));
