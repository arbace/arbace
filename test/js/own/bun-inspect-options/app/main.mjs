// Bun.inspect's options, as an object and by position, and what its formatter prints by default
// (Bun's documentation of Bun.inspect, its bun-inspect.test.ts and inspect.test.js).
const show = (label, v) => console.log(label + ": " + v.replaceAll("\x1b", "\\e"));

const v = { b: 1, a: "two", nested: { deeper: { deepest: { out: "of sight" } } }, list: [1, "x", null, undefined, true] };
show("defaults", Bun.inspect(v));
show("depth 1", Bun.inspect(v, { depth: 1 }));
show("depth 0", Bun.inspect({ o: {}, e: { x: 1 } }, { depth: 0 }));
show("by position", Bun.inspect(v, false, 1));
show("sorted", Bun.inspect(v, { sorted: true, depth: 0 }));
show("compact", Bun.inspect(v, { compact: true }));
show("colors", Bun.inspect({ n: 1, s: "a", u: undefined, z: null, b: false, f() {}, y: Symbol("q"), g: 10n }, { colors: true }));
show("colors by position", Bun.inspect([1, "a"], true, 2));
show("a number is the depth", Bun.inspect({ a: { b: { c: {} } } }, 1));
for (const bad of [{ depth: -1 }, { depth: "2" }, { depth: NaN }]) {
  try {
    show("bad depth", Bun.inspect(v, bad));
  } catch (e) {
    console.log("bad depth: " + e.name + ": " + e.message);
  }
}

// the kinds
class Point {
  constructor() { this.x = 1; }
  get length() { return 1; }
  static origin = 0;
  [Symbol.toStringTag] = "P";
}
show("class instance", Bun.inspect(new Point()));
show("class", Bun.inspect(class A extends Point {}));
show("promise", Bun.inspect([Promise.resolve(1), new Promise(() => {}), (() => { const p = Promise.reject(1); p.catch(() => {}); return p; })()]));
show("typed array", Bun.inspect({ u: new Uint8Array([1, 2, 3]), f: new Float64Array(2), b: new BigInt64Array(1) }));
show("map and set", Bun.inspect({ m: new Map([["k", { v: 1 }]]), s: new Set([1, [2]]), e: new Map(), w: new WeakMap() }));
show("holes", Bun.inspect([1, , , 4]));
show("hidden", Bun.inspect(Object.defineProperty({ seen: 1 }, "unlisted", { value: 2, enumerable: false })));
show("accessors", Bun.inspect({ get a() { return 1; }, set b(_) {}, get c() { return 1; }, set c(_) {} }));
const cycle = { name: "c" };
cycle.self = cycle;
show("cycle", Bun.inspect(cycle));
show("custom", Bun.inspect({ [Bun.inspect.custom](depth, options, inspect) { return "depth " + depth + ", " + inspect({ own: 1 }, { compact: true }); } }));

// the error's chain of causes is printed to the depth a caller names
let chain = null;
for (let i = 0; i < 20000; i++) chain = new Error("", { cause: chain });
try {
  Bun.inspect(chain, { depth: Infinity });
  console.log("chain: printed");
} catch (e) {
  console.log("chain: " + e.name);
}
// an enumerable Symbol.toStringTag of its own is listed only when nothing else is; console.dir's depth as an int32, modulo 2^16
console.log({ [Symbol.toStringTag]: "Tagged" }, { [Symbol.toStringTag]: "Tagged", a: 1 });
for (const depth of [Infinity, -Infinity, NaN, 1.2]) console.dir({ 1: { 2: { 3: 3 } } }, { depth });
