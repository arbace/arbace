// JS10.14: the Bun runtime's leftovers, one line each: Bun.sliceAnsi and Bun.wrapAnsi, the timers' handles, performance,
// node:os's priorities, node:path's Bun spellings, Buffer's hex, events.once, node:buffer's resolveObjectURL.
import os from "node:os";
import path from "node:path";
import { once, EventEmitter } from "node:events";
import { resolveObjectURL } from "node:buffer";

const show = (s: string) => JSON.stringify(s);
const red = "\x1b[31mhello world\x1b[39m";
console.log("sliceAnsi:", show(Bun.sliceAnsi(red, 2, 7)));
console.log("sliceAnsi ellipsis:", show(Bun.sliceAnsi("abcdefgh", 0, 5, "…")));
console.log("sliceAnsi wide:", show(Bun.sliceAnsi("日本語テキスト", 1, 4)));
console.log("wrapAnsi:", show(Bun.wrapAnsi(red + " and more words", 8)));
console.log("wrapAnsi hard:", show(Bun.wrapAnsi("abcdefghij", 4, { hard: true })));

const t = setTimeout(() => {}, 50);
console.log("timeout:", t.constructor.name, t.hasRef(), t.unref().hasRef(), t.ref().hasRef(), typeof t[Symbol.toPrimitive](), t._destroyed);
clearTimeout(String(+t));
console.log("cleared by id string:", t._destroyed);
const im = setImmediate(() => {});
console.log("immediate:", im.constructor.name, im.hasRef());
clearImmediate(im);
try {
  new (t.constructor as any)();
} catch (e: any) {
  console.log("Timeout ctor:", e.code);
}

performance.mark("a");
performance.mark("b");
const m = performance.measure("ab", "a", "b");
console.log("performance:", typeof performance.now(), m.entryType, m.name, performance.getEntriesByType("mark").length, typeof performance.timeOrigin);
performance.clearMarks();
console.log("marks cleared:", performance.getEntriesByType("mark").length);

console.log("getPriority:", typeof os.getPriority(), os.getPriority(0) === os.getPriority());
try {
  os.setPriority(1, 25);
} catch (e: any) {
  console.log("setPriority range:", e.code);
}
try {
  os.getPriority(999999);
} catch (e: any) {
  console.log("getPriority pid:", e.name, e.code, e.info?.code);
}
console.log("os toPrimitive:", `${os.tmpdir}` === os.tmpdir(), `${os.release}` === os.release());

console.log("basename:", show(path.basename("a", "a")), show(path.basename("aaa/bbb", "bbb")), show(path.basename(".js", ".js")));
console.log("toNamespacedPath:", path.win32.toNamespacedPath("\\\\?\\foo"), path._makeLong === path.toNamespacedPath);
try {
  path.posix.resolve(undefined as any, "hi");
} catch (e: any) {
  console.log("resolve:", e.message);
}
console.log("String object:", path.posix.join(new String("/a") as any, "b"));
console.log("win32 parse dir:", path.win32.parse("C:\\x\\\\index").dir);

console.log("hex:", Buffer.from("\u0141", "hex").toString("hex"), Buffer.from("ab\u0100cd", "hex").toString("hex"));

console.log("once:", once.constructor.name);
const p = once(new EventEmitter(), "x", "bad" as any);
p.then(
  () => console.log("once resolved"),
  (e: any) => console.log("once rejected:", e.code),
);

const id = URL.createObjectURL(new Blob(["hi"]));
console.log("resolveObjectURL:", resolveObjectURL(id) instanceof Blob, resolveObjectURL(id + "x"));
URL.revokeObjectURL(id);
console.log("revoked:", resolveObjectURL(id));
