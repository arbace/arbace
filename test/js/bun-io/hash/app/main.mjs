// Bun.hash's algorithms, Bun.CryptoHasher, Bun's named hashers and Bun.sha against published vectors (JS10.5)
const s = "hello world";
const h = Bun.hash;
console.log("wyhash", h(s), h.wyhash(s, 0), h("some data here"), h("some data here", 1234));
console.log("seeds", h.wyhash(s, 2n ** 40n + 7n), h.xxHash64(s, 2n ** 33n), h.xxHash64(s, -1), h.xxHash64(s, 2 ** 70), h.crc32(s, 5));
console.log("32", h.adler32(s), h.crc32(s), h.cityHash32(s), h.xxHash32(s), h.murmur32v2(s), h.murmur32v3(s));
console.log("64", h.cityHash64(s), h.xxHash64(s), h.xxHash3(s), h.murmur64v2(s), h.rapidhash(s));
console.log("inputs", h.crc32(new TextEncoder().encode(s)), h.crc32(new TextEncoder().encode(s).buffer), h.crc32(new Blob([s])));
console.log("xxh3 lengths", [0, 1, 3, 4, 8, 9, 16, 17, 128, 129, 240, 241, 1024].map(n => h.xxHash3("a".repeat(n))).join(" "));
try { h(undefined); } catch (e) { console.log("refused", e.name, e.code, e.message); }
for (const a of ["md4", "md5", "sha1", "sha224", "sha256", "sha384", "sha512", "sha512-224", "sha512-256", "sha3-256", "ripemd160", "blake2b256", "blake2b512", "blake2s256", "shake128"]) {
  console.log(a, new Bun.CryptoHasher(a).update("abc").digest("hex"));
}
const hm = new Bun.CryptoHasher("sha256", "key");
hm.update("The quick brown fox ").update("jumps over the lazy dog");
console.log("hmac", hm.copy().digest("hex"), hm.digest("base64"));
try { hm.update("x"); } catch (e) { console.log("consumed", e.message); }
console.log("named", Bun.SHA1.hash("abc", "hex"), Bun.MD5.hash("", "hex"), Bun.SHA256.byteLength, new Bun.SHA512_256().update("abc").digest("hex"));
const out = new Uint8Array(32);
console.log("sha", Bun.sha("abc", "hex"), Bun.sha("abc", out) === out, Buffer.from(out).toString("base64"));
console.log("algorithms", Bun.CryptoHasher.algorithms.length, Bun.CryptoHasher.hash("sha1", "abc", "hex"));
try { new Bun.CryptoHasher("nope"); } catch (e) { console.log("refused", e.code, e.message); }
