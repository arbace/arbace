// JS11.4o: node:crypto's ML-DSA (FIPS 204) and raw key formats, and Bun's Blob and stream readers. ML-DSA-44's public key
// from the all-zero seed is checked against draft-ietf-cose-dilithium's ML-DSA-44 example, whose JWK "pub" begins
// "unH59k4RuutY-pxvu24U5h8Y"; signatures are hedged, so only their lengths and verifications are printed.
import crypto from "node:crypto";
import { Readable } from "node:stream";

const code = (f: () => any) => {
  try {
    f();
    return "no error";
  } catch (e: any) {
    return (e.code ?? "-") + " " + e.message;
  }
};

// ML-DSA: the zero seed's key, its JWK and PKCS#8, a signature with and without a context
const k44 = crypto.createPrivateKey({ key: Buffer.alloc(32), format: "raw-seed", asymmetricKeyType: "ml-dsa-44" } as any);
const jwk: any = k44.export({ format: "jwk" });
console.log("ml-dsa-44", k44.asymmetricKeyType, jwk.kty, jwk.alg, jwk.pub.slice(0, 24), Buffer.from(jwk.pub, "base64url").length);
console.log("pkcs8", (k44.export({ format: "der", type: "pkcs8" }) as Buffer).subarray(0, 22).toString("hex"));
const pub44 = crypto.createPublicKey(k44);
const msg = Buffer.from("the message");
const sig = crypto.sign(null, msg, k44);
console.log("sig", sig.length, crypto.verify(null, msg, pub44, sig), crypto.verify(null, Buffer.from("other"), pub44, sig));
const ctx = Buffer.from("context");
const sigc = crypto.sign(null, msg, { key: k44, context: ctx } as any);
console.log("ctx", crypto.verify(null, msg, { key: pub44, context: ctx } as any, sigc), crypto.verify(null, msg, pub44, sigc));
console.log(code(() => crypto.sign("sha256", msg, k44)));
for (const t of ["ml-dsa-65", "ml-dsa-87"] as const) {
  const { publicKey, privateKey } = crypto.generateKeyPairSync(t as any);
  const s = crypto.sign(null, msg, privateKey);
  console.log(t, (publicKey.export({ format: "raw-public" } as any) as Buffer).length, s.length, crypto.verify(null, msg, publicKey, s));
}
const back = crypto.createPrivateKey(k44.export({ format: "pem", type: "pkcs8" }) as string);
console.log("pem round trip", back.equals(k44), crypto.createPublicKey({ format: "jwk", key: { kty: "AKP", alg: "ML-DSA-44", pub: jwk.pub } } as any).equals(pub44));

// the raw formats
const ed = crypto.createPrivateKey({ key: Buffer.alloc(32, 1), format: "raw-private", asymmetricKeyType: "ed25519" } as any);
console.log("ed25519", (ed.export({ format: "raw-public" } as any) as Buffer).toString("hex"));
const ec = crypto.createPrivateKey({ key: Buffer.alloc(32, 1), format: "raw-private", asymmetricKeyType: "ec", namedCurve: "P-256" } as any);
console.log("p-256", (ec.export({ format: "raw-public", type: "compressed" } as any) as Buffer).toString("hex"));
console.log(code(() => crypto.generateKeyPairSync("rsa", { modulusLength: 512 }).privateKey.export({ format: "raw-private" } as any)));

// a few more of the layer's node:crypto
console.log("cipher", JSON.stringify(crypto.getCipherInfo("aes-128-cbc")), crypto.getCipherInfo(895)?.name);
console.log("spkac", JSON.stringify(crypto.Certificate.exportChallenge("not a spkac")), crypto.Certificate.verifySpkac(Buffer.from("x")));
console.log(code(() => crypto.pbkdf2Sync("p", "s", 1, 0, "sha256")));
console.log("shake0", JSON.stringify(crypto.createHash("shake128", { outputLength: 0 }).update("abc").digest("hex")));

// Bun's Blob: its slice's arguments, a lone buffer as its part, its name, and its stream read whole at once
const blob = new Blob(["Bun", "Foo"], { type: "text/plain" });
console.log("slice", blob.slice(Symbol() as any, "Text/HTML" as any).type, blob.slice(1, NaN).size, new Blob(Buffer.from("1234") as any).size);
const named: any = new Blob(["x"]);
named.name = "a.txt";
named.name = 10;
console.log("name", named.name, code(() => named.write("x")));
const p = Bun.readableStreamToText(blob.stream());
console.log("whole", Bun.peek.status(p), await p);

// Readable.fromWeb: the web stream's chunks, and its destroy cancels the source with the error
let cancelled: any;
const rs = new ReadableStream({
  pull(c) {
    c.enqueue(new TextEncoder().encode("chunk"));
  },
  cancel(r) {
    cancelled = r?.message;
  },
});
const readable = Readable.fromWeb(rs as any);
readable.on("error", () => {});
const first = await new Promise((resolve) => readable.once("data", resolve));
readable.destroy(new Error("enough"));
await new Promise((resolve) => setTimeout(resolve, 10));
console.log("fromWeb", Buffer.from(first as any).toString(), cancelled);
