// node:zlib (doc/js/SPEC.md §17.2's JS10.4): deflate, gzip and their inverses, sync, callback, promisified and as
// streams; crc32; brotli and zstd, the libraries themselves (JS11.4 round 2: google/brotli 1.1.0 and facebook/zstd 1.5.7 through
// clib: their own bytes, and their own errors), so the round trips and the compressed lengths print.
import zlib from "node:zlib";
import { promisify } from "node:util";
const text = "hello hello hello hello, zlib";
const gz = zlib.gzipSync(text);
console.log(gz[0], gz[1], gz[2], zlib.gunzipSync(gz).toString(), zlib.unzipSync(gz).toString());
const df = zlib.deflateSync(text, { level: 9 });
console.log(df[0], zlib.inflateSync(df).toString(), zlib.unzipSync(df).toString(), zlib.inflateRawSync(zlib.deflateRawSync(text)).toString());
console.log(zlib.deflateSync(Buffer.alloc(10000)).length < 100, zlib.crc32("hello"), zlib.crc32("world", zlib.crc32("hello ")), zlib.crc32(""));
console.log((await promisify(zlib.gzip)("promised")).length > 10, (await promisify(zlib.gunzip)(gz)).toString().length);
await new Promise((r) => zlib.deflate("callback", (err, buf) => zlib.inflate(buf, (err2, out) => r(console.log("callback:", err, err2, out.toString())))));
for (const f of [() => zlib.inflateSync(Buffer.from("garbage")), () => zlib.gunzipSync(gz.subarray(0, 10)), () => zlib.inflateSync(df.subarray(0, df.length - 1)), () => zlib.brotliDecompressSync(Buffer.from([2, 0, 0, 0])), () => zlib.zstdDecompressSync(Buffer.from("garbage!")), () => zlib.deflateSync("x", { level: 12 })]) {
  try { f(); console.log("no error") } catch (e) { console.log(e.code, e.errno, e.message) }
}
const g = zlib.createGzip(); const parts = [];
g.on("data", (c) => parts.push(c));
g.on("end", () => console.log("stream:", zlib.gunzipSync(Buffer.concat(parts)).toString()));
g.write("str"); g.end("eam");
console.log(zlib.constants.Z_BEST_COMPRESSION, zlib.constants.Z_DATA_ERROR, zlib.codes.Z_BUF_ERROR, zlib.codes["-3"]);
const br = zlib.brotliCompressSync(text);
console.log("brotli:", [...zlib.brotliCompressSync("")].join(), br.length, zlib.brotliDecompressSync(br).toString(), (await promisify(zlib.brotliDecompress)(await promisify(zlib.brotliCompress)("promised"))).toString());
const zs = zlib.zstdCompressSync(text);
console.log("zstd:", [...zlib.zstdCompressSync("")].join(), zs.length, zlib.zstdDecompressSync(Buffer.concat([zs, zs])).toString());
