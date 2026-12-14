// JS11.4 slice last-M's behaviours, each against what Node's documentation states: util.inspect's column grouping of arrays of
// more than six entries (numbers and bigints right-aligned, a long array's "more items" entry apart, the entries of one line when
// they do not group), a typed array subclass's base tag (Foo(10) [BigInt64Array] [...]), a non-enumerable key's escapes, fs's
// realpath variants (fs.realpathSync and fs.realpath start from path.resolve(path) and report lstat; the .native variants and
// fs.promises.realpath leave the path to the system: "dir/../x" goes through dir's link, "file/" and "file/.." are ENOTDIR, ""
// is ENOENT), node:stream's addAbortSignal on WHATWG streams (the writable errored through its controller), and a
// DecompressionStream whose parked chunk is given up when the writable starts erroring (writer.abort(), addAbortSignal).
import fs from "node:fs";
import util from "node:util";
import { addAbortSignal } from "node:stream";

const out: string[] = [];
const say = (k: string, v: unknown) => out.push(k + ": " + v);
const sleep = (ms: number) => new Promise<string>((r) => setTimeout(() => r("hung"), ms));

// util.inspect's column grouping
say("30 numbers", "\n" + util.inspect(Array.from({ length: 30 }, (_, i) => i * 7)));
say("120 strings", "\n" + util.inspect(Array.from({ length: 120 }, (_, i) => "s" + i)));
say("7 long strings, no grouping", "\n" + util.inspect(Array.from({ length: 7 }, (_, i) => "item number " + i)));
say("6 numbers, one line", util.inspect([1, 2, 3, 4, 5, 6]));
say("nested", "\n" + util.inspect({ a: Array.from({ length: 12 }, (_, i) => i), b: "x" }));
say("BigInt64Array", "\n" + util.inspect(new BigInt64Array(10)));
class Foo extends BigInt64Array {}
say("subclass", "\n" + util.inspect(new Foo(10)));
say("compact false", "\n" + util.inspect([1, 2, 3, 4, 5, 6, 7], { compact: false }));
const hidden = {};
Object.defineProperty(hidden, "Non\nenumerable\tkey", { value: true });
say("hidden key", util.inspect(hidden, { showHidden: true }));

// inspect.colors: Node's table and its non-enumerable aliases
{
  const colors = util.inspect.colors;
  say("colors", [Object.keys(colors).includes("grey"), Object.keys(colors).includes("gray"), colors.grey === colors.gray,
    JSON.stringify(colors.blackBright), JSON.stringify(colors.bgRedBright), JSON.stringify(colors.faint)].join(" "));
}
// inspect: null limits, the sorted option over entries, the "__proto__" key, an object whose chain holds no constructor
say("maxStringLength null", util.inspect("a".repeat(200), { maxStringLength: null }).length);
say("sorted with symbols", util.inspect(Object.assign([3, 2, 1], { b: 2, a: 1, [Symbol("s")]: true }), { sorted: true }));
say("__proto__ key", util.inspect(JSON.parse('{"__proto__": {"a": 1}}')));
{
  const obj: any = { a: true };
  Object.setPrototypeOf(obj, Object.setPrototypeOf(function () {}, null));
  say("chain without constructor", util.inspect(obj));
  const arr: any = [1, 2];
  Object.setPrototypeOf(arr, Number.prototype);
  say("array with another prototype", util.inspect(arr));
}
// a colored stack: node_modules underlined, a core module's frame and the working directory faint
{
  const err = new Error("e");
  err.stack = "Error: e\n    at A.<anonymous> (/t/node_modules/foo/x.js:2:7)\n    at Module._compile (node:internal/modules/cjs/loader:827:30)";
  say("colored stack", JSON.stringify(util.inspect(err, { colors: true })));
}
// a prototype's properties are faint when colored
say("faint proto props", JSON.stringify(util.inspect({ __proto__: { abc: true } }, { showHidden: true, colors: true })));
// node:trace_events
{
  const te = await import("node:trace_events");
  const t = te.createTracing({ categories: ["fo", "ba"] });
  say("tracing", util.inspect({ t }, { depth: 0 }) + " " + util.inspect({ t }, { depth: 1 }) + " " + te.getEnabledCategories());
  t.enable();
  say("tracing enabled", te.getEnabledCategories() + " " + t.enabled);
  t.disable();
  say("tracing disabled", te.getEnabledCategories() + " " + t.enabled);
}

// realpath
const base = "/tmp/lastm-" + process.pid;
for (const [k, v] of Object.entries({ file: "", y: "", "dir/y": "", "dir/sub/x": "", "a\\b": "" })) {
  fs.mkdirSync((base + "/" + k).replace(/\/[^/]*$/, ""), { recursive: true });
  fs.writeFileSync(base + "/" + k, v);
}
fs.symlinkSync("dir/sub", base + "/link");
process.chdir(base);
const impls: [string, (p: string) => Promise<string>][] = [
  ["sync", async (p) => fs.realpathSync(p)],
  ["native", async (p) => fs.realpathSync.native(p)],
  ["promise", (p) => fs.promises.realpath(p)],
];
for (const p of ["a\\b", "w\\d/../file", "a\\..\\file", "file/", "file/..", "nope/../file", "link/../y", ""]) {
  const row: string[] = [];
  for (const [n, f] of impls) {
    try {
      row.push(n + "=" + (await f(p)).slice(base.length));
    } catch (e: any) {
      row.push(n + "=" + e.code + " " + e.syscall);
    }
  }
  say("realpath " + JSON.stringify(p), row.join(" "));
}

// addAbortSignal on a WHATWG writable and readable
{
  const c = new AbortController();
  const ws = new WritableStream();
  const w = ws.getWriter();
  addAbortSignal(c.signal, ws);
  c.abort();
  say("writable aborted", await w.closed.then(() => "closed", (e) => e.name));
  const c2 = new AbortController();
  const rs = new ReadableStream();
  const r = rs.getReader();
  addAbortSignal(c2.signal, rs);
  c2.abort();
  say("readable aborted", await r.read().then(() => "read", (e) => e.name));
  try {
    addAbortSignal(new AbortController().signal, {} as any);
  } catch (e: any) {
    say("not a stream", e.code);
  }
}

// a parked chunk is given up when the writable starts erroring
const bomb = new Uint8Array(1024 * 1024 * 3);
const gz = Bun.gzipSync(bomb);
async function parked(how: "abort" | "signal") {
  const ds = new DecompressionStream("gzip");
  const writer = ds.writable.getWriter();
  const reader = ds.readable.getReader();
  const write = writer.write(gz);
  const first = await reader.read();
  say(how + " first piece", first.value!.byteLength <= 65536);
  if (how === "abort") {
    await Promise.race([writer.abort(new Error("stop")), sleep(300)]);
  } else {
    const c = new AbortController();
    addAbortSignal(c.signal, ds.writable);
    c.abort();
  }
  say(how + " write settled", await Promise.race([write.then(() => "settled", () => "rejected"), sleep(300)]));
  say(how + " closed", await writer.closed.then(() => "closed", (e) => e.message || e.name));
  if (how === "abort") say("abort readable", await reader.read().then(() => "read", (e) => e.message));
}
await parked("abort");
await parked("signal");

// a close in flight wins over an abort: its flush is delivered in full
{
  const cs = new CompressionStream("gzip", { highWaterMark: 1024 });
  const writer = cs.writable.getWriter();
  const reader = cs.readable.getReader();
  const input = new Uint8Array(200000).map((_, i) => (i * 2654435761) >>> 24);
  await writer.write(input);
  const closed = writer.close();
  const first = await reader.read();
  const aborted = writer.abort(new Error("stop"));
  let total = first.value!.byteLength;
  for (;;) {
    const { value, done } = await reader.read();
    if (done) break;
    total += value.byteLength;
  }
  await closed;
  await aborted.catch(() => {});
  say("flush delivered whole", total > 1024);
}

fs.rmSync(base, { recursive: true });
console.log(out.join("\n"));
