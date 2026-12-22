// WebAssembly's JavaScript API and the other globals Go's glue reaches, each line what a member answers: the judge is the pinned Chromium's run of this page
// (bin/jsi shim --record-api, the oracle tier), want.out its lines. An error is written by its name alone (the messages are each
// engine's). A trap is not here: on the page world it is the page's uncaught error (doc/js/SPEC.md §16, JS8.2).
const pre = document.getElementById("console");
const lines = [];
const say = (what, v) => { lines.push(what + ": " + show(v)); };
const show = (v) => {
  if (typeof v === "bigint") return v + "n";
  if (typeof v === "string") return v;
  if (Object.is(v, -0)) return "-0";
  if (Array.isArray(v)) return "[" + v.map(show).join(", ") + "]";
  if (typeof v === "function") return "function " + v.name + "/" + v.length;
  if (v !== null && typeof v === "object") return Object.getPrototypeOf(v) === Object.prototype ? JSON.stringify(v) : Object.prototype.toString.call(v);
  return String(v);
};
const tried = (f) => { try { return f(); } catch (e) { return "throws " + e.name; } };
const attempt = (what, f) => say(what, tried(f));
const settled = async (what, p) => { try { say(what, await p); } catch (e) { say(what, "rejects " + e.name); } };

// a module from its sections, each [id, bytes...]
const I32 = 0x7f, I64 = 0x7e, F32 = 0x7d, F64 = 0x7c, V128 = 0x7b, FUNCREF = 0x70, EXTERNREF = 0x6f;
const vec = (items) => [items.length, ...items.flat()];
const name = (s) => [s.length, ...[...s].map((c) => c.charCodeAt(0))];
const sec = (id, body) => [id, body.length, ...body];
const head = [0, 0x61, 0x73, 0x6d, 1, 0, 0, 0];
const mod = (...secs) => new Uint8Array([...head, ...secs.flat()]);
const type = (ps, rs) => [0x60, ps.length, ...ps, rs.length, ...rs];
const types = (...ts) => sec(1, vec(ts));
const imports = (...is) => sec(2, vec(is.map(([m, n, ...d]) => [...name(m), ...name(n), ...d])));
const funcs = (...ts) => sec(3, ts.length ? [ts.length, ...ts] : [0]);
const tables = (...ts) => sec(4, vec(ts));
const mems = (...ms) => sec(5, vec(ms));
const globals = (...gs) => sec(6, vec(gs));
const exps = (...es) => sec(7, vec(es.map(([n, k, i]) => [...name(n), k, i])));
const elems = (...es) => sec(9, vec(es));
const code = (...bs) => sec(10, vec(bs.map((b) => [b.length + 2, 0, ...b, 0x0b])));
const inst = (bytes, im) => new WebAssembly.Instance(new WebAssembly.Module(bytes), im).exports;

// (func (export "add") (param i32 i32) (result i32)), a memory of 1 to 3 pages, grow and size of it
const add = mod(types(type([I32, I32], [I32]), type([I32], [I32])), funcs(0, 1), mems([1, 1, 3]),
  exps(["add", 0, 0], ["grow", 0, 1], ["mem", 2, 0]), code([0x20, 0, 0x20, 1, 0x6a], [0x20, 0, 0x40, 0]));
const bad = mod(types(type([], [I32])), funcs(0), code([]));

say("tag", Object.prototype.toString.call(WebAssembly));
for (const n of ["Module", "Instance", "Memory", "Table", "Global", "CompileError"]) say("a global " + n, typeof globalThis[n]);

say("validate a module", WebAssembly.validate(add));
say("validate the header", WebAssembly.validate(mod()));
say("validate a buffer", WebAssembly.validate(add.buffer));
say("validate a view", WebAssembly.validate(new Uint8Array(new Uint8Array([9, 9, ...add, 9]).buffer, 2, add.length)));
say("validate an ill-typed body", WebAssembly.validate(bad));
say("validate a cut module", WebAssembly.validate(add.subarray(0, add.length - 1)));
say("validate no module", WebAssembly.validate(new Uint8Array(4)));
attempt("validate a string", () => WebAssembly.validate("x"));
attempt("validate nothing", () => WebAssembly.validate());

const m = new WebAssembly.Module(add);
say("a Module", m);
say("instanceof Module", m instanceof WebAssembly.Module);
say("Module.exports", JSON.stringify(WebAssembly.Module.exports(m)));
say("Module.imports of none", JSON.stringify(WebAssembly.Module.imports(m)));
const all = mod(types(type([], [])), imports(["a", "f", 0, 0], ["a", "t", 1, FUNCREF, 0, 1], ["b", "m", 2, 0, 1], ["b", "g", 3, I32, 0]),
  exps(["f", 0, 0], ["t", 1, 0], ["m", 2, 0], ["g", 3, 0]));
say("Module.imports", JSON.stringify(WebAssembly.Module.imports(new WebAssembly.Module(all))));
say("Module.exports of imports", JSON.stringify(WebAssembly.Module.exports(new WebAssembly.Module(all))));
attempt("Module without new", () => WebAssembly.Module(add));
attempt("Module of a string", () => new WebAssembly.Module("x"));
attempt("Module of an ill-typed body", () => new WebAssembly.Module(bad));
attempt("Module.exports of an object", () => WebAssembly.Module.exports({}));
attempt("Module.imports of an object", () => WebAssembly.Module.imports({}));

for (const n of ["CompileError", "LinkError", "RuntimeError"]) {
  const E = WebAssembly[n], x = new E("why", { cause: 5 });
  say(n, [x.name, x.message, String(x), x instanceof Error, x instanceof E, x.cause, E.name, E.length, Object.hasOwn(new E(), "message"), E("called") instanceof E]);
  class Sub extends E {}
  say(n + " extended", new Sub("s") instanceof Sub);
}
try { new WebAssembly.Module(bad); } catch (e) { say("the thrown CompileError", [e instanceof WebAssembly.CompileError, e.constructor === WebAssembly.CompileError]); }

const i = new WebAssembly.Instance(m);
say("an Instance", i);
say("exports", [Object.keys(i.exports).join(), Object.isFrozen(i.exports), Object.getPrototypeOf(i.exports)]);
say("an exported function", i.exports.add);
say("add", [i.exports.add(2, 3), i.exports.add(2147483647, 1), i.exports.add("4", 5.9), i.exports.add(1), i.exports.add(1, 2, 3)]);
attempt("add of a BigInt", () => i.exports.add(1n, 2));
attempt("Instance without new", () => WebAssembly.Instance(m));
attempt("Instance of bytes", () => new WebAssembly.Instance(add));
attempt("an import object that is a number", () => new WebAssembly.Instance(m, 5));

const mem = i.exports.mem, first = mem.buffer;
say("an exported memory", mem);
say("the same objects", [i.exports.mem === mem, mem.buffer === first, i.exports.add === i.exports.add]);
say("grow by 1", [mem.grow(1), mem.buffer.byteLength, first.byteLength, mem.buffer === first]);
say("grow from inside", [i.exports.grow(1), mem.buffer.byteLength]);
attempt("grow past the maximum", () => mem.grow(1));
say("grow from inside past the maximum", [i.exports.grow(1), mem.buffer.byteLength]);
const before = mem.buffer;
say("grow by 0", [mem.grow(0), mem.buffer === before, before.byteLength]);
attempt("grow by -1", () => mem.grow(-1));
attempt("grow by nothing", () => mem.grow());
attempt("grow by 0.9", () => mem.grow(0.9));
attempt("grow of an object", () => WebAssembly.Memory.prototype.grow.call({}, 0));

const own = new WebAssembly.Memory({ initial: 1, maximum: 2 });
say("a Memory", [own.buffer.byteLength, own.grow(1), own.buffer.byteLength]);
attempt("its grow past the maximum", () => own.grow(1));
say("an unbounded Memory", (() => { const u = new WebAssembly.Memory({ initial: 0 }); return [u.buffer.byteLength, u.grow(2), u.grow(1), u.buffer.byteLength]; })());
attempt("Memory of a number", () => new WebAssembly.Memory(1));
attempt("Memory without initial", () => new WebAssembly.Memory({}));
attempt("Memory of -1", () => new WebAssembly.Memory({ initial: -1 }));
attempt("Memory of 65537", () => new WebAssembly.Memory({ initial: 65537 }));
attempt("Memory of NaN", () => new WebAssembly.Memory({ initial: NaN }));
attempt("Memory of maximum -1", () => new WebAssembly.Memory({ initial: 0, maximum: -1 }));
attempt("Memory of maximum under initial", () => new WebAssembly.Memory({ initial: 2, maximum: 1 }));
attempt("Memory without new", () => WebAssembly.Memory({ initial: 1 }));
attempt("Memory.buffer of an object", () => Object.getOwnPropertyDescriptor(WebAssembly.Memory.prototype, "buffer").get.call({}));

// a table of functions: call(i) calls it indirectly; its element 0 the imported function, 1 the function seven
const tab = mod(types(type([], [I32]), type([I32], [I32])), imports(["e", "f", 0, 0]), funcs(0, 1), tables([FUNCREF, 1, 4, 6]),
  exps(["seven", 0, 1], ["call", 0, 2], ["t", 1, 0]), elems([0, 0x41, 0, 0x0b, 2, 0, 1]), code([0x41, 7], [0x20, 0, 0x11, 0, 0]));
const x = inst(tab, { e: { f: () => 42 } });
say("an exported table", [show(x.t), x.t instanceof WebAssembly.Table, x.t.length]);
say("call the import and seven", [x.call(0), x.call(1)]);
say("table.get", [x.t.get(1) === x.seven, x.t.get(0)(), x.t.get(2), x.t.get(1)]);
say("table.set", [x.t.set(2, x.seven), x.call(2), x.t.set(2, null), x.t.get(2)]);
say("table.set to its default", [x.t.set(1), x.t.get(1)]);
attempt("table.set to a plain function", () => x.t.set(0, () => 1));
attempt("table.get past the end", () => x.t.get(4));
attempt("table.set past the end", () => x.t.set(4, null));
attempt("table.get of -1", () => x.t.get(-1));
say("table.grow", [x.t.grow(1), x.t.length, x.t.get(4), x.t.grow(1, x.seven), x.t.get(5) === x.seven, x.call(5)]);
attempt("table.grow past the maximum", () => x.t.grow(1));
const T = (d, ...v) => new WebAssembly.Table(d, ...v);
say("a Table", (() => { const t = T({ element: "anyfunc", initial: 2 }); return [t.length, t.get(0), t.grow(2), t.length]; })());
say("a Table of a function", T({ element: "anyfunc", initial: 2 }, x.seven).get(1) === x.seven);
say("a Table of externref", (() => { const o = {}, t = T({ element: "externref", initial: 3 }, o); t.set(1, "s"); t.set(2); return [t.get(0) === o, t.get(1), t.get(2)]; })());
attempt("Table of i32", () => T({ element: "i32", initial: 1 }));
attempt("Table without initial", () => T({ element: "anyfunc" }));
attempt("Table of maximum under initial", () => T({ element: "anyfunc", initial: 2, maximum: 1 }));
attempt("Table of a plain function", () => T({ element: "anyfunc", initial: 1 }, () => 1));

// globals: exported g (a mutable i32, 5), k (an immutable i64, 9); bump adds 1 to g
const glo = mod(types(type([], [])), funcs(0), globals([I32, 1, 0x41, 5, 0x0b], [I64, 0, 0x42, 9, 0x0b]),
  exps(["g", 3, 0], ["k", 3, 1], ["bump", 0, 0]), code([0x23, 0, 0x41, 1, 0x6a, 0x24, 0]));
const y = inst(glo);
say("an exported global", [show(y.g), y.g instanceof WebAssembly.Global, y.g.value, y.g.valueOf(), y.k.value]);
say("a global written from both sides", (() => { y.bump(); const a = y.g.value; y.g.value = 40; y.bump(); return [a, y.g.value]; })());
attempt("set an immutable global", () => { "use strict"; y.k.value = 1n; });
attempt("set a global to a BigInt", () => { y.g.value = 1n; });
const G = (value, mutable, ...v) => new WebAssembly.Global({ value, mutable }, ...v);
say("Globals", [G("i32", false, 4294967295).value, G("i64", true, -1n).value, G("f32", false, 0.1).value, G("f64", false, 0.1).value, G("i32").value, G("i64").value, G("f64").value]);
say("a Global of externref", [G("externref", false, "s").value, G("externref").value, G("externref", false, null).value]);
say("a Global of anyfunc", [G("anyfunc").value, G("anyfunc", true, x.seven).value === x.seven]);
attempt("Global of a wrong type", () => G("i33"));
attempt("Global of i64 and a number", () => G("i64", false, 1));
attempt("Global of a number", () => new WebAssembly.Global(1));
attempt("Global of anyfunc and a plain function", () => G("anyfunc", false, () => 1));

// linking: each import given wrongly
const one = (...d) => mod(types(type([], [I32]), type([I32], [I32])), imports(["e", "x", ...d]));
const link = (d, v) => tried(() => (new WebAssembly.Instance(new WebAssembly.Module(one(...d)), { e: { x: v } }), "links"));
attempt("no import object", () => inst(one(0, 0)));
attempt("no import module", () => inst(one(0, 0), {}));
say("a function import", [link([0, 0], () => 1), link([0, 0], undefined), link([0, 0], 1), link([0, 0], x.seven), link([0, 1], x.seven)]);
say("a memory import", [link([2, 0, 1], new WebAssembly.Memory({ initial: 1 })), link([2, 0, 2], new WebAssembly.Memory({ initial: 1 })),
  link([2, 1, 1, 1], new WebAssembly.Memory({ initial: 1 })), link([2, 0, 1], {})]);
say("a table import", [link([1, FUNCREF, 0, 1], T({ element: "anyfunc", initial: 1 })), link([1, FUNCREF, 0, 2], T({ element: "anyfunc", initial: 1 })),
  link([1, FUNCREF, 0, 1], T({ element: "externref", initial: 1 })), link([1, FUNCREF, 0, 1], undefined)]);
say("a global import", [link([3, I32, 0], 5), link([3, I32, 0], "5"), link([3, I32, 0], 5n), link([3, I64, 0], 5n), link([3, I64, 0], 5), link([3, F64, 0], undefined),
  link([3, I32, 1], 5), link([3, I32, 1], G("i32", true)), link([3, I32, 1], G("i32", false)), link([3, I32, 0], G("i64", false)), link([3, I32, 0], G("i32", false))]);
say("an imported table is the exported one", (() => {
  const t = T({ element: "anyfunc", initial: 2 }), mm = new WebAssembly.Memory({ initial: 1 }), g = G("i32", false, 3), f = x.seven;
  const r = inst(all, { a: { f: () => {}, t }, b: { m: mm, g } });
  return [r.t === t, r.m === mm, r.g === g, typeof r.f];
})());
say("an exported function linked again is itself", inst(mod(types(type([], [I32])), imports(["e", "x", 0, 0]), exps(["f", 0, 0])), { e: { x: x.seven } }).f === x.seven);
const twice = mod(types(type([], [I32]), type([I32], [I32])), imports(["e", "x", 0, 0], ["e", "x", 0, 1]), exps(["a", 0, 0], ["b", 0, 1]));
say("one name imported at two types", (() => { const v = inst(twice, { e: { x: (n) => (n === undefined ? 1 : n * 2) } }); return [v.a(), v.b(4), v.a.length, v.b.length, v.b.name]; })());
const tagged = mod(types(type([I32], [])), sec(13, [1, 0, 0]), exps(["t", 4, 0]));
say("a tag", (() => { const t = inst(tagged).t; const again = mod(types(type([I32], [])), imports(["e", "x", 4, 0, 0]), exps(["t", 4, 0]));
  return [show(t), inst(again, { e: { x: t } }).t === t, tried(() => inst(again, { e: { x: {} } }))]; })());

// calls out: the arguments and answers converted, two results from an iterable, an exception through the frames
const two = mod(types(type([], [I32, I64]), type([F32, I64], [])), imports(["e", "two", 0, 0], ["e", "out", 0, 1]), funcs(0, 1),
  exps(["two", 0, 2], ["out", 0, 3]), code([0x10, 0], [0x20, 0, 0x20, 1, 0x10, 1]));
let seen, answer = [1, 2n];
const z = inst(two, { e: { two: () => answer, out(...a) { seen = a; } } });
say("two results", z.two());
answer = new Set([3.7, 4n]);
say("two results of a Set", z.two());
answer = [1];
attempt("two results of one", () => z.two());
answer = [1, 2n, 3];
attempt("two results of three", () => z.two());
answer = 5;
attempt("two results of no iterable", () => z.two());
say("arguments out", [z.out(0.1, 2n ** 64n - 1n), seen]);
attempt("a number for an i64", () => z.out(1, 1));
const thrown = new RangeError("mine"), t2 = inst(two, { e: { two() { throw thrown; }, out() {} } });
say("an exception through the frames", (() => { try { t2.two(); } catch (e) { return e === thrown; } })());

// references through Wasm: the identity of an externref and of a funcref; a v128 cannot cross
const refs = mod(types(type([EXTERNREF], [EXTERNREF]), type([FUNCREF], [FUNCREF]), type([V128], []), type([], [V128])), funcs(0, 1, 2, 3),
  exps(["ext", 0, 0], ["fun", 0, 1], ["in", 0, 2], ["out", 0, 3]), code([0x20, 0], [0x20, 0], [], [0xfd, 0x0c, ...new Array(16).fill(0)]));
const r = inst(refs), o = {};
say("externref", [r.ext(o) === o, r.ext("s"), r.ext(undefined), r.ext(null), r.ext(1.5)]);
say("funcref", [r.fun(x.seven) === x.seven, r.fun(null)]);
attempt("funcref of a plain function", () => r.fun(() => 1));
attempt("a v128 in", () => r.in(1));
attempt("a v128 out", () => r.out());

await settled("compile", WebAssembly.compile(add));
await settled("compile an ill-typed body", WebAssembly.compile(bad));
await settled("compile a string", WebAssembly.compile("x"));
await settled("instantiate bytes", WebAssembly.instantiate(add).then((v) => [Object.keys(v).join(), v.module instanceof WebAssembly.Module, v.instance instanceof WebAssembly.Instance, v.instance.exports.add(20, 22)]));
await settled("instantiate a Module", WebAssembly.instantiate(m).then((v) => [v instanceof WebAssembly.Instance, v.exports.add(1, 1)]));
await settled("instantiate without the import", WebAssembly.instantiate(tab, { e: {} }));
await settled("instantiate an object", WebAssembly.instantiate({}));
await settled("compileStreaming", WebAssembly.compileStreaming(fetch("./add.wasm")));
await settled("instantiateStreaming", WebAssembly.instantiateStreaming(fetch("./add.wasm")).then((v) => v.instance.exports.add(40, 2)));
await settled("instantiateStreaming of another type", WebAssembly.instantiateStreaming(fetch("./index.html")));
await settled("instantiateStreaming of none", WebAssembly.instantiateStreaming(fetch("./none.wasm")));
await settled("instantiateStreaming of bytes", WebAssembly.instantiateStreaming(add));

// the other globals Go's glue reaches: TextEncoder, TextDecoder, crypto.getRandomValues, performance
const enc = new TextEncoder(), hex = (b) => [...b].map((c) => c.toString(16).padStart(2, "0")).join(" ");
const into = (s, n) => { const b = new Uint8Array(n), q = enc.encodeInto(s, b); return [q.read, q.written, hex(b)]; };
say("TextEncoder", [enc.encoding, hex(enc.encode("a\u00e9\u20ac\u{1f600}")), hex(enc.encode("\ud800x\udc00")), enc.encode().length]);
say("encodeInto", [into("a\u20acb", 3), into("a\u20acb", 4), into("\u{1f600}!", 5), into("\ud800!", 5)]);
const dec = (b, o, l) => [...new TextDecoder(l, o).decode(new Uint8Array(b))].map((c) => c.codePointAt(0).toString(16)).join(" ");
say("TextDecoder", [new TextDecoder().encoding, new TextDecoder("UTF8").encoding, new TextDecoder().fatal, new TextDecoder().ignoreBOM, new TextDecoder().decode().length]);
say("malformed bytes", [dec([0x61, 0xf0, 0x9f, 0x98, 0x62]), dec([0xc0, 0x80]), dec([0xed, 0xa0, 0x80]), dec([0xff, 0xfe]), dec([0xe2, 0x82]), dec([0xf4, 0x90, 0x80, 0x80])]);
say("a byte order mark", [dec([0xef, 0xbb, 0xbf, 0x61]), dec([0xef, 0xbb, 0xbf, 0x61], { ignoreBOM: true })]);
attempt("fatal", () => dec([0x61, 0xff], { fatal: true }));
say("fatal and well formed", dec([0xc3, 0xa9], { fatal: true }));
say("a stream", (() => { const d = new TextDecoder(), p = (b, o) => d.decode(new Uint8Array(b), o).length; return [p([0x61, 0xe2, 0x82], { stream: true }), p([0xac], { stream: true }), p([0xe2], { stream: true }), p([]), p([0x62])]; })());
say("a view", new TextDecoder().decode(new DataView(new Uint8Array([0x61, 0x62, 0x63, 0x64]).buffer, 1, 2)));
attempt("decode a string", () => new TextDecoder().decode("x"));
attempt("an unknown label", () => new TextDecoder("x-none"));
const rnd = new Uint8Array(66), part = rnd.subarray(1, 65);
say("getRandomValues", [crypto.getRandomValues(part) === part, part.some((b) => b !== 0), rnd[0], rnd[65], crypto.getRandomValues(new BigUint64Array(4)).some((b) => b !== 0n)]);
attempt("getRandomValues of floats", () => crypto.getRandomValues(new Float64Array(1)));
attempt("getRandomValues of 65537", () => crypto.getRandomValues(new Uint8Array(65537)));
attempt("getRandomValues of an array", () => crypto.getRandomValues([1]));
const t0 = performance.now();
await new Promise((f) => setTimeout(f, 20));
const t1 = performance.now();
say("performance", [typeof performance.timeOrigin, t0 >= 0, t1 - t0 >= 19]);
lines.push("completed");
pre.textContent = lines.join("\n") + "\n";
