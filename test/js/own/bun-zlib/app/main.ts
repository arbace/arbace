// node:zlib's stream handles of doc/js/SPEC.md §17.2's JS11.4 (zlib), each against what Node's documentation and Bun's tests state
// (docs/api/zlib.mdx's options, test/js/node/zlib): the stream's bytesWritten and the write's callbacks over the handle's
// write state, a flush of every kind (names, numeric strings, BigInt), the output limit (maxOutputLength), reset() refused
// while a write is in progress, params() after a buffered write, the dictionary, a gunzip of members, zlib's own messages for
// bad data, the handle's argument checks (flush range, buffers' bounds, a closed handle), and Bun's one-shot functions' options
// (library, level 0..12 of libdeflate, memLevel and strategy of zlib).
import zlib from "node:zlib";

const err = (f: () => unknown) => {
  try {
    f();
    return "no error";
  } catch (e: any) {
    return (e.code ?? e.name) + ": " + e.message;
  }
};
const hex = (b: Uint8Array) => Buffer.from(b).toString("hex");
const input = Buffer.from("abcdefghijklmnopqrstuvwxyz".repeat(2));

// zlib's bytes (1.3's deflate): the same input, each level, strategy and memLevel
console.log("deflate", hex(zlib.deflateSync(input)));
console.log("gzip", hex(zlib.gzipSync(input)).slice(0, 20), "...");
console.log("raw l1", hex(zlib.deflateRawSync(input, { level: 1 })));
console.log("level 0", hex(zlib.deflateSync(input, { level: 0 })).slice(0, 24), "...");
console.log("rle", hex(zlib.deflateSync(Buffer.alloc(64, 7), { strategy: zlib.constants.Z_RLE })));
console.log("huffman", hex(zlib.deflateSync(input, { strategy: zlib.constants.Z_HUFFMAN_ONLY })).slice(0, 30), "...");
console.log("fixed", hex(zlib.deflateSync(input, { strategy: zlib.constants.Z_FIXED })));
console.log("memLevel 1", hex(zlib.deflateSync(input, { memLevel: 1 })));

// the dictionary
const dict = Buffer.from("abcdefghijklmnopqrstuvwxyz");
const withDict = zlib.deflateSync(input, { dictionary: dict });
console.log("dict", hex(withDict), zlib.inflateSync(withDict, { dictionary: dict }).equals(input));
console.log("dict missing", err(() => zlib.inflateSync(withDict)));
console.log("dict wrong", err(() => zlib.inflateSync(withDict, { dictionary: Buffer.from("zyx") })));

// zlib's messages
console.log("bad header", err(() => zlib.inflateSync(Buffer.from("not zlib data"))));
console.log("bad gzip", err(() => zlib.gunzipSync(Buffer.from("not gzip data!!"))));
console.log("truncated", err(() => zlib.inflateSync(zlib.deflateSync(input).subarray(0, 10))));
console.log("raw stored", err(() => zlib.inflateRawSync(Buffer.from("Hello World!"))));
console.log("members", zlib.gunzipSync(Buffer.concat([zlib.gzipSync("ab"), zlib.gzipSync("cd")])).toString());
console.log("trailing zeros", zlib.gunzipSync(Buffer.concat([zlib.gzipSync("ab"), Buffer.alloc(8)])).toString());
console.log("unzip", zlib.unzipSync(zlib.deflateSync("x")).toString(), zlib.unzipSync(zlib.gzipSync("y")).toString());

// the options' checks
for (const o of [{ memLevel: 0 }, { memLevel: 1.5 }, { memLevel: "9" }, { strategy: 5 }, { strategy: NaN }, { level: 10 }, { windowBits: 7 }, { chunkSize: 8 }]) {
  console.log("options", JSON.stringify(o), err(() => zlib.createDeflate(o as any)));
}
console.log("gzip windowBits 8", err(() => zlib.createGzip({ windowBits: 8 })));
console.log("flush range", err(() => zlib.createDeflate().flush(9 as any)));
console.log("maxOutputLength", err(() => zlib.inflateSync(zlib.deflateSync(Buffer.alloc(1000)), { maxOutputLength: 100 })));

// the handle's checks
{
  const d = zlib.createDeflate() as any;
  const h = d._handle;
  const out = Buffer.alloc(64);
  console.log("flush arg", err(() => h.writeSync(99, input, 0, 4, out, 0, 64)));
  console.log("in bounds", err(() => h.writeSync(0, input, 0, 100, out, 0, 64)));
  console.log("out bounds", err(() => h.writeSync(0, input, 0, 4, out, 60, 64)));
  console.log("in type", err(() => h.writeSync(0, "abc", 0, 3, out, 0, 64)));
  h.close();
  console.log("closed", err(() => h.writeSync(0, input, 0, 4, out, 0, 64)));
  console.log("closed reset", err(() => h.reset()));
}

// bytesWritten and the write callbacks, a flush after each byte
{
  const c = zlib.createDeflate();
  const parts: Buffer[] = [];
  c.on("data", (d: Buffer) => parts.push(d));
  const ended = new Promise<void>(r => c.on("end", () => r()));
  for (const b of input) {
    await new Promise<void>(r => c.write(Buffer.from([b]), () => c.flush(() => r())));
  }
  await new Promise<void>(r => c.end(() => r()));
  await ended;
  console.log("bytesWritten", c.bytesWritten, "bytesRead", (c as any).bytesRead);
  const d = zlib.createInflate();
  const got: Buffer[] = [];
  d.on("data", (x: Buffer) => got.push(x));
  const dend = new Promise<void>(r => d.on("end", () => r()));
  d.end(Buffer.concat([...parts, Buffer.from("extra")]));
  await dend;
  console.log("inflated", Buffer.concat(got).toString() === input.toString(), "consumed", d.bytesWritten, "of", Buffer.concat(parts).length + 5);
}

// reset() while a write is in progress, then after it
{
  const z = zlib.createDeflate();
  let done = false;
  z.on("data", () => {});
  z.write(Buffer.alloc(1 << 16), () => (done = true));
  console.log("reset in flight", err(() => z.reset()));
  await new Promise(r => setImmediate(r));
  await new Promise(r => setImmediate(r));
  console.log("written", done, "reset after", err(() => z.reset()));
}

// params() after a buffered writeSync keeps the pending input
{
  const d = zlib.createDeflate({ level: 0 }) as any;
  const h = d._handle;
  const ws = d._writeState;
  const data = Buffer.alloc(1024, 97);
  const out1 = Buffer.alloc(4096);
  h.writeSync(zlib.constants.Z_NO_FLUSH, data, 0, data.length, out1, 0, out1.length);
  const head = Buffer.from(out1.subarray(0, out1.length - ws[0]));
  out1.buffer.transfer();
  h.params(1, 0);
  const out2 = Buffer.alloc(4096);
  h.writeSync(zlib.constants.Z_FINISH, null, 0, 0, out2, 0, out2.length);
  const tail = out2.subarray(0, out2.length - ws[0]);
  console.log("params", head.length, zlib.inflateSync(Buffer.concat([head, tail])).equals(data));
}

// flush(kind): a numeric string, a BigInt
for (const kind of ["2", 2n, "none" as any]) {
  const g = zlib.createGzip();
  const chunks: Buffer[] = [];
  g.on("data", (c: Buffer) => chunks.push(c));
  g.write("hello");
  console.log("flush", typeof kind, err(() => g.flush(kind, () => {})));
  await new Promise(r => setImmediate(r));
  await new Promise(r => setImmediate(r));
  console.log("flushed", zlib.gunzipSync(Buffer.concat(chunks), { finishFlush: zlib.constants.Z_SYNC_FLUSH }).toString());
  g.destroy();
}

// Bun's one-shot functions' options
for (const level of [-1, 13]) console.log("libdeflate level", level, err(() => Bun.gzipSync(input, { library: "libdeflate", level })));
console.log("zlib level 12", err(() => Bun.gzipSync(input, { library: "zlib", level: 12 })));
console.log("level 12", Bun.gunzipSync(Bun.gzipSync(input, { library: "libdeflate", level: 12 })).length);
console.log("memLevel", err(() => Bun.deflateSync(input, { memLevel: 10 })), hex(Bun.deflateSync(input, { memLevel: 1 })) === hex(zlib.deflateRawSync(input, { memLevel: 1 })));
console.log("libdeflate ignores", hex(Bun.deflateSync(input, { library: "libdeflate", strategy: 2 })) === hex(Bun.deflateSync(input, { library: "libdeflate" })));

// the compressed output's kinds
console.log("brotli", zlib.brotliDecompressSync(zlib.brotliCompressSync(input)).equals(input), "zstd", zlib.zstdDecompressSync(zlib.zstdCompressSync(input)).equals(input));
// the real libraries (google/brotli 1.1.0, facebook/zstd 1.5.7 through clib): their own bytes, round trips, and their errors
console.log("brotli hello", hex(zlib.brotliCompressSync("hello")), zlib.brotliDecompressSync(zlib.brotliCompressSync("hello")).toString());
const text = Buffer.from("the quick brown fox jumps over the lazy dog. ".repeat(40));
const br = zlib.brotliCompressSync(text, { params: { [zlib.constants.BROTLI_PARAM_QUALITY]: 5 } });
console.log("brotli text", br.length < text.length / 4, zlib.brotliDecompressSync(br).equals(text), err(() => zlib.brotliDecompressSync(Buffer.from("not brotli at all, really"))));
console.log("brotli corrupt", err(() => zlib.brotliDecompressSync(Buffer.concat([br.subarray(0, 20), Buffer.alloc(8, 0xff), br.subarray(28)]))));
console.log("brotli truncated", err(() => zlib.brotliDecompressSync(br.subarray(0, br.length - 2))));
console.log("brotli bad param", err(() => zlib.brotliCompressSync("x", { params: { 10: 1 } })), err(() => zlib.brotliDecompressSync(br, { params: { 5: 1 } })));
const zs = zlib.zstdCompressSync(text, { params: { [zlib.constants.ZSTD_c_compressionLevel]: 9 } });
console.log("zstd hello", hex(zlib.zstdCompressSync("hello hello hello hello, zlib")));
console.log("zstd text", zs.length < text.length / 4, zlib.zstdDecompressSync(zs).equals(text), Bun.zstdDecompressSync(Bun.zstdCompressSync(text, { level: 19 })).equals(text));
console.log("zstd levels", Bun.zstdCompressSync(text, { level: 1 }).length, Bun.zstdCompressSync(text, { level: 19 }).length, hex(Bun.zstdCompressSync("hello", { level: 3 })));
console.log("zstd bad data", err(() => zlib.zstdDecompressSync(Buffer.from("not zstd at all, really"))));
console.log("zstd corrupt", err(() => zlib.zstdDecompressSync(Buffer.concat([zs.subarray(0, zs.length - 10), Buffer.alloc(10, 0xff)]))));
// WHATWG's CompressionStream and DecompressionStream over the same codecs: zlib's bytes (not Go's), the libraries' both ways, their errors
const cstream = async (f: any, data: any) => Buffer.from(await new Response(new Blob([data]).stream().pipeThrough(new CompressionStream(f))).arrayBuffer());
const dstream = async (f: any, data: any) => Buffer.from(await new Response(new Blob([data]).stream().pipeThrough(new DecompressionStream(f))).arrayBuffer());
console.log("streams zlib", (await cstream("gzip", text)).equals(zlib.gzipSync(text)), (await cstream("deflate", text)).equals(zlib.deflateSync(text)), (await cstream("deflate-raw", text)).equals(zlib.deflateRawSync(text)));
console.log("streams libs", (await dstream("brotli", br)).equals(text), (await dstream("zstd", zs)).equals(text), (await dstream("brotli", await cstream("brotli", text))).equals(text), (await dstream("zstd", await cstream("zstd", text))).equals(text));
for (const [f, bad] of [["brotli", Buffer.concat([br.subarray(0, 20), Buffer.alloc(8, 0xff), br.subarray(28)])], ["brotli", br.subarray(0, br.length - 2)], ["zstd", Buffer.from("not zstd at all, really")], ["zstd", Buffer.concat([zs, Buffer.from([1, 2, 3, 4])])], ["brotli", Buffer.concat([br, Buffer.from([1])])]] as const) {
  console.log("stream error", f, await dstream(f, bad).then(() => "no error", (e: any) => e.name + " " + e.code));
}
console.log("brotli flush", err(() => (zlib.createBrotliCompress() as any)._handle.writeSync(9, input, 0, 4, Buffer.alloc(64), 0, 64)));
console.log("crc32", zlib.crc32("hello"), zlib.crc32(Buffer.from("world"), zlib.crc32("hello")));

// the clock (SPEC §17.4): Date.now and performance.now advance in real time while JavaScript runs, so a busy wait ends
{
  const s = Date.now();
  const p = performance.now();
  let n = 0;
  while (Date.now() - s < 30 && n < 3_000_000) n++;
  console.log("busy wait", Date.now() - s >= 30, performance.now() - p >= 29);
}
