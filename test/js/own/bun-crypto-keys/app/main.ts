// node:crypto's keys and signatures (JS11.4a): secret KeyObjects, the asymmetric keys' formats, signatures and OAEP, with
// fixed vectors where the output is deterministic (RFC 8032's Ed25519, RFC 1320's MD4, RFC 5869's HKDF).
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

// secret keys
const s = crypto.createSecretKey(Buffer.from("Hello World"));
console.log("secret", s.type, String(s), s.symmetricKeySize, s.asymmetricKeyType, JSON.stringify(s.export({ format: "jwk" })));
console.log("equals", s.equals(crypto.createSecretKey("Hello World", "utf8")), s.equals(crypto.createSecretKey(Buffer.from("x"))));
console.log("hmac", crypto.createHmac("sha256", s).update("abc").digest("hex") === crypto.createHmac("sha256", "Hello World").update("abc").digest("hex"));
console.log(code(() => new (crypto.KeyObject as any)("secret", {})));
console.log(code(() => crypto.createHmac("sha1", null as any)));
console.log("hmac call", (crypto.Hmac as any)("sha1", "k") instanceof crypto.Hmac);

// digests and HKDF
console.log("md4", crypto.createHash("md4").update("abc").digest("hex"), crypto.hash("sha-512_256", "abc").slice(0, 16));
console.log("hkdf", hex(crypto.hkdfSync("sha256", Buffer.from("0b".repeat(22), "hex"), Buffer.from("000102030405060708090a0b0c", "hex"), Buffer.from("f0f1f2f3f4f5f6f7f8f9", "hex"), 42)).slice(0, 32));
console.log(code(() => crypto.hkdfSync("sha256", "key", "", "", 0)));
await new Promise<void>((resolve) => crypto.hkdf("sha256", s, "salt", "info", 0, (...args: any[]) => {
  console.log("hkdf cb", args.length, args[0].message);
  resolve();
}));

// Ed25519 (RFC 8032 7.1, test 1): a fixed key, the empty message
const b64u = (h: string) => Buffer.from(h, "hex").toString("base64url");
const edPriv = crypto.createPrivateKey({ format: "jwk", key: { kty: "OKP", crv: "Ed25519", d: b64u("9d61b19deffd5a60ba844af492ec2cc44449c5697b326919703bac031cae7f60"), x: b64u("d75a980182b10ab7d54bfed3c964073a0ee172f3daa62325af021a68f707511a") } });
const edSig = crypto.sign(null, Buffer.alloc(0), edPriv);
console.log("ed25519", edPriv.asymmetricKeyType, hex(edSig).slice(0, 32), hex(edSig).slice(96));
const edPub = crypto.createPublicKey(edPriv);
console.log("ed25519 verify", edPub.type, crypto.verify(null, Buffer.alloc(0), edPub, edSig), crypto.verify(null, Buffer.from("x"), edPub, edSig));
const edPem = edPub.export({ type: "spki", format: "pem" }) as string;
console.log("ed25519 pem", edPem.split("\n")[0], crypto.createPublicKey(edPem).equals(edPub), JSON.stringify(edPub.export({ format: "jwk" })));

// EC P-256: DER and IEEE P1363 signatures
const ec = crypto.generateKeyPairSync("ec", { namedCurve: "prime256v1" });
console.log("ec", ec.privateKey.asymmetricKeyType, JSON.stringify(ec.privateKey.asymmetricKeyDetails));
const der = crypto.createSign("SHA256").update("message").sign(ec.privateKey);
const p1363 = crypto.sign("sha256", Buffer.from("message"), { key: ec.privateKey, dsaEncoding: "ieee-p1363" });
console.log("ec sigs", der[0], p1363.length, crypto.createVerify("sha256").update("message").verify(ec.publicKey, der), crypto.verify("sha256", Buffer.from("message"), { key: ec.publicKey, dsaEncoding: "ieee-p1363" }, p1363));
console.log("ec verify by private", crypto.verify("sha256", Buffer.from("message"), ec.privateKey, der));
const ecPem = ec.privateKey.export({ type: "pkcs8", format: "pem" }) as string;
console.log("ec pkcs8", ecPem.split("\n")[0], crypto.createPrivateKey(ecPem).equals(ec.privateKey));

// RSA: PKCS#1 v1.5 and PSS signatures, pkcs1 export and import, OAEP
const rsa = crypto.generateKeyPairSync("rsa", { modulusLength: 1024, publicKeyEncoding: { type: "pkcs1", format: "pem" }, privateKeyEncoding: { type: "pkcs1", format: "pem" } });
console.log("rsa pems", rsa.publicKey.split("\n")[0], rsa.privateKey.split("\n")[0]);
const rpriv = crypto.createPrivateKey(rsa.privateKey), rpub = crypto.createPublicKey(rsa.publicKey);
console.log("rsa", rpriv.asymmetricKeyType, rpriv.asymmetricKeyDetails.modulusLength, rpriv.asymmetricKeyDetails.publicExponent, crypto.createPublicKey(rpriv).equals(rpub));
const rsig = crypto.sign("sha256", Buffer.from("m"), rpriv);
console.log("rsa sign", rsig.length, crypto.verify("sha256", Buffer.from("m"), rpub, rsig), crypto.verify("sha256", Buffer.from("n"), rpub, rsig));
const pss = crypto.sign("sha256", Buffer.from("m"), { key: rpriv, padding: crypto.constants.RSA_PKCS1_PSS_PADDING, saltLength: 32 });
console.log("rsa pss", crypto.verify("sha256", Buffer.from("m"), { key: rpub, padding: crypto.constants.RSA_PKCS1_PSS_PADDING, saltLength: 32 }, pss));
const ct = crypto.publicEncrypt({ key: rpub, oaepHash: "sha256", oaepLabel: Buffer.from("l") }, Buffer.from("secret text"));
console.log("rsa oaep", ct.length, crypto.privateDecrypt({ key: rpriv, oaepHash: "sha256", oaepLabel: Buffer.from("l") }, ct).toString());
console.log("rsa pkcs1 der", crypto.createPublicKey({ key: rpub.export({ type: "pkcs1", format: "der" }), format: "der", type: "pkcs1" }).equals(rpub));

// errors and what is not provided
console.log(code(() => crypto.createPublicKey(rpub)));
console.log(code(() => crypto.generateKeyPairSync("ec", { namedCurve: "nope" })));
console.log(code(() => crypto.createSign("nope")));
console.log(code(() => crypto.createPrivateKey(rpriv.export({ type: "pkcs8", format: "pem", cipher: "aes-256-cbc", passphrase: "pw" }))));
console.log(code(() => crypto.generateKeySync("aes", { length: 100 })));
console.log("generateKeySync", crypto.generateKeySync("hmac", { length: 64 }).symmetricKeySize);
await new Promise<void>((resolve) => crypto.generateKeyPair("ed25519", {}, (err: any, pub: any, priv: any) => {
  console.log("generateKeyPair", err, pub.type, priv.type);
  resolve();
}));
