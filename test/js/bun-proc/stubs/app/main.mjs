// The builtins JS10.3 answers for Bun's harness: bun:jsc's measures, bun:internal-for-testing's two probes, node:process, and
// the pending modules (importable; each export refuses when called, naming the slice; node:net provided since JS10.13, its
// isIP answering); structuredClone and queueMicrotask.
import { heapStats, gc, fullGC, serialize } from "bun:jsc";
import { execSync, spawnSync, ChildProcess } from "node:child_process";
import * as cp from "child_process";
import { isIP } from "node:net";
import { dlopen } from "bun:ffi";
import { isASANEnabled, crash_handler } from "bun:internal-for-testing";
import proc, { platform } from "node:process";
import { createRequire } from "node:module";
const require = createRequire(import.meta.url);
const hs = heapStats();
console.log("heapStats", Object.keys(hs).join(" "), hs.heapSize > 0, hs.objectCount > 0, typeof gc(), typeof fullGC());
console.log("internal", isASANEnabled(), crash_handler.getFeatureData().is_canary);
console.log("process", proc === process, platform, require("process") === process, require("node:process").platform);
console.log("ChildProcess.prototype", typeof ChildProcess.prototype, cp.execSync === execSync, require("child_process").spawnSync === spawnSync);
for (const [name, f] of [["execSync", () => execSync("ls")], ["spawnSync", () => spawnSync("ls")], ["new ChildProcess", () => new ChildProcess()],
  ["isIP", () => isIP("1.2.3.4")], ["dlopen", () => dlopen("libc.so.6", {})], ["serialize", () => serialize(1)]]) {
  try { f(); console.log(name, "did not refuse"); } catch (e) { console.log(name, e.code, e.message); }
}
const original = { d: new Date(0), m: new Map([[1, { s: new Set([2]) }]]), u: new Uint8Array([1, 2]), e: new RangeError("r"), n: [1, , 3] };
original.self = original;
const copy = structuredClone(original);
console.log("structuredClone", copy !== original, copy.self === copy, copy.d instanceof Date, copy.d.getTime(), copy.m.get(1).s.has(2),
  copy.u[1], copy.e instanceof RangeError, copy.e.message, 1 in copy.n, copy.n.length);
for (const bad of [() => 1, Symbol("s"), new WeakMap(), Promise.resolve()]) {
  try { structuredClone(bad); console.log("cloned"); } catch (e) { console.log("structuredClone refuses", e.name); }
}
try { queueMicrotask(1); } catch (e) { console.log("queueMicrotask refuses", e.name); }
queueMicrotask(() => console.log("microtask ran"));
