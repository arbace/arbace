// JS11.4 slice STR (Bun's streams.test.js): a direct stream's pull() and its end as its readers and its whole consumers see them, the
// close(reason) hook, what Bun's consumers take at once, readMany, the lists' limits, a Blob's pieces, the child's stdin, and the web
// streams of node:stream. Each part is a line or more; the controls' faults bring each rule's absence back.
import { Readable, Writable, Duplex, Transform } from "node:stream";
const tick = () => new Promise<void>(r => setImmediate(r));
const text = (v: any): string => (typeof v === "string" ? v : new TextDecoder().decode(v));
const show = (e: any) => `${e.name}${e.code ? " " + e.code : ""}: ${e.message}`;
const direct = (pull: any, close?: any) => new ReadableStream({ type: "direct", pull, close } as any);
const caught = (f: () => any): Promise<any> => {
  try {
    return Promise.resolve(f()).catch((e: any) => "rejects " + show(e));
  } catch (e) {
    return Promise.resolve("throws " + show(e));
  }
};

// a direct stream through a reader: pull() for each read, not while the promise it gave is pending
{
  let pulls = 0;
  const s = direct(async (c: any) => {
    pulls++;
    c.write("a" + pulls);
    await tick();
    c.write("b" + pulls);
    if (pulls === 2) c.close();
  });
  const r = s.getReader(), got: string[] = [];
  for (;;) {
    const { done, value } = await r.read();
    if (done) break;
    got.push(text(value));
  }
  console.log("reader:", got.join(","), "pulls", pulls);
}
// close() in pull()'s synchronous part takes effect when it returns: the calls after it are nothing, a throw wins
console.log("write after close:", await Bun.readableStreamToText(direct((c: any) => { c.write("x"); c.close(); console.log("late write", c.write("y")); })));
console.log("throw after close:", await caught(() => Bun.readableStreamToText(direct((c: any) => { c.write("x"); c.close(); throw new Error("thrown after close"); }))));
// unlocked at its end, though pull() goes on
{
  let free: any;
  const s = direct(async (c: any) => { c.write("done"); c.end(); await new Promise(r => (free = r)); });
  console.log("ended:", await Bun.readableStreamToText(s), "locked", s.locked);
  free();
}
// the close(reason) hook: once, with the error of error(), close(error) and pull()'s own failure, with nothing at a clean end
{
  const reasons: string[] = [];
  const hook = (r: any) => void reasons.push(r === undefined ? "clean" : r.message);
  await caught(() => Bun.readableStreamToText(direct((c: any) => c.close(), hook)));
  await caught(() => Bun.readableStreamToText(direct((c: any) => c.close(new Error("close(e)")), hook)));
  await caught(() => Bun.readableStreamToText(direct((c: any) => c.error(new Error("error(e)")), hook)));
  await caught(() => Bun.readableStreamToText(direct(() => { throw new Error("thrown"); }, hook)));
  await caught(() => Bun.readableStreamToText(direct(async () => { await tick(); throw new Error("rejected"); }, hook)));
  console.log("hook:", reasons.join(", "));
}
// the chunks as they were written
console.log("array:", JSON.stringify(await Bun.readableStreamToArray(direct((c: any) => { c.write("1"); c.write("2"); c.close(); }))));

// what is at hand is taken at the call
{
  const full = (...chunks: any[]) => new ReadableStream({ start(c) { for (const x of chunks) c.enqueue(x); c.close(); } });
  console.log("at hand:", Bun.peek.status(Bun.readableStreamToBytes(full(new Uint8Array(2), "é"))), Bun.peek.status(full("a", "b").text()));
  const used = full("a");
  await used.text();
  console.log("used:", await caught(() => used.text()), "|", await caught(() => Bun.readableStreamToBytes(used)));
  const held = full("a");
  held.getReader();
  console.log("locked:", await caught(() => held.text()));
  const gone = new Uint8Array(3);
  structuredClone(gone.buffer, { transfer: [gone.buffer] });
  console.log("detached:", await caught(() => Bun.readableStreamToBytes(full(new Uint8Array(1), gone))));
}
// readMany: the queue at once, in a promise only when it is empty
{
  let pulls = 0;
  const s = new ReadableStream({ pull(c) { if (++pulls <= 6) c.enqueue("c" + pulls); else c.close(); } });
  const r: any = s.getReader(), wakes: string[] = [];
  for (;;) {
    const m = await r.readMany();
    if (m.done) break;
    wakes.push(m.value.join("+"));
  }
  const q: any = new ReadableStream({ start(c) { c.enqueue("x"); c.enqueue("y"); } }, { highWaterMark: 4 }).getReader();
  console.log("readMany:", wakes.join(" "), JSON.stringify(q.readMany()));
}
// an iterator's return() called in a pull() waits for the next() it runs in
{
  let it: any, phase = 0, returned: any;
  const s = new ReadableStream({ pull(c) { if (++phase === 2) { returned = it.return("bye"); c.enqueue("x"); } else c.enqueue("first"); } }, { highWaterMark: 1 });
  it = (s as any).values();
  console.log("iterator:", JSON.stringify([await it.next(), await returned, await it.next()]));
}
// a constructor whose new.target's prototype is no object
{
  const bare: any = function () {};
  bare.prototype = 5;
  const q: any = Reflect.construct(CountQueuingStrategy, [{ highWaterMark: 2 }], bare);
  console.log("new.target:", q instanceof CountQueuingStrategy, q.highWaterMark, Reflect.construct(ReadableStream, [], bare) instanceof ReadableStream);
}
// a Blob's stream in Bun's pieces
for (const [n, chunk] of [[300000, 1000], [300000, undefined], [3 << 20, undefined], [3 << 20, 1000]] as any) {
  const sizes: number[] = [];
  for await (const b of (new Blob([new Uint8Array(n)]) as any).stream(chunk)) sizes.push(b.length);
  console.log("blob", n, chunk, sizes.join(" "));
}
// a file that is not there fails getReader()
console.log("missing:", await caught(() => Bun.file("/tmp/missing").stream().getReader()));
// Bun.write of a stream whose pull() closes it with an error and throws another: the throw
console.log("write:", await caught(() => Bun.write("/tmp/out", new Response(direct((c: any) => { c.write("p"); c.close(new Error("closed with")); throw new Error("thrown after"); })))));
// an error a native callback makes has the frames of the functions that wait for it
{
  const server = Bun.serve({ port: 0, idleTimeout: 0, fetch: () => new Response(direct(async (c: any) => { c.write("part"); await c.flush(); await new Promise(() => {}); }), { headers: { "Content-Length": "1000" } }) });
  async function inner() {
    const it: any = (await fetch(server.url)).body![Symbol.asyncIterator]();
    await it.next();
    server.stop(true);
    await it.next();
  }
  async function outer() {
    await inner();
  }
  const e = await outer().catch(e => e);
  console.log("frames:", e.code, e.stack.includes("at async inner"), e.stack.includes("at async outer"));
}
// a child's stdin takes a direct stream by one pull(); its exit cancels the stream, which stays locked
{
  const child = (script: string, stdin: any) => Bun.spawn({ cmd: [process.execPath, "-e", script], stdin, stdout: "pipe", stderr: "inherit" });
  let pulls = 0;
  const p = child("process.stdout.write(await Bun.stdin.text())", direct(async (c: any) => { if (++pulls > 5) return c.close(); c.write("to "); await tick(); c.write("stdin"); }));
  console.log("stdin:", await p.stdout.text(), "pulls", pulls, "exit", await p.exited);
  let ctl: any;
  const gone = new TransformStream({ start(c) { ctl = c; } });
  const q = child("process.exit(3)", gone.readable);
  const code = await q.exited;
  for (let i = 0; i < 20 && ctl.desiredSize !== null; i++) await tick();
  console.log("gone:", code, ctl.desiredSize, gone.readable.locked, await caught(() => ctl.enqueue("late")));
}
// node:stream's adapters, both ways
{
  const seen: string[] = [];
  const slow = new Writable({ highWaterMark: 1, write(chunk, _e, cb) { seen.push(text(chunk)); setImmediate(cb); } });
  await direct(async (c: any) => { for (const x of ["1", "2", "3"]) await c.write(x); c.close(); }).pipeTo(Writable.toWeb(slow) as any);
  console.log("Writable.toWeb:", seen.join(","), slow.writableFinished);
  const kept: string[] = [];
  const w = (Writable as any).fromWeb(new WritableStream({ write(x: any) { kept.push(text(x)); }, close() { kept.push("close"); } }));
  w.write("a");
  w.end("b");
  await new Promise(r => w.on("close", r));
  console.log("Writable.fromWeb:", kept.join(","));
  const { readable, writable } = new TransformStream({ transform(x: any, c) { c.enqueue(text(x).toUpperCase()); } });
  const d = (Duplex as any).fromWeb({ readable, writable });
  d.end("shout");
  let out = "";
  for await (const x of d) out += text(x);
  const pair = (Duplex as any).toWeb(new Transform({ transform(x, _e, cb) { cb(null, text(x) + "!"); } }));
  const writer = pair.writable.getWriter();
  writer.write("pair");
  writer.close();
  console.log("Duplex:", out, text((await pair.readable.getReader().read()).value));
  const failing = Readable.fromWeb(direct((c: any) => c.close(new Error("source failed"))) as any);
  console.log("Readable.fromWeb:", await new Promise(r => failing.on("error", e => r(e.message)).resume()));
}
// a pipe's first read is made at the call
{
  const order: string[] = [];
  const s = new ReadableStream({ pull(c) { order.push("pull"); c.close(); } }, { highWaterMark: 0 });
  await tick();
  const p = s.pipeTo(new WritableStream());
  order.push("after");
  await p;
  console.log("pipe:", order.join(" "));
}
// the lists stop growing at the limit a test sets (Bun's lists of 16 bytes an entry in a queue, 8 a waiting read)
{
  const script = `
    let n = 0, k = 0;
    new ReadableStream({ start(c) { try { for (; n < 1e4; n++) c.enqueue(1); } catch (e) { console.log("queue", n, String(e)); } } }, { highWaterMark: 1e9 });
    const r = new ReadableStream().getReader();
    let full;
    for (; k < 1e4 && !full; k++) { r.read().catch(e => { full ??= e; }); await undefined; await undefined; }
    console.log("reads", k < 1e4, String(full));`;
  const p = Bun.spawn({ cmd: [process.execPath, "-e", script], env: { ...process.env, BUN_FEATURE_FLAG_SYNTHETIC_MEMORY_LIMIT: "4096" }, stdout: "pipe", stderr: "inherit" });
  console.log("limits:", (await p.stdout.text()).trim().replaceAll("\n", " | "));
}
process.exit(0);
