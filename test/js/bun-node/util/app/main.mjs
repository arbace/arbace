// node:util (doc/js/SPEC.md §17.2's JS10.4): inspect, format, promisify, callbackify, types, isDeepStrictEqual,
// inherits, TextEncoder.
import util from "node:util";
import { types } from "node:util";
const o = { a: 1, b: "x'y", c: [1, 2, { d: new Map([["k", { deep: { er: 1 } }]]) }], e: new Set([1, "two"]), f() {}, g: class A {}, h: null, i: undefined, [Symbol("s")]: 2n };
o.self = o;
console.log(util.inspect(o));
console.log(util.inspect({ a: { b: { c: { d: 1 } } } }, { depth: 0 }), util.inspect("str"), util.inspect([1, , 3]), util.inspect(-0), util.inspect(new Array(3)));
console.log(util.inspect({ long1: "aaaaaaaaaaaaaaaaaaaaa", long2: "bbbbbbbbbbbbbbbbbbbbbbbb", long3: "cccccccccccccccccccccccc" }));
console.log(util.inspect(Promise.resolve(4)), util.inspect(new Promise(() => {})), util.inspect(new Date(0)), util.inspect(/a/g), util.inspect(Object.create(null)));
class Foo { constructor() { this.x = 1 } [util.inspect.custom]() { return "Foo!" } }
class Bar { constructor() { this.y = [1, 2] } }
console.log(util.inspect(new Foo()), util.inspect(new Bar()), util.inspect(new Uint8Array([1, 2])), util.inspect([[[[1]]]]), util.inspect(new Error("boom")).split("\n")[0]);
console.log(util.format("%s=%d %i %f %j %o %%", "x", 42.5, 42.5, "1.5", { a: 1 }, [1]), util.format("a", "b", 3), util.format("%s", null, undefined));
const p = util.promisify((x, cb) => setTimeout(() => cb(null, x * 2), 10));
console.log(await p(21));
const failing = util.promisify((cb) => cb(new Error("nope")));
await failing().catch((e) => console.log("rejected:", e.message));
util.callbackify(async (x) => x + 1)(1, (err, v) => console.log("callbackify:", err, v));
console.log(util.isDeepStrictEqual({ a: [1, { b: 2 }] }, { a: [1, { b: 2 }] }), util.isDeepStrictEqual([1], ["1"]), util.isDeepStrictEqual(new Set([1, 2]), new Set([2, 1])));
console.log(types.isPromise(Promise.resolve()), types.isProxy(new Proxy({}, {})), types.isDate(new Date()), types.isRegExp(/x/), types.isTypedArray(new Int8Array(1)), types.isAsyncFunction(async () => {}), types.isGeneratorFunction(function* () {}), types.isBoxedPrimitive(Object(1)));
function Animal() {} function Dog() {} util.inherits(Dog, Animal); console.log(new Dog() instanceof Animal, Dog.super_ === Animal);
console.log(Array.from(new util.TextEncoder().encode("é")), util.types.isUint8Array(new util.TextEncoder().encode("")));
console.log(util.getSystemErrorName(-2), util.stripVTControlCharacters("\u001b[31mred\u001b[39m"), util.toUSVString("a\ud800b"));
