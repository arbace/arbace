// JS11.4: a server that refuses a request while its client is still sending it closes its own side first and takes what still
// comes (RFC 9112 §9.6), so the client gets the answer: closed at once, the connection is reset and the 413 lost with it.
import { connect } from "node:net";
const server = Bun.serve({
  port: 0,
  maxRequestBodySize: 1024,
  async fetch(req) {
    try {
      for await (const _ of req.body!);
    } catch {}
    return new Response("read");
  },
});

// the client sends its whole request, much more than the limit, before it reads an answer
function send(head: string, body: Buffer): Promise<string> {
  return new Promise(resolve => {
    let got = "", error = "";
    const sock = connect(server.port!, "127.0.0.1");
    sock.on("error", e => { error = " " + (e as any).code; });
    sock.on("close", () => resolve(got.split("\r\n")[0] + error));
    sock.on("connect", () => {
      sock.pause();
      sock.write(head);
      let left = 40;
      const more = () => {
        if (left-- === 0) return void sock.resume();
        sock.write(body, () => setTimeout(more, 1));
      };
      more();
    });
    sock.on("data", d => { got += d.toString("latin1"); });
  });
}
const piece = Buffer.alloc(4096, "A");
const tally: Record<string, number> = {};
for (let i = 0; i < 8; i++) {
  const chunked = await send("POST / HTTP/1.1\r\nHost: a\r\nTransfer-Encoding: chunked\r\n\r\n", Buffer.concat([Buffer.from("1000\r\n"), piece, Buffer.from("\r\n")]));
  const length = await send("POST / HTTP/1.1\r\nHost: a\r\nContent-Length: 1000000\r\n\r\n", piece);
  const bad = await send("POST / HTTP/1.1\r\nHost: a\r\nContent-Length: x\r\n\r\n", piece);
  for (const [k, v] of [["chunked", chunked], ["length", length], ["malformed", bad]]) tally[k + ": " + v] = (tally[k + ": " + v] ?? 0) + 1;
}
for (const k of Object.keys(tally).sort()) console.log(k, tally[k]);

// a client that never closes its side does not hold the server's stop
const held = connect(server.port!, "127.0.0.1");
held.on("error", () => {});
held.write("POST / HTTP/1.1\r\nHost: a\r\nContent-Length: 1000000\r\n\r\n" + "A".repeat(2000));
await new Promise(resolve => held.once("data", resolve));
const t = performance.now();
await server.stop();
console.log("stopped at once:", performance.now() - t < 1000);
process.exit(0);
