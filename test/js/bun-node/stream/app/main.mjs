// node:stream and node:stream/promises (doc/js/SPEC.md §17.2's JS10.4): Readable, Writable, Duplex, Transform,
// PassThrough, pipeline, finished.
import { Readable, Writable, Duplex, Transform, PassThrough, finished, pipeline } from "node:stream";
import { pipeline as pipelineP, finished as finishedP } from "node:stream/promises";
const log = [];
const r = new Readable({ read() {} });
r.on("readable", () => { let c; while ((c = r.read()) !== null) log.push("read " + c); });
r.on("end", () => console.log(log.join(", ") + ", end"));
r.push("a"); r.push("b"); r.push(null);
await finishedP(r);
const w = new Writable({ highWaterMark: 3, write(c, e, cb) { setTimeout(cb, 1) } });
console.log(w.write("ab"), w.write("cd"), w.writableLength, w.writableNeedDrain);
w.on("drain", () => console.log("drain"));
await new Promise((res) => w.once("drain", res));
w.end("x"); await finishedP(w); console.log("finished writable", w.writableFinished);
const bad = new Readable({ read() { this.destroy(new Error("boom")) } });
finished(bad, (err) => console.log("finished:", err?.message));
bad.resume();
await new Promise((res) => setTimeout(res, 2));
const d = new Duplex({ read() { this.push("from duplex"); this.push(null) }, write(c, e, cb) { console.log("duplex got", c.toString()); cb() } });
d.on("data", (c) => console.log("duplex data", c.toString())); d.write("to duplex"); d.end();
await finishedP(d);
const om = new Readable({ objectMode: true, read() {} }); om.push({ a: 1 }); om.push(null);
for await (const o of om) console.log("object", JSON.stringify(o));
const up = new Transform({ transform(c, e, cb) { cb(null, c.toString().toUpperCase()) }, flush(cb) { cb(null, "!") } });
const out = [];
await pipelineP(Readable.from(["q", "r", "s"]), up, new PassThrough(), new Writable({ write(c, e, cb) { out.push(c.toString()); cb() } }));
console.log("pipeline", out.join(""));
let s = ""; for await (const x of Readable.from(["a", "b", "c"])) s += x; console.log("from", s);
const chunks = []; await pipelineP(Readable.from([Buffer.from("he"), Buffer.from("llo")]), async function* (src) { for await (const c of src) yield c.toString().length; }, async (src) => { for await (const n of src) chunks.push(n); });
console.log("generators", chunks.join(","));
pipeline(new Readable({ read() { this.destroy(new Error("source failed")) } }), new PassThrough(), (e) => console.log("pipeline error:", e.message));
await new Promise((res) => setTimeout(res, 2));
const rd = new Readable({ read() {} }); rd.setEncoding("utf8"); rd.push(Buffer.from([0xe2, 0x82])); rd.push(Buffer.from([0xac])); rd.push(null);
let txt = ""; rd.on("data", (c) => (txt += c)); await finishedP(rd); console.log("encoding", txt);
try { new Writable().write(null) } catch (e) { console.log(e.code) }
const wa = new Writable({ write(c, e, cb) { cb() } }); wa.end(); wa.write("late", (e) => console.log("write after end:", e.code)); wa.on("error", () => {});
await new Promise((res) => setTimeout(res, 2));
