// Arbace's own case of the WHATWG classes (doc/js/SPEC.md §17.2's JS10.6): each check prints "ok NAME" when the value is the
// standard's, else "FAIL NAME: got ... want ..."; want.out is every line ok.
const eq = (name, got, want) => {
  const g = JSON.stringify(got), w = JSON.stringify(want);
  console.log(g === w ? "ok " + name : "FAIL " + name + ": got " + g + " want " + w);
};
const throws = (name, f, want) => {
  try { f(); console.log("FAIL " + name + ": no exception"); } catch (e) { eq(name, e.name, want); }
};
const rejects = async (name, p, want) => {
  try { await p; console.log("FAIL " + name + ": no rejection"); } catch (e) { eq(name, e.name, want); }
};

// Web Cryptography: crypto.getRandomValues and randomUUID; SubtleCrypto against the RFCs' and FIPS' published vectors (SHA,
// HMAC RFC 4231, PBKDF2 RFC 6070, HKDF RFC 5869, AES-KW RFC 3394, Ed25519 RFC 8032), and round trips where the output is
// random (AES-GCM, AES-CBC, AES-CTR, ECDSA, ECDH, X25519, RSA-OAEP, RSASSA-PKCS1-v1_5, RSA-PSS), the key formats, wrapKey
// and unwrapKey, and the standard's errors
const hex = (b) => [...new Uint8Array(b)].map((x) => x.toString(16).padStart(2, "0")).join("");
const unhex = (s) => new Uint8Array(s.match(/../g).map((x) => parseInt(x, 16)));
const b64u = (b) => btoa(String.fromCharCode(...b)).replace(/\+/g, "-").replace(/\//g, "_").replace(/=+$/, "");
const te = new TextEncoder();
const s = crypto.subtle;
(async () => {
  const a = crypto.getRandomValues(new Uint32Array(4));
  eq("getRandomValues", [a.length, a instanceof Uint32Array], [4, true]);
  throws("getRandomValues float", () => crypto.getRandomValues(new Float64Array(1)), "TypeMismatchError");
  // the standard's quota of 65536 bytes; Bun does not enforce it (its test-webcrypto-random.js says so), so on its host a longer one is filled
  if (typeof Bun === "undefined") throws("getRandomValues quota", () => crypto.getRandomValues(new Uint8Array(65537)), "QuotaExceededError");
  else eq("getRandomValues quota", crypto.getRandomValues(new Uint8Array(65537)).length, 65537);
  eq("randomUUID", /^[0-9a-f]{8}-[0-9a-f]{4}-4[0-9a-f]{3}-[89ab][0-9a-f]{3}-[0-9a-f]{12}$/.test(crypto.randomUUID()), true);
  throws("no constructor", () => new CryptoKey(), "TypeError");
  eq("objects", [Object.prototype.toString.call(crypto), Object.prototype.toString.call(s), crypto.subtle === s], ["[object Crypto]", "[object SubtleCrypto]", true]);

  eq("SHA-1", hex(await s.digest("SHA-1", te.encode("abc"))), "a9993e364706816aba3e25717850c26c9cd0d89d");
  eq("SHA-256", hex(await s.digest({ name: "sha-256" }, te.encode("abc"))), "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
  eq("SHA-384 length", (await s.digest("SHA-384", new Uint8Array())).byteLength, 48);
  eq("SHA-512", hex(await s.digest("SHA-512", te.encode("abc"))).slice(0, 32), "ddaf35a193617abacc417349ae204131");
  await rejects("unknown digest", s.digest("MD5", new Uint8Array()), "NotSupportedError");

  const hk = await s.importKey("raw", unhex("0b".repeat(20)), { name: "HMAC", hash: "SHA-256" }, true, ["sign", "verify"]);
  const mac = await s.sign("HMAC", hk, te.encode("Hi There"));
  eq("HMAC RFC 4231 case 1", hex(mac), "b0344c61d8db38535ca8afceaf0bf12b881dc200c9833da726e9376c2e32cff7");
  eq("HMAC verify", [await s.verify("HMAC", hk, mac, te.encode("Hi There")), await s.verify("HMAC", hk, mac, te.encode("Hi"))], [true, false]);
  eq("HMAC key", [hk.type, hk.extractable, hk.algorithm, hk.usages], ["secret", true, { name: "HMAC", length: 160, hash: { name: "SHA-256" } }, ["sign", "verify"]]);
  eq("HMAC jwk", await s.exportKey("jwk", hk), { kty: "oct", k: b64u(unhex("0b".repeat(20))), alg: "HS256", key_ops: ["sign", "verify"], ext: true });
  const hg = await s.generateKey({ name: "HMAC", hash: "SHA-512" }, false, ["sign"]);
  eq("HMAC generated length", hg.algorithm.length, 1024);
  await rejects("not extractable", s.exportKey("raw", hg), "InvalidAccessError");

  const pb = await s.importKey("raw", te.encode("password"), "PBKDF2", false, ["deriveBits"]);
  eq("PBKDF2 RFC 6070", hex(await s.deriveBits({ name: "PBKDF2", salt: te.encode("salt"), iterations: 4096, hash: "SHA-1" }, pb, 160)), "4b007901b765489abead49d926f721d065a429c1");
  const ikm = await s.importKey("raw", unhex("0b".repeat(22)), "HKDF", false, ["deriveBits"]);
  eq("HKDF RFC 5869 case 1", hex(await s.deriveBits({ name: "HKDF", hash: "SHA-256", salt: unhex("000102030405060708090a0b0c"), info: unhex("f0f1f2f3f4f5f6f7f8f9") }, ikm, 336)),
    "3cb25f25faacd57a90434f64d0362f2a2d2d0a90cf1a5a4c5db02d56ecc4c5bf34007208d5b887185865");
  await rejects("PBKDF2 extractable", s.importKey("raw", te.encode("p"), "PBKDF2", true, ["deriveBits"]), "SyntaxError");

  const kek = await s.importKey("raw", unhex("000102030405060708090a0b0c0d0e0f"), "AES-KW", false, ["wrapKey", "unwrapKey"]);
  const inner = await s.importKey("raw", unhex("00112233445566778899aabbccddeeff"), "AES-CBC", true, ["encrypt", "decrypt"]);
  const wrapped = await s.wrapKey("raw", inner, kek, "AES-KW");
  eq("AES-KW RFC 3394 4.1", hex(wrapped), "1fa68b0a8112b447aef34bd8fb5a7b829d3e862371d2cfe5");
  const unwrapped = await s.unwrapKey("raw", wrapped, kek, "AES-KW", "AES-CBC", true, ["decrypt"]);
  eq("unwrapKey", [hex(await s.exportKey("raw", unwrapped)), unwrapped.usages], ["00112233445566778899aabbccddeeff", ["decrypt"]]);
  const bad = new Uint8Array(wrapped);
  bad[0] ^= 1;
  await rejects("unwrap integrity", s.unwrapKey("raw", bad, kek, "AES-KW", "AES-CBC", true, ["decrypt"]), "OperationError");

  const gcm = await s.generateKey({ name: "AES-GCM", length: 256 }, true, ["encrypt", "decrypt", "wrapKey", "unwrapKey"]);
  const iv = new Uint8Array(12);
  const ct = await s.encrypt({ name: "AES-GCM", iv, additionalData: te.encode("ad") }, gcm, te.encode("secret"));
  eq("AES-GCM", [ct.byteLength, new TextDecoder().decode(await s.decrypt({ name: "AES-GCM", iv, additionalData: te.encode("ad") }, gcm, ct))], [22, "secret"]);
  await rejects("AES-GCM tag", s.decrypt({ name: "AES-GCM", iv }, gcm, ct), "OperationError");
  const ct96 = await s.encrypt({ name: "AES-GCM", iv, tagLength: 96 }, gcm, te.encode("x"));
  eq("AES-GCM tagLength", ct96.byteLength, 13);
  const cbc = await s.generateKey({ name: "AES-CBC", length: 128 }, true, ["encrypt", "decrypt"]);
  const cbcCt = await s.encrypt({ name: "AES-CBC", iv: new Uint8Array(16) }, cbc, te.encode("sixteen bytes!!!"));
  eq("AES-CBC padding", [cbcCt.byteLength, new TextDecoder().decode(await s.decrypt({ name: "AES-CBC", iv: new Uint8Array(16) }, cbc, cbcCt))], [32, "sixteen bytes!!!"]);
  const ctr = await s.importKey("jwk", await s.exportKey("jwk", cbc).then((j) => ({ ...j, alg: "A128CTR", key_ops: ["encrypt", "decrypt"] })), "AES-CTR", false, ["encrypt", "decrypt"]);
  const ctrCt = await s.encrypt({ name: "AES-CTR", counter: new Uint8Array(16), length: 64 }, ctr, te.encode("abc"));
  eq("AES-CTR", [ctrCt.byteLength, new TextDecoder().decode(await s.decrypt({ name: "AES-CTR", counter: new Uint8Array(16), length: 64 }, ctr, ctrCt))], [3, "abc"]);
  await rejects("AES key length", s.importKey("raw", new Uint8Array(15), "AES-GCM", true, ["encrypt"]), "DataError");
  await rejects("bad usage", s.importKey("raw", new Uint8Array(16), "AES-GCM", true, ["sign"]), "SyntaxError");
  await rejects("empty usages", s.importKey("raw", new Uint8Array(16), "AES-GCM", true, []), "SyntaxError");
  await rejects("usage not granted", s.encrypt({ name: "AES-GCM", iv }, unwrapped, new Uint8Array(1)), "InvalidAccessError");
  const wj = await s.wrapKey("jwk", hk, gcm, { name: "AES-GCM", iv });
  const uj = await s.unwrapKey("jwk", wj, gcm, { name: "AES-GCM", iv }, { name: "HMAC", hash: "SHA-256" }, false, ["verify"]);
  eq("wrap a JWK", [uj.extractable, uj.usages, await s.verify("HMAC", uj, mac, te.encode("Hi There"))], [false, ["verify"], true]);

  const edJwk = { kty: "OKP", crv: "Ed25519", d: b64u(unhex("9d61b19deffd5a60ba844af492ec2cc44449c5697b326919703bac031cae7f60")), x: b64u(unhex("d75a980182b10ab7d54bfed3c964073a0ee172f3daa62325af021a68f707511a")) };
  const edPriv = await s.importKey("jwk", edJwk, "Ed25519", true, ["sign"]);
  const edSig = await s.sign("Ed25519", edPriv, new Uint8Array());
  eq("Ed25519 RFC 8032 test 1", hex(edSig), "e5564300c360ac729086e2cc806e828a84877f1eb8e5d974d873e065224901555fb8821590a33bacc61e39701cf9b46bd25bf5f0595bbe24655141438e7a100b");
  const edPub = await s.importKey("raw", unhex("d75a980182b10ab7d54bfed3c964073a0ee172f3daa62325af021a68f707511a"), "Ed25519", true, ["verify"]);
  eq("Ed25519 verify", [await s.verify("Ed25519", edPub, edSig, new Uint8Array()), await s.verify("Ed25519", edPub, edSig, new Uint8Array(1))], [true, false]);
  eq("Ed25519 export", [(await s.exportKey("jwk", edPriv)).d, edPriv.type, edPub.type], [edJwk.d, "private", "public"]);
  await rejects("sign with a public key", s.sign("Ed25519", edPub, new Uint8Array()), "InvalidAccessError");

  const ec = await s.generateKey({ name: "ECDSA", namedCurve: "P-384" }, true, ["sign", "verify"]);
  const ecSig = await s.sign({ name: "ECDSA", hash: "SHA-384" }, ec.privateKey, te.encode("m"));
  eq("ECDSA", [ecSig.byteLength, await s.verify({ name: "ECDSA", hash: "SHA-384" }, ec.publicKey, ecSig, te.encode("m")), ec.publicKey.algorithm, ec.publicKey.usages, ec.privateKey.usages], [96, true, { name: "ECDSA", namedCurve: "P-384" }, ["verify"], ["sign"]]);
  const spki = await s.importKey("spki", await s.exportKey("spki", ec.publicKey), { name: "ECDSA", namedCurve: "P-384" }, true, ["verify"]);
  const raw = await s.importKey("raw", await s.exportKey("raw", ec.publicKey), { name: "ECDSA", namedCurve: "P-384" }, true, ["verify"]);
  const pk8 = await s.importKey("pkcs8", await s.exportKey("pkcs8", ec.privateKey), { name: "ECDSA", namedCurve: "P-384" }, false, ["sign"]);
  const sig2 = await s.sign({ name: "ECDSA", hash: "SHA-256" }, pk8, te.encode("n"));
  eq("ECDSA formats", [await s.verify({ name: "ECDSA", hash: "SHA-384" }, spki, ecSig, te.encode("m")), await s.verify({ name: "ECDSA", hash: "SHA-256" }, raw, sig2, te.encode("n"))], [true, true]);
  await rejects("curve mismatch", s.importKey("raw", await s.exportKey("raw", ec.publicKey), { name: "ECDSA", namedCurve: "P-256" }, true, ["verify"]), "DataError");
  await rejects("pkcs8 not a key", s.importKey("pkcs8", new Uint8Array(4), { name: "ECDSA", namedCurve: "P-256" }, true, ["sign"]), "DataError");

  const e1 = await s.generateKey({ name: "ECDH", namedCurve: "P-256" }, false, ["deriveBits", "deriveKey"]);
  const e2 = await s.generateKey({ name: "ECDH", namedCurve: "P-256" }, false, ["deriveBits"]);
  const z1 = await s.deriveBits({ name: "ECDH", public: e2.publicKey }, e1.privateKey, 256);
  const z2 = await s.deriveBits({ name: "ECDH", public: e1.publicKey }, e2.privateKey, 256);
  eq("ECDH", [z1.byteLength, hex(z1) === hex(z2)], [32, true]);
  const dk = await s.deriveKey({ name: "ECDH", public: e2.publicKey }, e1.privateKey, { name: "AES-GCM", length: 128 }, true, ["encrypt"]);
  eq("deriveKey", [dk.algorithm, hex(await s.exportKey("raw", dk)) === hex(z1).slice(0, 32)], [{ name: "AES-GCM", length: 128 }, true]);
  const x1 = await s.generateKey("X25519", true, ["deriveBits"]), x2 = await s.generateKey("X25519", true, ["deriveBits"]);
  eq("X25519", hex(await s.deriveBits({ name: "X25519", public: x2.publicKey }, x1.privateKey)) === hex(await s.deriveBits({ name: "X25519", public: x1.publicKey }, x2.privateKey)), true);

  const rsaAlg = { modulusLength: 1024, publicExponent: new Uint8Array([1, 0, 1]), hash: "SHA-256" };
  const oaep = await s.generateKey({ name: "RSA-OAEP", ...rsaAlg }, true, ["encrypt", "decrypt"]);
  const oc = await s.encrypt({ name: "RSA-OAEP", label: te.encode("l") }, oaep.publicKey, te.encode("hi"));
  eq("RSA-OAEP", [oc.byteLength, new TextDecoder().decode(await s.decrypt({ name: "RSA-OAEP", label: te.encode("l") }, oaep.privateKey, oc)), oaep.publicKey.algorithm.modulusLength, [...oaep.publicKey.algorithm.publicExponent]], [128, "hi", 1024, [1, 0, 1]]);
  const pkcs1 = await s.generateKey({ name: "RSASSA-PKCS1-v1_5", ...rsaAlg }, true, ["sign", "verify"]);
  const p1 = await s.sign("RSASSA-PKCS1-v1_5", pkcs1.privateKey, te.encode("d"));
  const pubJwk = await s.exportKey("jwk", pkcs1.publicKey);
  const fromJwk = await s.importKey("jwk", pubJwk, { name: "RSASSA-PKCS1-v1_5", hash: "SHA-256" }, true, ["verify"]);
  eq("RSASSA-PKCS1-v1_5", [p1.byteLength, pubJwk.alg, pubJwk.e, await s.verify("RSASSA-PKCS1-v1_5", fromJwk, p1, te.encode("d"))], [128, "RS256", "AQAB", true]);
  const pss = await s.generateKey({ name: "RSA-PSS", ...rsaAlg }, true, ["sign", "verify"]);
  const ps = await s.sign({ name: "RSA-PSS", saltLength: 32 }, pss.privateKey, te.encode("p"));
  eq("RSA-PSS", [await s.verify({ name: "RSA-PSS", saltLength: 32 }, pss.publicKey, ps, te.encode("p")), await s.verify({ name: "RSA-PSS", saltLength: 32 }, pss.publicKey, ps, te.encode("q"))], [true, false]);
  await rejects("exponent", s.generateKey({ name: "RSA-OAEP", ...rsaAlg, publicExponent: new Uint8Array([3]) }, true, ["encrypt"]), "OperationError");
  await rejects("RSA-PSS needs saltLength", s.verify("RSA-PSS", pss.publicKey, ps, te.encode("p")), "TypeError");
  await rejects("algorithm mismatch", s.verify({ name: "RSA-PSS", saltLength: 32 }, pkcs1.publicKey, p1, te.encode("d")), "InvalidAccessError");
})();
