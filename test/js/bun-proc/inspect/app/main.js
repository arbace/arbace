// Bun.inspect and console.log's formatting as Bun prints them (JS10.3; docs/runtime/console.mdx, docs/runtime/utils.mdx).
class Foo { constructor() { this.a = 1; } method() {} }
class Bar extends Foo {}
const holes = [1, , , 4];
holes.extra = "x";
const tagged = { [Symbol.toStringTag]: "Tagged", v: 1 };
const custom = { [Bun.inspect.custom]: () => "custom text" };
const getters = { get g() { return 1; }, set s(v) {}, get gs() { return 1; }, set gs(v) {} };
const rejected = Promise.reject(new Error("r"));
rejected.catch(() => {});
const circular = { name: "c" };
circular.self = circular;
const values = [
  "str", 42, -0, 1.5e300, 10n, true, null, undefined, Symbol("s"), Symbol(),
  [], [1, 2, 3], [[1, [2, [3, [4]]]]], Array.from({ length: 12 }, (_, i) => i), [{ a: 1 }, { b: 2 }], holes, new Array(5),
  {}, { a: 1, "b-c": 2, 3: 3 }, { nested: { deeper: { deepest: { x: 1 } } } }, Object.create(null), new Foo(), new Bar(),
  tagged, custom, getters, circular,
  function named() {}, () => {}, async function af() {}, function* gf() {}, async function* agf() {}, Foo, Bar, class {},
  new Map(), new Map([["k", 1], [{ o: 1 }, [2]]]), new Set(), new Set(["a", 1]), new WeakMap(), new WeakSet(),
  new Uint8Array([1, 2, 3]), new Float64Array(0), new ArrayBuffer(2), new Date(0), new Date(NaN), /re/gi,
  new String("boxed"), new Number(3), new Boolean(false), Object(5n),
  Promise.resolve(1), rejected, new Promise(() => {}), new TypeError("bad"), new Error(""),
  new Proxy({ p: 1 }, {}), (() => { const r = Proxy.revocable({}, {}); r.revoke(); return r.proxy; })(),
  [new Map([[1, 2]]).keys(), new Set([1]).values()],
];

for (const v of values) console.log(Bun.inspect(v));
console.log("depth", Bun.inspect({ a: { b: { c: { d: 1 } } } }, { depth: 0 }), Bun.inspect({ a: { b: { c: { d: 1 } } } }, { depth: Infinity }));
console.log("top-level string", "raw", 1, "two");
console.log("%s|%d|%i|%f|%j|%o|%O|%c|%%|%x", "s", "42.9", -0.5, "1.5", { j: [1] }, [1], { o: 1 }, "css");
console.log("%d %d %i %d %i %d %d %d %i %d", 1n, Infinity, 4.127888538432189e22, 5e-7, 5e-324, -8.5e-12, Number.MAX_VALUE, 2 ** 60, 1e20, -1e20); // Bun's src/jsc/ConsoleObject.rs 2462-2481
console.log("%s %s", "only one");
console.log("100%", "not a format");
console.dir({ a: { b: { c: {} } } }, { depth: 0 });
console.group("group");
console.log("indented");
console.groupEnd();
console.log("not indented");
console.count();
console.count("x");
console.count();
console.countReset();
console.count();
console.write("written", " raw\n");
