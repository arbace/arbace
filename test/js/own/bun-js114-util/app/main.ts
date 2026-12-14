// Bun's own tests' remaining members (JS11.4, bunutil), each against what the tests of bun-v1.4.5 state: zstd's whole decoder
// (a frame the reference encoder wrote, with its sequences and Huffman literals), Bun.CSRF, Bun.indexOfLine, Bun.FileSystemRouter,
// bun:internal-for-testing's escapeRegExp, the require of a text file, a query on an import's specifier, Bun.sliceAnsi's
// ellipsis after a close, and process.stdout.write of bytes.
import { zstdDecompressSync, zstdCompressSync, CSRF, indexOfLine, FileSystemRouter, sliceAnsi } from "bun";
import { escapeRegExp } from "bun:internal-for-testing";
import fs from "node:fs";

const err = (f: () => unknown) => {
  try {
    f();
    return "no error";
  } catch (e) {
    return (e as Error).name + ": " + (e as Error).message;
  }
};

// a zstd frame of the reference encoder (level 19): 715 bytes in 183
const frame = Buffer.from("KLUv/WTLAU0FANJLIRGQfVD6E0p3KH2+vjv7Ov+VA3tnjG2tU8qH0LW2lELnFEK21vjeSqmMEb7XGFMpHWPIGGNvnXPG+Fpra6VzTinj/0P4nHOtsbWWUgkhdI4ppRAyaLLM51u5nMOz3/i5C7mqC3t+4vp5KyM4SG9c7+H8qOrz3Hcan2WeHznEP4m3sqz0o0QUqBAaOf+7DaAzjgHA8///P4sD8UH/Ns+W8hFjrV6Y/g6aupzo", "base64");
const text = zstdDecompressSync(frame).toString();
console.log("zstd:", text.length, text.slice(0, 44), JSON.stringify(text.slice(-20)));
console.log("zstd round trip:", zstdDecompressSync(zstdCompressSync(text)).toString() === text);
console.log("zstd bad frame:", err(() => zstdDecompressSync(Buffer.from([0x28, 0xb5, 0x2f, 0xfd, 0x00, 0x58, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff]))));

// CSRF
const token = CSRF.generate("secret");
console.log("csrf:", CSRF.verify(token, { secret: "secret" }), CSRF.verify(token, { secret: "other" }), CSRF.verify("abc", { secret: "secret" }));
console.log("csrf options:", err(() => CSRF.generate("")), "|", err(() => CSRF.verify(token, { algorithm: "md2" } as any)));

// indexOfLine
const bytes = new Uint8Array([104, 101, 108, 108, 111, 10, 119, 111, 114, 108, 100, 10, 33]);
console.log("indexOfLine:", indexOfLine(bytes), indexOfLine(bytes, 6), indexOfLine(bytes, 12), indexOfLine(bytes, -3), indexOfLine(bytes, 5.9), indexOfLine(bytes, 6n));
console.log("indexOfLine errors:", err(() => indexOfLine("a\n" as any)), "|", err(() => indexOfLine(bytes, Symbol() as any)));

// FileSystemRouter
const dir = "/tmp/pages";
for (const f of ["index.tsx", "posts.tsx", "posts/[id].tsx", "posts/hey.tsx", "posts/[...rest].tsx", "docs/[[...slug]].tsx"]) {
  fs.mkdirSync(dir + "/" + f.split("/").slice(0, -1).join("/"), { recursive: true });
  fs.writeFileSync(dir + "/" + f, "export default 1;\n");
}
const router = new FileSystemRouter({ dir, style: "nextjs", origin: "https://x.test", assetPrefix: "_next/" });
console.log("routes:", Object.keys(router.routes).sort().join(" "));
for (const url of ["/", "/index", "/posts/", "/posts/hey", "/posts/a%20b?x=1&y=%2562&x=2", "/posts/a/b", "/docs", "/docs/a/b", "top", "/nope/x"]) {
  const m = router.match(url);
  console.log(" ", url, "->", m ? JSON.stringify({ name: m.name, kind: m.kind, params: m.params, query: m.query, src: m.src }) : null);
}
console.log("router errors:", err(() => new FileSystemRouter({ style: "nextjs" } as any)), "|", err(() => new FileSystemRouter({ dir: dir + "/absent", style: "nextjs" })), "|", err(() => router.match(1 as any)));

// escapeRegExp
console.log("escapeRegExp:", escapeRegExp("a.b*c[d]^$"));

// a text file required and imported with a query
fs.writeFileSync("/tmp/words.txt", "These are words!");
const req = require("/tmp/words.txt");
const a = await import("/tmp/words.txt?1");
const b = await import("/tmp/words.txt?2");
console.log("text:", JSON.stringify(req), a.default, a !== b);

// sliceAnsi
const red = "\x1b[31m", reset = "\x1b[39m";
console.log("sliceAnsi:", JSON.stringify(sliceAnsi(red + "ab漢" + reset + "xy", 0, 4, { ellipsis: "…" })), JSON.stringify(sliceAnsi("ab漢", 0, 3, { ellipsis: "…" })), JSON.stringify(sliceAnsi("αβγδε", 0, 4, "…", false)));

// the standard output takes bytes
process.stdout.write(new Uint8Array([98, 121, 116, 101, 115, 10]));
