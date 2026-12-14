// node:assert's strict deep equality as Bun's tests check it (Node's comparisons.js, with Bun's constructor rule), its assertion messages
// (Node 24's line diff), and node:util's inspect and types over what the Bun tests pin down: a proxy shown without a trap, getters,
// hidden keys of typed arrays, numeric separators, null-prototype boxed values, the web streams' and URLSearchParams' own inspection.
import assert from "node:assert";
import util, { inspect, isDeepStrictEqual, types } from "node:util";

const msg = (f: () => unknown) => {
  try {
    f();
    return "no error";
  } catch (e: any) {
    return e.name + (e.code ? " [" + e.code + "]" : "") + ": " + String(e.message).split("\n").join("|");
  }
};
const show = (label: string, v: unknown) => console.log(label + ":", v);

// deepStrictEqual: constructors, boxed values, typed arrays, regexps, promises, cycles
class A {}
class B {}
show("class A vs class B", isDeepStrictEqual(new A(), new B()));
show("null proto vs {}", isDeepStrictEqual(Object.create(null), {}));
show("skipPrototype", (util.isDeepStrictEqual as any)(Object.create(null), {}, true));
show("boxed 1 vs boxed 2", isDeepStrictEqual(new Number(1), new Number(2)));
show("boxed string vs null-proto boxed", isDeepStrictEqual(new String("a"), Object.setPrototypeOf(new String("a"), null)));
show("regexp lastIndex", isDeepStrictEqual(Object.assign(/a/g, { lastIndex: 1 }), /a/g));
show("pending promises", isDeepStrictEqual(new Promise(() => {}), new Promise(() => {})));
show("same promise", (() => { const p = new Promise(() => {}); return isDeepStrictEqual(p, p); })());
show("Uint8Array vs Int8Array", isDeepStrictEqual(new Uint8Array([1]), new Int8Array([1])));
show("Map order-free", isDeepStrictEqual(new Map([[1, 2], [3, 4]]), new Map([[3, 4], [1, 2]])));
show("Set of objects", isDeepStrictEqual(new Set([{ a: 1 }]), new Set([{ a: 1 }])));
const cyc1: any = {}; cyc1.me = cyc1;
const cyc2: any = {}; cyc2.me = cyc2;
show("cycles", isDeepStrictEqual(cyc1, cyc2));
show("-0 vs 0", isDeepStrictEqual(-0, 0));
show("NaN", isDeepStrictEqual(NaN, NaN));
const detached = () => { const ab = new ArrayBuffer(4); const dv = new DataView(ab); structuredClone(ab, { transfer: [ab] }); return dv; };
show("detached DataView", msg(() => isDeepStrictEqual(detached(), new DataView(new ArrayBuffer(0)))));

// assertion messages
show("strictEqual", msg(() => assert.strictEqual(1, 2)));
show("deepStrictEqual", msg(() => assert.deepStrictEqual({ a: 1, b: [1, 2] }, { a: 1, b: [1, 3] })));
show("deepStrictEqual kept lines", msg(() => assert.deepStrictEqual(Array.from({ length: 20 }, (_, i) => i), Array.from({ length: 20 }, (_, i) => (i === 19 ? 99 : i)))));
show("notStrictEqual", msg(() => assert.notStrictEqual(1, 1)));
show("partialDeepStrictEqual", msg(() => assert.partialDeepStrictEqual({ a: 1, b: 2 }, { a: 2 })));

// util.inspect
const traps: string[] = [];
const prox = new Proxy({ x: 5 }, new Proxy({}, { get(_t, k) { traps.push(String(k)); return undefined; } }));
show("proxy", inspect(prox));
show("proxy traps run", traps.length);
show("showProxy", inspect(prox, { showProxy: true }));
const r = Proxy.revocable({}, {}); r.revoke();
show("revoked", inspect(r.proxy));
class X { _y = 123; get y() { return this._y; } }
show("getters", inspect(new X(), { getters: true, showHidden: true }));
show("typed array hidden", inspect(new Uint8Array([1, 2]), { showHidden: true }));
show("numeric separator", inspect(1234567.891, { numericSeparator: true }) + " " + inspect(-1234n, { numericSeparator: true }));
show("formatWithOptions separator", util.formatWithOptions({ numericSeparator: true }, "%d", 4000));
show("null proto boxed", inspect(Object.setPrototypeOf(Object(55n), null)));
show("boxed string hidden", inspect(Object.assign(new String("hi"), { [Symbol("s")]: 1 }), { showHidden: true }));
show("function kinds", [async function () {}, function* g() {}, async function* ag() {}].map(f => inspect(f)).join(" "));
show("surrogate", inspect("\ud800") + inspect("\u0085"));
show("long string split", inspect("x".repeat(40) + "\n" + "y".repeat(40) + "\n"));
show("string spec with toString", util.format("%s", new (class { toString() { return "custom"; } })()));
show("string spec Buffer", util.format("%s", Buffer.from("ab")));
show("formatWithOptions", msg(() => (util.formatWithOptions as any)(5, "x")));
show("empty beyond depth", inspect({ a: { b: {}, c: [] } }, { depth: 0 + 1 }));

// web streams, URLSearchParams
show("URLSearchParams", inspect(new URLSearchParams("a=1&b=2")));
show("ReadableStreamDefaultReader", inspect(new ReadableStream().getReader()).split("\n").join("|"));
show("CountQueuingStrategy", inspect(new CountQueuingStrategy({ highWaterMark: 3 })));
show("TextDecoderStream", inspect(new TextDecoderStream()).split("\n").join("|"));

// util.types, aborted
show("types", [types.isAsyncFunction(async () => {}), types.isAsyncFunction(function () {}), types.isGeneratorFunction(function* () {}), types.isGeneratorFunction((function* () {}).bind(null)), types.isSharedArrayBuffer(new SharedArrayBuffer(1)), types.isArgumentsObject((function (..._a: any[]) { return arguments; })()), types.isEventTarget(new EventTarget()), types.isDate.name].join(" "));
const ac = new AbortController();
const p = util.aborted(ac.signal, {});
ac.abort();
show("aborted", await p);
show("aborted bad signal", msg(() => util.aborted({} as any, {})));
