// The global Bun and the module bun (JS10.3): the members the layer provides, the ones a later slice provides (they refuse
// when called), the same objects through the module.
import * as bunModule from "bun";
import Bun2, { version, deepEquals, which } from "bun";
console.log("keys", Object.keys(Bun).join(" "));
console.log("module keys", Object.keys(bunModule).filter((k) => k !== "default").join(" "));
console.log("same", Bun2 === Bun, bunModule.default === Bun, version === Bun.version, deepEquals === Bun.deepEquals, Object.prototype.toString.call(Bun));
console.log("version", Bun.version, Bun.revision);
console.log("main", Bun.main, "argv", Bun.argv, Bun.argv === process.argv, "env", Bun.env.PATH);
console.log("which", which("tool"), which("data"), which("sh"), which("tool", { PATH: "/nowhere" }), which("./bin/tool", { cwd: "/app" }));
const t0 = Bun.nanoseconds();
Bun.sleepSync(3);
console.log("sleepSync", Bun.nanoseconds() - t0 >= 3e6, typeof t0, Number.isInteger(t0));
console.log("gc", Bun.gc(true), "unsafe", Bun.unsafe.gcAggressionLevel());
const order = [];
const slept = Bun.sleep(20).then(() => order.push("sleep 20"));
setTimeout(() => order.push("timer 10"), 10);
await slept;
await Bun.sleep(0);
console.log("sleep", order);
class Point { constructor(x) { this.x = x; } }
const cases = [
  [1, 1], [NaN, NaN], [0, -0], ["a", "a"], [{ a: 1 }, { a: 1 }], [{ a: undefined }, {}], [[1, , 3], [1, undefined, 3]],
  [new Point(1), { x: 1 }], [new Date(5), new Date(5)], [new Map([[1, { y: 2 }]]), new Map([[1, { y: 2 }]])],
  [new Set([1, 2]), new Set([2, 1])], [/a/g, /a/g], [new Uint8Array([1, 2]), new Uint8Array([1, 2])],
  [new Uint8Array([1]), new Int8Array([1])], [() => 1, () => 1], [Object.create(Date.prototype), new Date(0)],
];
for (const [a, b] of cases) console.log("deepEquals", Bun.inspect(a), Bun.inspect(b), Bun.deepEquals(a, b), Bun.deepEquals(a, b, true));
const cyc1 = { n: 1 }; cyc1.self = cyc1;
const cyc2 = { n: 1 }; cyc2.self = cyc2;
console.log("cycles", Bun.deepEquals(cyc1, cyc2), "skipProto", Bun.deepEquals(new Point(1), { x: 1 }, true, true));
for (const m of ["file", "write", "spawn", "spawnSync"]) {
  try { Bun[m](); } catch (e) { console.log("refused", m, e.code, e.message); }
}
