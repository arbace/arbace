// A socket of Bun.listen and Bun.connect buffers nothing (Bun's tcp.mdx, "Buffering"): write() takes what the connection takes now
// and tells how many bytes that was, and the drain handler is called once there is room again, so a program that writes faster than
// its peer reads neither blocks its loop nor loses a byte; end(data) sends the last bytes whole. bun:internal-for-testing's
// setSocketOptions makes the kernel's send buffer small, on the guest's own sockets alone.
import { setSocketOptions } from "bun:internal-for-testing";
import net from "node:net";

const SIZE = 12 << 20;
const payload = Buffer.alloc(SIZE);
for (let i = 0; i < SIZE; i++) payload[i] = (i * 31 + (i >> 8)) & 255;
const digest = (b: Uint8Array) => new Bun.CryptoHasher("md5").update(b).digest("hex");

let partial = 0, drains = 0, ticks = 0;
const done = Promise.withResolvers<void>();
let off = 0;
function push(s: any) {
  while (off < SIZE) {
    const n = s.write(payload, off, Math.min(1 << 20, SIZE - off));
    if (n < 0) return;
    off += n;
    if (n < Math.min(1 << 20, SIZE - off + n)) return void partial++;
  }
  s.end("the end");
  done.resolve();
}
using listener = Bun.listen({
  hostname: "127.0.0.1", port: 0,
  socket: {
    open(s) { setSocketOptions(s, 1, 32 << 10); push(s); },
    drain(s) { drains++; push(s); },
    data() {},
  },
});
// a client that does not read at first: the server's loop goes on meanwhile (they share it)
const chunks: Buffer[] = [];
const closed = Promise.withResolvers<void>();
const c = await Bun.connect({
  hostname: "127.0.0.1", port: listener.port,
  socket: { open(s) { s.pause(); }, data(_s, d) { chunks.push(d); }, close() { closed.resolve(); } },
});
for (let i = 0; i < 20; i++) { await Bun.sleep(1); ticks++; }
console.log("the loop goes on:", ticks, "the rest waits:", off < SIZE, "partial writes:", partial > 0);
c.resume();
await done.promise;
await closed.promise;
const got = Buffer.concat(chunks);
console.log("all came:", got.length === SIZE + 7, digest(got.subarray(0, SIZE)) === digest(payload), got.subarray(SIZE).toString());
console.log("a drain for each partial write:", drains === partial);

// setSocketOptions on the other kinds of socket, and its refusals
const why = (f: () => void) => { try { f(); return "set"; } catch (e: any) { return e.name; } };
const ns = net.connect(listener.port, "127.0.0.1");
console.log("connecting:", why(() => setSocketOptions(ns, 1, 4096)));
await new Promise(r => ns.once("connect", r));
console.log("node:net:", why(() => setSocketOptions(ns, 2, 4096)));
ns.destroy();
console.log("closed:", why(() => setSocketOptions(c, 1, 4096)), why(() => setSocketOptions(ns, 1, 4096)));
console.log("not a socket:", why(() => setSocketOptions({}, 1, 4096)), why(() => setSocketOptions(undefined, 1, 4096)), "option 3:", why(() => setSocketOptions(c, 3 as any, 1)));
using server = Bun.serve({ port: 0, fetch(req, s) { if (s.upgrade(req)) return; return new Response(); },
  websocket: { open(ws) { ws.send(why(() => setSocketOptions(ws, 1, 4096))); }, message() {} } });
const ws = new WebSocket("ws://127.0.0.1:" + server.port);
console.log("ServerWebSocket:", await new Promise(r => (ws.onmessage = e => r(e.data))), "WebSocket:", why(() => setSocketOptions(ws, 2, 4096)));
ws.close();
await new Promise(r => (ws.onclose = r));
listener.stop(true);
server.stop(true);
