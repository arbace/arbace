// JS11.4t: the console's array layout, node:crypto's P-224 keys, and Web Crypto's ChaCha20-Poly1305, AES-CFB-8 and output limit.
// ChaCha20-Poly1305 is checked against RFC 8439 §2.8.2's AEAD vector (its tag 1ae10b594f09e26a7e902ecbd0600691) and AES-CFB-8
// against NIST SP 800-38A F.3.7 (CFB8-AES128.Encrypt, ciphertext 3b79424c9c0dd436bace9e0ed4586a4f32b9).
import crypto from "node:crypto";
import { setSyntheticAllocationLimitForTesting } from "bun:internal-for-testing";

const hex = (b: ArrayBuffer | Uint8Array) => Buffer.from(b as any).toString("hex");
const name = async (p: Promise<any>) => {
  try {
    const v = await p;
    return v instanceof ArrayBuffer ? "bytes " + v.byteLength : typeof v;
  } catch (e: any) {
    return e.name;
  }
};

// the console: an array whose last item runs past 80 keeps its "]" on its line; one that breaks closes on a line of its own
console.log([1, "d".repeat(128)]);
console.log(["x".repeat(100)]);
console.log([1, 2, "y".repeat(70), 3]);
console.log({ a: [1, "z".repeat(90)] });

// node:crypto's P-224: generated, its details, its DER and PEM read back, a signature, and no JWK
const { publicKey, privateKey } = crypto.generateKeyPairSync("ec", { namedCurve: "secp224r1" });
console.log("p224", privateKey.asymmetricKeyType, (privateKey as any).asymmetricKeyDetails.namedCurve);
const spki = publicKey.export({ format: "der", type: "spki" }) as Buffer;
console.log("spki", spki.length, spki.subarray(0, 23).toString("hex"));
const back = crypto.createPrivateKey(privateKey.export({ format: "pem", type: "pkcs8" }) as string);
console.log("pem back", back.asymmetricKeyType, (back as any).asymmetricKeyDetails.namedCurve);
const sig = crypto.sign("sha256", Buffer.from("p224"), privateKey);
console.log("verify", crypto.verify("sha256", Buffer.from("p224"), publicKey, sig));
const p1363 = crypto.sign("sha256", Buffer.from("p224"), { key: privateKey, dsaEncoding: "ieee-p1363" });
console.log("p1363", p1363.length);
try {
  publicKey.export({ format: "jwk" });
} catch (e: any) {
  console.log("jwk", e.code, e.message);
}
await new Promise<void>((resolve) =>
  crypto.generateKeyPair("ec", { namedCurve: "secp224r1", publicKeyEncoding: { format: "jwk" }, privateKeyEncoding: { format: "jwk" } } as any, (err: any) => {
    console.log("async", err instanceof Error, err?.code);
    resolve();
  }));

// ChaCha20-Poly1305, RFC 8439 §2.8.2
const { subtle } = crypto.webcrypto as any;
const key = Uint8Array.from({ length: 32 }, (_, i) => 0x80 + i);
const iv = Buffer.from("070000004041424344454647", "hex");
const aad = Buffer.from("50515253c0c1c2c3c4c5c6c7", "hex");
const pt = Buffer.from("Ladies and Gentlemen of the class of '99: If I could offer you only one tip for the future, sunscreen would be it.");
const ck = await subtle.importKey("raw-secret", key, "ChaCha20-Poly1305", true, ["encrypt", "decrypt"]);
console.log("chacha key", ck.algorithm.name, ck.algorithm.length, ck.usages.join());
const ct = new Uint8Array(await subtle.encrypt({ name: "ChaCha20-Poly1305", iv, additionalData: aad }, ck, pt));
console.log("chacha", ct.length, hex(ct.subarray(0, 16)), hex(ct.subarray(ct.length - 16)));
const dec = await subtle.decrypt({ name: "ChaCha20-Poly1305", iv, additionalData: aad }, ck, ct);
console.log("chacha back", Buffer.from(dec).equals(pt));
ct[0] ^= 1;
console.log("chacha tampered", await name(subtle.decrypt({ name: "ChaCha20-Poly1305", iv, additionalData: aad }, ck, ct)));
console.log("chacha raw", await name(subtle.importKey("raw", key, "ChaCha20-Poly1305", true, ["encrypt"])));
console.log("chacha tagLength 96", await name(subtle.encrypt({ name: "ChaCha20-Poly1305", iv, tagLength: 96 }, ck, pt)));
const cjwk = await subtle.exportKey("jwk", ck);
console.log("chacha jwk", cjwk.kty, cjwk.alg, cjwk.k.length);
const gen = await subtle.generateKey({ name: "ChaCha20-Poly1305" }, true, ["encrypt"]);
console.log("chacha generated", (await subtle.exportKey("raw-secret", gen)).byteLength);

// AES-CFB-8, SP 800-38A F.3.7
const fk = await subtle.importKey("raw", Buffer.from("2b7e151628aed2a6abf7158809cf4f3c", "hex"), "AES-CFB-8", true, ["encrypt", "decrypt"]);
const fiv = Buffer.from("000102030405060708090a0b0c0d0e0f", "hex");
const fct = await subtle.encrypt({ name: "AES-CFB-8", iv: fiv }, fk, Buffer.from("6bc1bee22e409f96e93d7e117393172aae2d", "hex"));
console.log("cfb8", fk.algorithm.length, hex(fct), hex(await subtle.decrypt({ name: "AES-CFB-8", iv: fiv }, fk, fct)));
console.log("cfb8 jwk", (await subtle.exportKey("jwk", fk)).alg);

// the synthetic allocation limit: an output over it fails with OperationError, one at it passes
const limit = 4096;
setSyntheticAllocationLimitForTesting(limit);
const gk = await subtle.importKey("raw", new Uint8Array(16), "AES-GCM", false, ["encrypt"]);
console.log("gcm at", await name(subtle.encrypt({ name: "AES-GCM", iv: new Uint8Array(12) }, gk, new Uint8Array(limit - 16))));
console.log("gcm over", await name(subtle.encrypt({ name: "AES-GCM", iv: new Uint8Array(12) }, gk, new Uint8Array(limit - 15))));
console.log("chacha over", await name(subtle.encrypt({ name: "ChaCha20-Poly1305", iv }, ck, new Uint8Array(limit - 15))));
const hk = (n: number) => subtle.importKey("raw", new Uint8Array(n), { name: "HMAC", hash: "SHA-256" }, true, ["sign"]);
console.log("jwk at", (await subtle.exportKey("jwk", await hk(3072))).k.length);
console.log("jwk over", await name(subtle.exportKey("jwk", await hk(3075))));
setSyntheticAllocationLimitForTesting(undefined);
console.log("gcm unlimited", await name(subtle.encrypt({ name: "AES-GCM", iv: new Uint8Array(12) }, gk, new Uint8Array(limit))));
