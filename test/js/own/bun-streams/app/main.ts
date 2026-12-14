// The streams of doc/js/SPEC.md §17.2's JS10.16, each against what Bun's documentation and tests state
// (docs/runtime/streams.mdx, docs/api/utils.mdx) and the Compression standard: CompressionStream and DecompressionStream
// with brotli and zstd (their uncompressed forms), the options' level and highWaterMark, the output in bounded steps;
// Bun's chunks in a body (strings, any buffer source) and its text rule; the direct stream's writes of a tick as one
// chunk; ReadableStream's own consumers; FormData.from and toJSON; node:stream's view of a WHATWG stream (isReadable,
// isErrored, isDisturbed, finished) and util.inspect's; HTMLRewriter's refusal (parked).
import { isDisturbed, isErrored, isReadable } from "node:stream";
import { finished } from "node:stream/promises";
import { inspect } from "node:util";
import zlib from "node:zlib";

const err = (f: () => unknown) => {
  try {
    f();
    return "no error";
  } catch (e: any) {
    return e.name + ": " + e.message;
  }
};
const text = (s: ReadableStream) => new Response(s).text();
const pieces = async (s: ReadableStream) => {
  const out: number[] = [];
  for await (const c of s) out.push(c.byteLength);
  return out;
};
const source = (chunks: any[]) =>
  new ReadableStream({
    start(c) {
      for (const x of chunks) c.enqueue(x);
      c.close();
    },
  });

// brotli and zstd: round trips, and node:zlib reads what CompressionStream writes
for (const f of ["brotli", "zstd"] as const) {
  const packed = new Uint8Array(await new Response(source([new TextEncoder().encode("hello " + f)]).pipeThrough(new CompressionStream(f))).arrayBuffer());
  const back = await text(source([packed]).pipeThrough(new DecompressionStream(f)));
  const z = f === "brotli" ? zlib.brotliDecompressSync(packed) : zlib.zstdDecompressSync(packed);
  console.log(f + ":", back, z.toString());
}
const zcat = Buffer.concat([zlib.zstdCompressSync(Buffer.from("one ")), zlib.zstdCompressSync(Buffer.from("two"))]);
console.log("zstd frames split:", await text(source([zcat.subarray(0, 5), zcat.subarray(5)]).pipeThrough(new DecompressionStream("zstd"))));
const junk = await text(source([Buffer.concat([zlib.zstdCompressSync(Buffer.from("x")), Buffer.from([1, 2, 3, 4])])]).pipeThrough(new DecompressionStream("zstd"))).catch((e: any) => e.name + " " + e.code);
console.log("zstd junk:", junk);
const bad = await text(source([new Uint8Array([0xff, 0xff, 0xff, 0xff])]).pipeThrough(new DecompressionStream("brotli"))).catch((e: any) => e.name + " " + e.code + " " + (e.cause?.code === e.code));
console.log("brotli padding:", bad);
console.log("level 12:", err(() => new CompressionStream("brotli", { level: 12 })));
console.log("level zstd 0:", err(() => new CompressionStream("zstd", { level: 0 })));
console.log("highWaterMark -1:", err(() => new DecompressionStream("gzip", { highWaterMark: -1 })));
console.log("options 4096:", err(() => new DecompressionStream("gzip", 4096 as any)).split(":")[0]);
const level = async (l: number) => (await new Response(source([new Uint8Array(65536).fill(7)]).pipeThrough(new CompressionStream("gzip", { level: l }))).arrayBuffer()).byteLength;
console.log("gzip level 0 > level 9:", (await level(0)) > (await level(9)));
const bomb = zlib.gzipSync(Buffer.alloc(300000, 0x41));
const steps = await pieces(source([bomb]).pipeThrough(new DecompressionStream("gzip")));
console.log("gzip steps:", steps.length > 1, Math.max(...steps) <= 65536, steps.reduce((a, b) => a + b, 0));
const small = await pieces(source([bomb]).pipeThrough(new DecompressionStream("gzip", { highWaterMark: 16384 })));
console.log("gzip steps of 16384:", Math.max(...small));
const bad42 = await text(source([42]).pipeThrough(new CompressionStream("gzip"))).catch((e: any) => e.code);
console.log("chunk 42:", bad42);

// Bun's chunks in a body, and its text
console.log("bytes:", Array.from(await new Response(source(["ab", new Uint8Array([1, 2]), new DataView(new Uint8Array([3]).buffer)])).bytes()).join(","));
console.log("text:", JSON.stringify(await new Response(source(["﻿", "﻿abc", new TextEncoder().encode("d"), "\uD83D", "\uDE00"])).text()));
console.log("readableStreamToText:", JSON.stringify(await Bun.readableStreamToText(source(["﻿﻿", "﻿abc", "a\uD800b"]))));

// the direct stream: the writes of a tick are one chunk
const direct = new ReadableStream({
  type: "direct",
  pull(c: any) {
    c.write("hello");
    c.write("world");
    c.close();
  },
} as any);
const r = direct.getReader();
const first = await r.read();
console.log("direct:", new TextDecoder().decode(first.value), (await r.read()).done);
const hooked = new ReadableStream({
  type: "direct",
  pull(c: any) {
    c.write("x");
    c.close();
  },
  close() {
    throw new Error("close hook threw");
  },
} as any);
console.log("direct close hook:", await text(hooked).catch((e: any) => e.message));

// ReadableStream's own consumers
console.log("stream text:", await source(["a", "b"]).text(), (await source([new Uint8Array([1])]).blob()).size);
const used = new Response("x").body!;
await new Response(used).arrayBuffer();
console.log("stream used:", await used.blob().catch((e: any) => e.code));

// FormData.from and toJSON
const fd = FormData.from("--B\r\nContent-Disposition: form-data; name=\"a\"\r\n\r\n1\r\n--B--\r\n", "B");
console.log("FormData.from:", JSON.stringify(fd.toJSON()));

// node:stream's view of a WHATWG stream, and util.inspect's
let ctl!: ReadableStreamDefaultController;
const s = new ReadableStream({ start(c) { ctl = c; } });
console.log("state:", isReadable(s), isErrored(s), isDisturbed(s), inspect(s));
ctl.enqueue(new Uint8Array([1]));
ctl.close();
const rd = s.getReader();
await rd.read();
await finished(s);
console.log("closed:", isReadable(s), isErrored(s), isDisturbed(s), inspect(s));
const e = new ReadableStream({ start(c) { c.error(new Error("boom")); } });
console.log("errored:", isReadable(e), isErrored(e), await finished(e).catch((x: any) => x.message));
console.log("writable:", inspect(new WritableStream()));

// HTMLRewriter is parked
console.log("HTMLRewriter:", err(() => new (globalThis as any).HTMLRewriter()));

// gzip's concatenated members are one stream; an async generator's strings reach a body's reader as bytes
console.log("gzip members:", await text(source([Buffer.concat([zlib.gzipSync("hello "), zlib.gzipSync("world")])]).pipeThrough(new DecompressionStream("gzip"))));
const gen = async function* () {
  yield "a";
  yield "b";
};
const gr = new Response(gen() as any).body!.getReader();
const g1 = await gr.read();
console.log("generator body:", g1.value instanceof Uint8Array, new TextDecoder().decode(g1.value));
