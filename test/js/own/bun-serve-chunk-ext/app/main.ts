// A chunk's extensions (RFC 9112 §7.1.1) are dropped, and held to 16 KiB a chunk, node's and Bun's limit: a client that sends
// more is answered 413 and its connection closed, though its body is of two bytes (maxRequestBodySize never counts the
// extensions); extensions under the limit on every chunk are taken, however many chunks there are. Bun.serve and node:http's
// server, in one write and split. A chunk's size is held too: no more digits than a size has, in Bun.serve no blank after it.
import net from "node:net";
import { createServer } from "node:http";

let handled = 0;
using server = Bun.serve({ port: 0, async fetch(req) {
  try { const t = await req.text(); handled++; return new Response("n=" + t.length); } catch { return new Response("", { status: 500 }); }
} });
const node = createServer((req, res) => {
  let n = 0;
  req.on("data", d => (n += d.length)).on("end", () => { handled++; res.end("n=" + n); }).on("error", () => {});
});
await new Promise<void>(r => node.listen(0, "127.0.0.1", r));
const servers: [string, number][] = [["Bun.serve", server.port!], ["node:http", (node.address() as net.AddressInfo).port]];

async function send(port: number, pieces: string[]): Promise<string> {
  return await new Promise(resolve => {
    let out = "";
    const c = net.connect(port, "127.0.0.1", async () => {
      c.setNoDelay(true);
      for (const p of pieces) { if (c.destroyed) return; c.write(Buffer.from(p, "latin1")); await Bun.sleep(5); }
    });
    c.on("data", d => (out += d.toString("latin1")));
    c.on("error", () => {});
    c.on("close", () => resolve((out.match(/^HTTP\/1\.1 (\d{3})/)?.[1] ?? "none") + " " + (out.match(/n=\d+/)?.[0] ?? "-")));
  });
}
const head = "POST / HTTP/1.1\r\nHost: h\r\nConnection: close\r\nTransfer-Encoding: chunked\r\n\r\n";
const ext = (n: number) => ";" + "e".repeat(n - 1);
const K = 1024, end = "0\r\n\r\n";
const cases: [string, string[]][] = [
  ["16 KiB on one chunk", [head + "2" + ext(16 * K) + "\r\nhi\r\n" + end]],
  ["16 KiB and a byte", [head + "2" + ext(16 * K + 1) + "\r\nhi\r\n" + end]],
  ["20 KiB in 4 writes, the line never ended", [head + "2;", "e".repeat(8 * K), "e".repeat(8 * K), "e".repeat(4 * K)]],
  ["20 KiB on the second chunk", [head + "2\r\nhi\r\n2" + ext(20 * K) + "\r\nhi\r\n" + end]],
  ["20 KiB on the last chunk", [head + "2\r\nhi\r\n0" + ext(20 * K) + "\r\n\r\n"]],
  ["8 KiB on each of 10 chunks", [head + ("1" + ext(8 * K) + "\r\nA\r\n").repeat(10) + end]],
  ["1 byte on each of 2000 chunks", [head + "1;\r\nA\r\n".repeat(2000) + end]],
  ["a size of 14 digits and more", [head + "100000000000000000002\r\nhi\r\n" + end]],
  ["zeros before a size", [head + "0000000000000000000002\r\nhi\r\n" + end]],
];
for (const [name, pieces] of cases) {
  for (const [who, port] of servers) console.log(name + ":", who, await send(port, pieces));
}
console.log("a blank after the size: Bun.serve", await send(server.port!, [head + "2 ;a\r\nhi\r\n" + end]));
console.log("handled:", handled);
node.close();
