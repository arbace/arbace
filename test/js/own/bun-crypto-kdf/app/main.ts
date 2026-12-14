// node:crypto's derivations, Diffie-Hellman and padding beyond JS11.4a (JS11.4e), with their specifications' vectors:
// RFC 7914's scrypt, RFC 9106's Argon2d, Argon2i and Argon2id, RFC 7693's BLAKE2b (through Argon2's H0), FIPS 202's SHA-3
// in Web Cryptography, an ECDH agreement in SEC 1's three point formats, and RSA's PKCS#1 v1.5 and raw padding.
import crypto from "node:crypto";

const hex = (b: any) => Buffer.from(b).toString("hex");
const code = (f: () => any) => {
  try {
    f();
    return "no error";
  } catch (e: any) {
    return (e.code ?? "-") + " " + e.message;
  }
};

// RFC 7914 §12
console.log("scrypt1", hex(crypto.scryptSync("", "", 64, { N: 16, r: 1, p: 1 })));
console.log("scrypt2", hex(crypto.scryptSync("password", "NaCl", 64, { N: 1024, r: 8, p: 16 })));
console.log(code(() => crypto.scryptSync("a", "b", 16, { N: 3 })));
console.log(code(() => crypto.scryptSync("a", "b", 16, { N: 16, cost: 16 })));
crypto.scrypt("password", "NaCl", 16, { N: 1024 }, (err, k) => console.log("scrypt async", err, hex(k!) === hex(crypto.scryptSync("password", "NaCl", 16, { N: 1024 }))));

// RFC 9106 §5
const p = { message: Buffer.alloc(32, 1), nonce: Buffer.alloc(16, 2), secret: Buffer.alloc(8, 3), associatedData: Buffer.alloc(12, 4), parallelism: 4, tagLength: 32, memory: 32, passes: 3 };
for (const a of ["argon2d", "argon2i", "argon2id"]) console.log(a, hex((crypto as any).argon2Sync(a, p)));
console.log(code(() => (crypto as any).argon2Sync("argon2id", { ...p, memory: 16 })));
console.log(code(() => (crypto as any).argon2Sync("argon2x", p)));
console.log("argon2 long tag", hex((crypto as any).argon2Sync("argon2id", { ...p, tagLength: 100 })).length);

// SHA-3 in Web Cryptography (FIPS 202's "abc")
const d = await crypto.subtle.digest("SHA3-256", new TextEncoder().encode("abc"));
console.log("sha3-256", hex(d));
const hk = await crypto.subtle.generateKey({ name: "HMAC", hash: "SHA3-384" }, true, ["sign"]);
console.log("hmac sha3-384 key bytes", (await crypto.subtle.exportKey("raw", hk)).byteLength);

// ECDH: an agreement, the point formats
const alice = crypto.createECDH("prime256v1"), bob = crypto.createECDH("prime256v1");
alice.generateKeys();
const bobPub = bob.generateKeys(undefined, "compressed");
console.log("ecdh compressed length", bobPub.length, bob.getPublicKey(undefined, "hybrid").length, bob.getPublicKey().length);
console.log("ecdh agree", alice.computeSecret(bobPub).equals(bob.computeSecret(alice.getPublicKey(undefined, "hybrid"))));
const fixed = crypto.createECDH("prime256v1").setPrivateKey(Buffer.alloc(32, 1));
console.log("ecdh fixed", fixed.getPublicKey("hex", "compressed"));
console.log("ecdh convert", crypto.ECDH.convertKey(fixed.getPublicKey(undefined, "compressed"), "prime256v1", undefined, "hex") === fixed.getPublicKey("hex"));
console.log(code(() => alice.computeSecret(Buffer.from("04" + "00".repeat(64), "hex"))));
console.log(code(() => crypto.createECDH("nope")));

// RSA's PKCS#1 v1.5 and no padding
const { publicKey, privateKey } = crypto.generateKeyPairSync("rsa", { modulusLength: 1024 });
const msg = Buffer.from("the message");
console.log("pkcs1 sign-like", crypto.publicDecrypt(publicKey, crypto.privateEncrypt(privateKey, msg)).equals(msg));
const c = crypto.publicEncrypt({ key: publicKey, padding: crypto.constants.RSA_PKCS1_PADDING }, msg);
console.log("pkcs1 enc", c.length, code(() => crypto.privateDecrypt({ key: privateKey, padding: crypto.constants.RSA_PKCS1_PADDING }, c)));
const raw = Buffer.concat([Buffer.alloc(1), Buffer.alloc(127, 7)]);
const rc = crypto.publicEncrypt({ key: publicKey, padding: crypto.constants.RSA_NO_PADDING }, raw);
console.log("raw", crypto.privateDecrypt({ key: privateKey, padding: crypto.constants.RSA_NO_PADDING }, rc).equals(raw));
console.log(code(() => crypto.publicEncrypt({ key: publicKey, oaepHash: "nope" }, msg)));
const sig = crypto.sign("sha224", msg, privateKey);
console.log("sha224 sig", crypto.verify("RSA-SHA224", msg, publicKey, sig), crypto.verify("sha224WithRSAEncryption", msg, publicKey, sig));

// finite-field Diffie-Hellman: RFC 3526's 2048-bit group from its formula (its last 64 bits are ones, its first are pi's)
const g14 = crypto.getDiffieHellman("modp14");
console.log("modp14", g14.getPrime("hex").slice(0, 48), g14.getPrime("hex").slice(-48), g14.getGenerator("hex"), (g14 as any).verifyError);
console.log("modp2", crypto.getDiffieHellman("modp2").getPrime("hex").slice(-40));
const da = crypto.getDiffieHellman("modp5"), db = crypto.createDiffieHellman(da.getPrime(), da.getGenerator());
da.generateKeys();
db.generateKeys();
console.log("dh agree", da.computeSecret(db.getPublicKey()).equals(db.computeSecret(da.getPublicKey())), da.computeSecret(db.getPublicKey()).length);
console.log(code(() => crypto.createDiffieHellman(da.getPrime(), Buffer.from([1]))));
console.log(code(() => crypto.getDiffieHellman("modp3")));
const x1 = crypto.generateKeyPairSync("x25519"), x2 = crypto.generateKeyPairSync("x25519");
console.log("x25519", crypto.diffieHellman({ privateKey: x1.privateKey, publicKey: x2.publicKey }).equals(crypto.diffieHellman({ privateKey: x2.privateKey, publicKey: x1.publicKey })));
console.log("primes", crypto.checkPrimeSync(Buffer.from([0x7f, 0xff, 0xff, 0xff])), crypto.checkPrimeSync(Buffer.from([0x7f, 0xff, 0xff, 0xfd])), crypto.checkPrimeSync(97n));

// encrypted private keys: PKCS#8's PBES2 (RFC 8018) and the traditional PEM headers (RFC 1421), PEM and DER
const ek = crypto.generateKeyPairSync("ec", { namedCurve: "P-256" });
const encPem = ek.privateKey.export({ type: "pkcs8", format: "pem", cipher: "aes-256-cbc", passphrase: "top secret" }) as string;
console.log("pkcs8 enc", encPem.split("\n")[0], crypto.createPrivateKey({ key: encPem, passphrase: "top secret" }).equals(ek.privateKey));
const encDer = ek.privateKey.export({ type: "pkcs8", format: "der", cipher: "aes-128-cbc", passphrase: Buffer.from("pw") });
console.log("pkcs8 der", crypto.createPrivateKey({ key: encDer, format: "der", type: "pkcs8", passphrase: "pw" }).equals(ek.privateKey));
const sec1Pem = ek.privateKey.export({ type: "sec1", format: "pem", cipher: "aes-128-cbc", passphrase: "s" }) as string;
console.log("sec1 enc", sec1Pem.split("\n").slice(0, 2).join(" "), crypto.createPrivateKey({ key: sec1Pem, passphrase: "s" }).equals(ek.privateKey));
console.log("sec1", crypto.createPrivateKey(ek.privateKey.export({ type: "sec1", format: "pem" })).equals(ek.privateKey));
console.log("public of encrypted", crypto.createPublicKey({ key: encPem, passphrase: "top secret" }).equals(ek.publicKey));
console.log(code(() => crypto.createPrivateKey(encPem)));
console.log(code(() => crypto.createPrivateKey({ key: encPem, passphrase: "wrong" })));
console.log(code(() => ek.privateKey.export({ type: "pkcs8", format: "pem", passphrase: "x" })));
console.log(code(() => ek.privateKey.export({ format: "jwk", passphrase: "x" } as any)));

// ML-KEM (FIPS 203): keys, their SPKI, PKCS#8 and JWK forms, encapsulation
for (const t of ["ml-kem-768", "ml-kem-1024"] as const) {
  const kp = crypto.generateKeyPairSync(t as any);
  const { sharedKey, ciphertext } = (crypto as any).encapsulate(kp.publicKey);
  const back = (crypto as any).decapsulate(kp.privateKey, ciphertext);
  const spki = crypto.createPublicKey(kp.publicKey.export({ type: "spki", format: "pem" }));
  const pkcs8 = crypto.createPrivateKey({ key: kp.privateKey.export({ type: "pkcs8", format: "der" }), format: "der", type: "pkcs8" });
  const jwk = kp.privateKey.export({ format: "jwk" }) as any;
  console.log(t, kp.privateKey.asymmetricKeyType, sharedKey.length, ciphertext.length, back.equals(sharedKey), spki.equals(kp.publicKey), pkcs8.equals(kp.privateKey),
    jwk.kty, jwk.alg, Buffer.from(jwk.priv, "base64url").length, crypto.createPrivateKey({ key: jwk, format: "jwk" }).equals(kp.privateKey));
}
