// JS11.4 STALL (js/web/fetch/fetch-stream-cancel-leak.test.ts, "an abandoned fetch body stream is collected and its fetch is
// aborted"): a fetched body that nothing reads any more (its Response and its stream unreachable) is collected, and its transfer
// is aborted with it, as Bun aborts the fetch behind a collected body: the server's request signal fires. The connection's
// callbacks held the body's stream (its controller) before, so it was never collected and the server went on being pulled.
// - bodies dropped untouched, after res.body was read, and after one read with the lock released: each collected, its fetch
//   aborted;
// - a body still held is neither collected nor aborted, and reads to its end;
// - a body read to its end, then dropped, aborts nothing (its transfer is over);
// - a read that waits for a chunk keeps its body: a pending text() and a reader's pending read(), to which only their own reactions refer, are not
//   collected while the server is silent, with a Content-Length (the body taken whole) or without.
let aborted = 0, collected = 0;
const registry = new FinalizationRegistry(() => { collected++; });
using server = Bun.serve({
  port: 0,
  fetch(req) {
    req.signal.addEventListener("abort", () => aborted++);
    if (new URL(req.url).pathname === "/short") return new Response("short body");
    return new Response(new ReadableStream({ async pull(c) { await Bun.sleep(1); c.enqueue(new Uint8Array(64 * 1024)); } }));
  },
});
const N = 10;
async function settle() {
  for (let k = 0; k < 30; k++) { Bun.gc(true); await Bun.sleep(10); }
}
const shapes: [string, (res: Response) => Promise<unknown>][] = [
  ["untouched", async res => { registry.register(res.body!, ""); }],
  ["res.body read", async res => { const b = res.body!; registry.register(b, ""); }],
  ["one read, the lock released", async res => { const r = res.body!.getReader(); registry.register(res.body!, ""); await r.read(); r.releaseLock(); }],
];
for (const [name, shape] of shapes) {
  aborted = 0; collected = 0;
  for (let i = 0; i < N; i++) await (async () => { await shape(await fetch(server.url)); })();
  await settle();
  console.log(name + ":", "collected", collected >= N * 0.75 ? "most" : collected, "| aborted", aborted >= N * 0.75 ? "most" : aborted);
}
// held: neither collected nor aborted
aborted = 0; collected = 0;
const held = await fetch(server.url);
registry.register(held.body!, "");
await settle();
const reader = held.body!.getReader();
let got = 0;
for (let i = 0; i < 4; i++) got += (await reader.read()).value!.length;
console.log("held:", "collected", collected, "| aborted", aborted, "| read", got);
await reader.cancel();
await settle();
console.log("held, then cancelled: aborted", aborted);
// a body read whole, then dropped
aborted = 0;
await (async () => { console.log("short:", await (await fetch(server.url + "short")).text()); })();
await settle();
console.log("short, dropped after its end: aborted", aborted);
// waited for: nothing but the pending read refers to the body, and collections run meanwhile
aborted = 0;
const slow = Bun.listen({
  hostname: "127.0.0.1", port: 0,
  socket: {
    data(s, d) {
      const sized = d.toString().startsWith("GET /sized");
      s.write("HTTP/1.1 200 OK\r\n" + (sized ? "Content-Length: 6\r\n" : "Connection: close\r\n") + "\r\nab");
      setTimeout(() => s.write("cd"), 150);
      setTimeout(() => { s.write("ef"); if (!sized) s.end(); }, 300);
    },
  },
});
const done: string[] = [];
const at = "http://127.0.0.1:" + slow.port;
(async () => { done.push("text " + await (await fetch(at + "/")).text()); })();
(async () => { done.push("sized text " + await (await fetch(at + "/sized")).text()); })();
// reactions alone (no async function's frame, which the engine keeps): the pending read is all that leads to them
const step = (r: any, t: string): Promise<void> => r.read().then(({ value, done: end }: any) => {
  if (end) { done.push("reads " + t); return; }
  return step(r, t + new TextDecoder().decode(value));
});
for (let i = 0; i < N; i++) fetch(at + "/").then(res => { step(res.body!.getReader(), ""); });
for (let k = 0; k < 50 && done.length < N + 2; k++) { Bun.gc(true); await Bun.sleep(20); }
console.log("waited for:", done.filter(x => x.includes("text")).sort().join(" | "), "| reads", done.filter(x => x === "reads abcdef").length);
slow.stop(true);
// a transfer that has ended keeps neither its request nor its signal while its Response waits unread; the signal still aborts the body
{
  const { heapStats } = require("bun:jsc");
  const signals = () => heapStats().objectTypeCounts.AbortSignal ?? 0;
  await settle();
  const before = signals();
  const unread: Response[] = [];
  await (async () => { for (let i = 0; i < 20; i++) unread.push(await fetch(server.url + "short", { signal: new AbortController().signal })); })();
  const late = new AbortController();
  const one = await fetch(server.url + "short", { signal: late.signal });
  await settle();
  console.log("unread: signals kept", signals() - before <= 2, "| read", (await Promise.all(unread.map(r => r.text()))).filter(t => t === "short body").length);
  late.abort();
  console.log("aborted after its end:", await one.text().then(() => "read", e => e.name));
}
