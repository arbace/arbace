// JS11.4 STREAM (node:stream as Node 26 documents it): the Readable operators, compose, Duplex.from over a pair and a function,
// finished() on a WritableStream, the adapters' rules (a reader left early cancels the web source with an AbortError, a cancel
// that fails is no error, byte sizes, byte streams), pause() on a destroyed stream, a reader's one chunk a read, asyncDispose.
import { Readable, Writable, Duplex, Transform, PassThrough, compose, finished, promises, duplexPair } from "node:stream";

const tick = () => new Promise((r) => setImmediate(r));
const from = (...xs: any[]) => Readable.from(xs);
const fails = async (f: () => any) => {
  try {
    await f();
    return "no error";
  } catch (e: any) {
    return (e.code ?? e.name) + ": " + e.message;
  }
};

// operators
let running = 0, most = 0;
const slow = async (x: number) => {
  most = Math.max(most, ++running);
  await Bun.sleep(5 - x);
  running--;
  return x * 10;
};
console.log("map:", await from(1, 2, 3, 4).map(slow, { concurrency: 2 }).toArray(), "at most", most);
console.log("chain:", await from(1, 2, 3, 4, 5, 6).filter((x: number) => x % 2).flatMap((x: number) => [x, -x]).drop(1).take(3).toArray());
console.log("some, every, find, reduce:", await from(1, 2).some((x: number) => x > 1), await from(1, 2).every((x: number) => x > 1), await from(1, 2).find((x: number) => x > 1),
  await from(1, 2, 3).reduce((a: number, b: number) => a + b));
const seen: number[] = [];
await from(1, 2).forEach((x: number) => void seen.push(x));
console.log("forEach:", seen, "| empty reduce:", await fails(() => from().reduce((a: any) => a)));
console.log("a mapper's throw:", await fails(() => from(1).map(() => { throw new Error("no"); }).toArray()));

// compose and Duplex.from
const upper = () => new Transform({ transform(c, _e, cb) { cb(null, String(c).toUpperCase()); } });
const both = compose(upper(), async function* (src: any) { for await (const c of src) yield "<" + c + ">"; }, new PassThrough());
both.end("text");
console.log("compose:", String(Buffer.concat(await both.toArray())));
console.log("Readable.compose:", String(Buffer.concat(await from("a", "b").compose(upper()).toArray())));
const fn = Duplex.from(async function* (src: any) { for await (const c of src) yield c + 1; } as any);
fn.write(1);
fn.end(2);
console.log("Duplex.from(function):", await fn.toArray());
const r = new Readable({ read() {} }), w = new Writable({ write(_c, _e, cb) { cb(); } });
const pair = Duplex.from({ readable: r, writable: w } as any);
const errors: string[] = [];
for (const [n, s] of [["w", w], ["d", pair]] as [string, any][]) s.on("error", (e: any) => errors.push(n + " " + e.message));
r.destroy(new Error("gone"));
await tick();
console.log("a side's error reaches the other:", errors.sort());
const wrote: string[] = [];
await promises.pipeline(from("x", "y"), upper(), new WritableStream({ write(c) { wrote.push(String(c)); } }) as any);
console.log("pipeline into a WritableStream:", wrote);

// finished() on a WritableStream
const ws = new WritableStream({});
const over = new Promise((r) => finished(ws as any, r as any));
await ws.abort(new Error("ws-boom"));
console.log("finished(WritableStream):", (await over as any).message, "| already:", await fails(() => promises.finished(ws as any)));

// adapters
let reason: any;
const web = new ReadableStream({ start(c) { for (let i = 0; i < 6; i++) c.enqueue(new Uint8Array(1)); }, cancel(e) { reason = e; } });
const early = Readable.fromWeb(web as any);
for await (const _ of early) break;
await tick();
console.log("a reader left early:", reason?.name, reason?.code);
const bad = Readable.fromWeb(new ReadableStream({ cancel() { return Promise.reject(new Error("cancel")); } }) as any);
bad.destroy();
await new Promise((r) => bad.once("close", r));
console.log("a cancel that fails:", bad.errored);
const writer = Writable.toWeb(new Writable({ highWaterMark: 1024, write() {} })).getWriter();
void writer.write(new Uint8Array(4096));
console.log("toWeb counts bytes:", writer.desiredSize);
const byob = Readable.toWeb(from(new Uint8Array([1, 2, 3])), { type: "bytes" } as any).getReader({ mode: "byob" });
console.log("toWeb, bytes:", [...(await byob.read(new Uint8Array(9))).value!], (await byob.read(new Uint8Array(9))).done);

// the states
const p = new Readable({ read() {} });
p.resume();
p.destroy();
p.pause();
console.log("pause() once destroyed:", p.readableFlowing, p.isPaused());
const q = new Readable({ read() {} });
q.push("abc");
q.push("de");
console.log("a chunk a read:", String(q.read()), String(q.read()));
const z = new Readable({ read() {} });
const why = new Promise<any>((r) => z.once("error", r));
await (z as any)[Symbol.asyncDispose]();
console.log("asyncDispose:", (await why).code, "|", await fails(() => new Writable({ write() {} }).write("s", "buffer" as any)));
console.log("default high water mark:", new Readable().readableHighWaterMark, duplexPair({ highWaterMark: 3 })[0].writableHighWaterMark);
const calls: string[] = [];
const cbs = new Writable({ write(_c, _e, cb) { cb(); } });
cbs.write("1", () => calls.push("one"));
cbs.write("2", () => calls.push("two"));
await tick();
console.log("each write's callback:", calls);
