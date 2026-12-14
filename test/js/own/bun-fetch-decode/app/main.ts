// Bun's fetch client decoding a Content-Encoding (JS11.4 QD; Bun's fetch-gzip.test.ts): the list's one coding undone (identity
// items ignored, a stack or an unknown coding passed through raw), a decoder's failure the body read's error with Bun's name
// (ZlibError, BrotliDecompressionError, ZstdDecompressionError; fetch() itself resolved) and its line on stderr, a stream the
// body ended in the middle of such a failure too, gzip's members one after another while the next starts with its magic byte,
// a zlib stream held to the window its header declares, deflate read as zlib only when its first two bytes are a zlib header.
import net from "node:net";
import { gzipSync, deflateSync, deflateRawSync, brotliCompressSync, zstdCompressSync } from "node:zlib";

let next: { head: string; body: Buffer } = { head: "", body: Buffer.alloc(0) };
const server = net.createServer(sock => {
  sock.on("error", () => {});
  sock.once("data", () => sock.end(Buffer.concat([Buffer.from(next.head), next.body])));
});
await new Promise<void>(r => server.listen(0, "127.0.0.1", r));
const url = `http://127.0.0.1:${(server.address() as net.AddressInfo).port}/`;

async function get(enc: string, body: Buffer, framing: "length" | "close" = "length") {
  next = {
    head: `HTTP/1.1 200 OK\r\nContent-Encoding: ${enc}\r\nConnection: close\r\n` + (framing === "length" ? `Content-Length: ${body.length}\r\n` : "") + "\r\n",
    body,
  };
  const res = await fetch(url);
  try {
    return "ok " + Buffer.from(await res.arrayBuffer()).toString("latin1");
  } catch (e: any) {
    return "error " + e.code;
  }
}

const text = "The quick brown fox jumps over the lazy dog. ".repeat(40);
const plain = Buffer.from(text);
const corrupt = (b: Buffer) => { b = Buffer.from(b); for (let i = 2; i < 8; i++) b[i] ^= 0xff; return b; };
const half = (b: Buffer) => b.subarray(0, b.length >> 1);
const codecs: [string, (b: Buffer) => Buffer][] = [["gzip", gzipSync], ["deflate", deflateSync], ["br", brotliCompressSync], ["zstd", zstdCompressSync]];
for (const [enc, c] of codecs) {
  const whole = await get(enc, c(plain));
  console.log(enc, "whole:", whole === "ok " + text, "| corrupt:", await get(enc, corrupt(c(plain))), "| truncated:", await get(enc, half(c(Buffer.alloc(50000, "A"))), "close"), "| empty:", await get(enc, Buffer.alloc(0)));
}
for (const enc of ["identity, gzip", "gzip , identity", "X-GZIP"]) console.log(JSON.stringify(enc), (await get(enc, gzipSync(plain))) === "ok " + text);
for (const enc of ["gzip, br", "foobar"]) console.log(JSON.stringify(enc), "raw:", (await get(enc, Buffer.from("raw bytes"))));
const m2 = gzipSync(Buffer.from("SECOND"));
console.log("two members:", await get("gzip", Buffer.concat([gzipSync(Buffer.from("FIRST-")), m2])));
console.log("trailing garbage:", await get("gzip", Buffer.concat([gzipSync(Buffer.from("ONE")), Buffer.from("\r\ngarbage")])));
console.log("zero padding:", await get("gzip", Buffer.concat([gzipSync(Buffer.from("ONE")), Buffer.alloc(8)])));
const noise = Buffer.from(Array.from({ length: 4096 }, (_, i) => (i * 2654435761) >>> 24));
const lying = deflateSync(Buffer.concat([noise, noise]));
lying.set([0x18, 0x19]);
console.log("a zlib window smaller than its matches:", await get("deflate", lying));
console.log("raw deflate:", await get("deflate", deflateRawSync(Buffer.from("raw stream"))));
console.log("one byte 0x78:", await get("deflate", Buffer.from([0x78])));
server.close();
