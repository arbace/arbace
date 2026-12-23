// What a fetch holds of a body nobody reads, and what it lets go (JS11.4 CHUNKS; fetch-backpressure.test.ts): the reading stops at the
// stream's mark, 256 KiB, counted in bytes; a response collected with part of its body undelivered ends its connection, though all of
// its bytes have come, and no signal's listener keeps it; a body under the mark is taken whole and its connection used again; the end of what a live zstd body has
// flushed needs no further packet. And a loop that awaits one fs promise after another starves neither the sockets nor the timers.
import { heapStats } from "bun:jsc";
import { createServer } from "node:net";
import { stat } from "node:fs/promises";
import { constants, createZstdCompress, gzipSync } from "node:zlib";

const sockets = new Set<any>();
async function origin(answer: (s: any) => void) {
  let connections = 0, closed = 0;
  const srv = createServer(s => {
    connections++; sockets.add(s);
    s.on("error", () => {}); s.on("close", () => closed++); s.on("data", () => answer(s));
  });
  await new Promise<void>(r => srv.listen(0, "127.0.0.1", r));
  return { url: "http://127.0.0.1:" + (srv.address() as any).port + "/", connections: () => connections, closed: () => closed, close: () => srv.close() };
}
// until: one fs promise and one collection after another; false when ms went by first
async function until(f: () => boolean, ms = 4000) {
  for (const end = Date.now() + ms; !f(); ) {
    if (Date.now() > end) return false;
    await stat(import.meta.path);
    Bun.gc(true);
  }
  return true;
}

let rang = false;
setTimeout(() => (rang = true), 5);
console.log("a timer rings in a loop of fs promises:", await until(() => rang));

// 1 MiB in a few KB, whole with its head
const gz = gzipSync(Buffer.alloc(1 << 20, "alpha beta gamma "));
const whole = await origin(s => s.write(Buffer.concat([Buffer.from("HTTP/1.1 200 OK\r\nContent-Encoding: gzip\r\nContent-Length: " + gz.length + "\r\n\r\n"), gz])));
await (async () => { console.log("status", (await fetch(whole.url)).status); })();
console.log("collected unread, its connection closed:", await until(() => whole.closed() === 1));
// the signal's listener is all that refers to the Response, and only the transfer to the signal
const before = whole.closed();
await (async () => { const c = new AbortController(), r = await fetch(whole.url, { signal: c.signal }); c.signal.addEventListener("abort", () => console.log(r.status)); })();
console.log("a listener of its signal does not keep it:", await until(() => whole.closed() > before));
// and a signal only the fetch was given still ends the body's read
console.log("its signal alone:", await (async () => { const r = await fetch(whole.url, { signal: AbortSignal.timeout(50) }); await until(() => false, 120); return await r.bytes().then(() => "read", e => e.name); })());
// a Response kept past its body's arrival keeps no signal
const small = Bun.serve({ port: 0, hostname: "127.0.0.1", fetch: () => new Response("hello") }), kept: Response[] = [];
for (let i = 0; i < 20; i++) kept.push(await fetch(small.url, { signal: new AbortController().signal }));
console.log("signals let go with the transfers:", await until(() => (heapStats().objectTypeCounts.AbortSignal ?? 0) <= 2), await kept[7].text());
small.stop(true);
console.log("read after a wait:", await (async () => { const r = await fetch(whole.url); await until(() => false, 30); return (await r.bytes()).length === 1 << 20; })());
whole.close();

// a short body in 40 chunks is under the mark: it comes whole, unread, and its connection serves the next request
let sentWhole = 0; // the bodies the origin has written to the end: the 60 ms count from there, not from the request (a loaded host)
const short = await origin(s => { s.write("HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\n\r\n"); let n = 0; const f = () => { if (n++ < 40) s.write("5\r\nhello\r\n", () => setImmediate(f)); else s.write("0\r\n\r\n", () => { sentWhole++; }); }; f(); });
const held: Response[] = [];
for (let i = 0; i < 3; i++) { held.push(await fetch(short.url)); void held[i].body; await until(() => sentWhole > i); await Bun.sleep(60); }
console.log("unread short bodies:", short.connections(), "connection,", held.length, "held,", (await held[0].text()).length, "bytes");
short.close();

// a long one stops at the mark (and what the sockets between hold), and goes on when it is read
let sent = 0;
const LONG = 64 << 20;
const long = await origin(s => {
  s.write("HTTP/1.1 200 OK\r\nContent-Length: " + LONG + "\r\n\r\n");
  const piece = Buffer.alloc(1 << 16, 65);
  const push = () => { while (sent < LONG) { sent += piece.length; if (!s.write(piece)) return void s.once("drain", push); } };
  push();
});
const res = await fetch(long.url);
void res.body;
for (let last = -1; last !== sent; ) { last = sent; await Bun.sleep(50); }
console.log("a long body waits:", sent < LONG);
let got = 0;
for await (const c of res.body!) got += c.length;
console.log("and comes whole:", got === LONG);
long.close();

// two flushed messages of a zstd frame that stays open, in one packet: all of them are delivered
const z = createZstdCompress(), parts: Buffer[] = [];
z.on("data", d => parts.push(d));
for (const n of [100_000, 200_000]) {
  const b = Buffer.alloc(n);
  for (let i = 0; i < n; i += 40_009) b[i] = 1 + (i % 251);
  z.write(b);
  await new Promise<void>(r => z.flush(constants.ZSTD_e_flush, () => r()));
}
const wire = Buffer.concat(parts);
const live = await origin(s => s.write(Buffer.concat([Buffer.from("HTTP/1.1 200 OK\r\nContent-Encoding: zstd\r\nTransfer-Encoding: chunked\r\n\r\n" + wire.length.toString(16) + "\r\n"), wire, Buffer.from("\r\n")])));
const reader = (await fetch(live.url)).body!.getReader();
let total = 0;
while (total < 300_000) {
  const r = await Promise.race([reader.read(), Bun.sleep(2000)]);
  if (!r) break;
  total += r.value!.length;
}
console.log("a live zstd body's flushed bytes:", total);
await reader.cancel();
live.close();
for (const s of sockets) s.destroy();
