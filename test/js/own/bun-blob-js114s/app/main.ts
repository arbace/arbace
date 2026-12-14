// JS11.4s: Bun's Blob and its streams' leftovers. A Blob's parts are defined on its list, not set, so an indexed accessor on
// Array.prototype is read for a hole and never called for the list; Blob.text() decodes a UTF-16LE byte order mark's bytes as
// UTF-16LE (an odd byte offset, an odd trailing byte); structuredClone clones a File, a Blob and a Bun.file (its path its name, a
// slice its bytes); a blob: URL imports its Blob as a module, TypeScript by the Blob's type, and fails once revoked; a canceled
// direct stream that stays reachable lets its source go; a closed controller refuses in Bun's words; revokeObjectURL judges the
// "blob:" prefix on five code units. Arbace's own, from Bun's documentation and the HTML standard.
let calls = 0;
Object.defineProperty(Array.prototype, 1, { get() { calls++; return "intercepted"; }, configurable: true });
let holed = "";
try {
  holed = await new Blob(["x", , "z"] as any).text();
} finally {
  delete (Array.prototype as any)[1];
}
console.log("hole", holed, calls);

const odd = await new Blob([new Uint8Array([0x41, 0xff, 0xfe, 0x68, 0x00, 0x69, 0x00, 0x21])]).slice(1).text();
const utf8 = await new Blob([new Uint8Array([0xef, 0xbb, 0xbf, 0x68, 0x69])]).text();
console.log("bom", JSON.stringify(odd), JSON.stringify(utf8), odd.length);

const file = new File(["payload"], "name.bin", { type: "text/plain" });
const fc = structuredClone(file);
console.log("file", fc instanceof File, fc.name, fc.size, fc.type, await fc.text());
const nested = structuredClone({ blob: new Blob(["ab"]), list: [new Blob(["c"])] });
console.log("nested", nested.blob instanceof Blob, await nested.blob.text(), await nested.list[0].text());
const bf = structuredClone(Bun.file("/app/data.txt"));
console.log("bunfile", bf instanceof Blob, bf.name, bf.size, await bf.text());
const slice = Bun.file("/app/data.txt").slice(5, 5000);
const sc = structuredClone(slice);
console.log("slice", sc.size, await sc.text(), slice.size);

const url = URL.createObjectURL(new Blob(["export function typed(n: number): string { return `n=${n}`; }\n"], { type: "application/typescript" }));
const mod = await import(url);
console.log("import", url.startsWith("blob:"), mod.typed(3));
URL.revokeObjectURL(url);
try {
  await import(url);
  console.log("revoked import resolved");
} catch {
  console.log("revoked import refused");
}

let alive = 0;
const registry = new FinalizationRegistry(() => { alive--; });
const retained: any[] = [];
for (let i = 0; i < 20; i++) {
  const source = { type: "direct", pull() {} };
  alive++;
  registry.register(source, "s");
  const rs = new ReadableStream(source as any);
  retained.push(rs);
  await rs.cancel();
}
for (let r = 0; r < 8; r++) { Bun.gc(true); await new Promise(f => setImmediate(f)); }
console.log("direct sources alive", alive < 4, retained.length);

let closedWords = "";
new ReadableStream({
  start(c) {
    c.close();
    try {
      c.enqueue("late");
    } catch (e: any) {
      closedWords = e.name + " " + e.code + " " + e.message;
    }
  },
});
console.log("closed", closedWords);

// a string that is not a blob URL is judged by its first five code units: 100 revocations of a 16M-unit two-byte string take
// well under a second (converted each time, they take tens)
const huge = "\u0100".repeat(1 << 24);
const t0 = performance.now();
for (let i = 0; i < 100; i++) URL.revokeObjectURL(huge);
console.log("huge revoked", performance.now() - t0 < 1000);
