// What JavaScript's managed compiler (doc/core/SPEC.md §32.40) must keep, each on a line of its own against jsi's machine; the mutants of §32.42
// are found here. Every section names what it holds.
const log = [];
const say = (name, ...xs) => print(name + ": " + xs.map(String).join(" "));
const note = (x, v) => { log.push(x); return v === undefined ? x : v; };
const took = () => log.splice(0).join(",");

// order: the object, the key, the value, then the key's ToPropertyKey
{
  const key = (n) => ({ toString() { note("k" + n); return "p" + n; } });
  const o = {};
  note("o", o)[note("i", key(1))] = note("v", 7);
  say("order", took(), JSON.stringify(o));
  o[note("i2", key(2))] = o[note("i3", "p1")] + 1;
  say("order2", took(), JSON.stringify(o));
  let c = 0; const a = [0, 0, 0]; a[c++] = c++; a[c++] += c; say("order3", a, c);
}
// ToPrimitive once an operand, both signs, NaN, int32 edges, BigInt
{
  const v = (n) => ({ valueOf() { note("v" + n); return n; } });
  say("prim", v(1) + v(2), v(3) < v(2), v(5) - v(9), took());
  say("neg0", 1 / (-0 * 1), 1 / (0 * -1), Object.is(-0, 0), 1 / (0 - 0));
  say("int", 2147483647 + 1, -2147483648 - 1, (2147483647 + 1) | 0, 1 << 31, -1 >>> 0, 0x7fffffff * 0x7fffffff);
  say("nan", NaN < 1, NaN >= 1, !(NaN < 1), NaN === NaN, [NaN].includes(NaN), 5 % -3, -5 % 3, 1 / (-4 % 2));
  say("big", 2n ** 70n, -7n / 2n, -7n % 2n, typeof (1n + 1n), 1n < 2, 2n == 2);
  try { 1n + 1; } catch (e) { say("bigmix", e.name); }
}
// the dead zone: read and written before, by a closure, a switch's
{
  const t = (f) => { try { return f(); } catch (e) { return e.name; } };
  say("tdz", t(() => { x; let x = 1; }), t(() => { x = 2; let x = 1; }), t(() => { const g = () => y; g(); let y = 1; }),
    t(() => { let z = 1; { z; let z2 = z; return z2; } }), t(() => { switch (2) { case 1: let q = 1; case 2: return q; } }), t(() => typeof w1 + (() => { typeof w2; let w2; })()));
  const again = []; for (let i = 0; i < 2; i++) { try { again.push(u); } catch (e) { again.push(e.name); } let u = i; again.push(u); } say("tdz-loop", again);
}
// a loop's variables made anew each turn, closures over them, a write in the body
{
  const fs = []; for (let i = 0; i < 3; i++) { fs.push(() => i); if (i === 1) fs.push(() => i++); }
  say("cells", fs.map((f) => f()), fs.map((f) => f()));
  const gs = []; for (const k of [1, 2]) gs.push(() => k); for (const k in { a: 1, b: 2 }) gs.push(() => k); say("cells2", gs.map((f) => f()));
  var hs = []; for (let i = 0, inc = () => i++; i < 2; inc(), i++) hs.push(() => i); say("cells3", hs.map((f) => f()));
}
// break and continue, labels, switch, do while
{
  let s = ""; outer: for (let i = 0; i < 4; i++) { for (let j = 0; ; j++) { if (j === 2) continue outer; if (i === 3) break outer; s += i + "" + j + " "; } }
  let n = 0; do { n++; if (n === 2) continue; } while (n < 4);
  const sw = (x) => { let r = ""; switch (x) { case 1: r += "1"; case 2: r += "2"; break; default: r += "d"; case 3: r += "3"; } return r; };
  say("jumps", s, n, sw(1), sw(2), sw(3), sw(4)); lab: { s = "in"; if (n) break lab; s = "no"; } say("label", s);
}
// finally: every way through it, one that overrides, nested, a throw inside it, a variable assigned before the throw
{
  const f = (how) => { for (let i = 0; i < 3; i++) { try { note("t" + i); if (how === "return") return note("r", "ret"); if (how === "break") break; if (how === "continue") continue; if (how === "throw") throw new Error("e" + i); } finally { note("f" + i); } note("n" + i); } return "end"; };
  for (const h of ["return", "break", "continue", "none", "throw"]) { let r; try { r = f(h); } catch (e) { r = e.message; } say("finally " + h, r, took()); }
  say("override", (() => { try { throw 1; } finally { return 2; } })(), (() => { for (;;) { try { return 1; } finally { break; } } return 3; })());
  say("nested", (() => { let s = ""; try { try { s += "a"; throw "x"; } catch (e) { s += e; throw "y"; } finally { s += "f"; } } catch (e) { s += e; } finally { s += "g"; } return s; })());
  say("latest", (() => { let v = 1; try { v = 2; null.x; v = 3; } catch { return v; } })());
  say("catch", (() => { try { throw { a: 1, b: [2] }; } catch ({ a, b: [c] }) { return a + c; } })(), (() => { let i = 0; try { i++; (() => { throw i; })(); } catch (e) { return e + i; } finally { i = 9; } })());
}
// iterators closed by a break, a return, a throw, a destructuring that ends early; not by the end
{
  const it = (n, tag) => ({ [Symbol.iterator]() { let i = 0; return { next() { note(tag + i); return { value: i, done: i++ >= n }; }, return() { note(tag + "R"); return {}; } }; } });
  for (const x of it(3, "a")) if (x === 1) break; say("close break", took());
  say("close return", (() => { for (const x of it(3, "b")) return x; })(), took());
  try { for (const x of it(3, "c")) throw x; } catch (e) { say("close throw", e, took()); }
  for (const x of it(1, "d")); say("close end", took());
  const [p] = it(3, "e"); say("close pattern", p, took()); const [q, ...r] = it(2, "g"); say("rest", q, r, took());
  o: for (const x of it(2, "h")) for (const y of it(2, "i")) { if (y) continue o; } say("close outer", took());
}
// functions: arguments, defaults, rest, new.target, this, getters, spread, tagged templates, tail calls
{
  function m(a, b) { arguments[0] = 9; b = 8; return a + "," + arguments[1] + "," + arguments.length; } say("mapped", m(1, 2, 3));
  function u(a) { "use strict"; arguments[0] = 9; return a; } say("unmapped", u(1));
  const d = (a, b = a + 1, { c = b * 2, ...rest } = { e: 5 }, ...more) => [a, b, c, JSON.stringify(rest), more]; say("defaults", d(1), d(1, 2, { c: 3, z: 1 }, 4, 5));
  function N() { return new.target === N; } say("target", N(), typeof new N());
  const tag = (s, ...v) => s.raw.join("|") + v.join(); say("tag", tag`a${1}\n${2}b`); say("spread", Math.max(...[1, 5], 3, ...new Set([4])));
  const o = { get g() { return this.h; }, h: 4, ["c" + 1]: 2, set g(v) { this.h = v; } }; o.g = 6; say("access", o.g, o.c1, o?.g, o.nope?.a.b, o.nope?.[note("no")], took());
  const down = function (n) { "use strict"; return n ? down(n - 1) : "bottom"; }; say("tail", down(100000));
}
// classes: this before super(), private names, static blocks, super properties, derived returns
{
  class A { #x = 1; static made = 0; static { A.made = 10; } constructor(y) { this.y = y; A.made++; } get x() { return this.#x; } bump() { return ++this.#x; } static has(o) { return #x in o; } }
  class B extends A { z = this.y + 1; constructor(y, how) { if (how === 1) { try { this.q = 1; } catch (e) { note(e.name); } } const s = () => super(y); s(); if (how === 2) return { other: 1 }; } bump() { return super.bump() * 100; } }
  const b = new B(5, 1); say("class", b.z, b.bump(), b.x, A.has(b), A.has({}), A.made, took(), JSON.stringify(new B(1, 2)));
  try { new (class extends A { constructor() { } })(); } catch (e) { say("no super", e.name); }
  try { new (class extends A { constructor() { super(); super(); } })(); } catch (e) { say("super twice", e.name); }
}
// generators: locals over a yield, an expression's waiting operands, delegation, return and throw sent in, finally
{
  function* g(a) { let k = a * 2, s = 0; try { for (let i = 0; i < 2; i++) { const t = i + k; s += (yield t) + t + (yield note("y" + i, i)); } } finally { note("gf"); yield "fin"; } return s; }
  let i = g(5), r = []; for (let x = i.next(); !x.done; x = i.next(r.length)) r.push(x.value); say("gen", r, i.next().done, took());
  i = g(1); i.next(); say("gen return", JSON.stringify(i.return(7)), JSON.stringify(i.next()), JSON.stringify(i.next()), took());
  i = g(1); i.next(); say("gen throw", JSON.stringify(i.throw(new Error("E")))); try { i.next(); } catch (e) { say("gen thrown", e.message, took()); }
  function* o() { const got = yield* (function* () { const w = yield 1; note("w" + w); return "inner"; })(); yield got; yield* [8, 9]; } i = o(); say("delegate", JSON.stringify([i.next(), i.next("s"), i.next(), i.next(), i.next()]), took());
  function* c() { const fs = []; for (let j = 0; j < 3; j++) { fs.push(() => j); yield j; } return fs.map((f) => f()); } i = c(); while (!(r = i.next()).done); say("gen cells", r.value);
  function* early() { for (const x of [1, 2, 3]) { try { yield x; } finally { note("e" + x); } } } for (const x of early()) if (x === 2) break; say("gen break", took());
  function* many(a, b, c1, d) { let e = a + b; e += yield [a, b, c1, d, e]; [a, b] = [b, a]; e = `${yield e}${a}${b}${c1}${d}`; return e; } i = many(1, 2, 3, 4); say("many", i.next().value, i.next(10).value, i.next("q").value);
}
// using: disposed in reverse on the end, a break, a return and a throw, over a generator's yield; errors chained
{
  const d = (n, bad) => ({ [Symbol.dispose]() { note("d" + n); if (bad) throw new Error("D" + n); } });
  { using a = d(1), b = d(2); note("body"); } for (using x of [d(3), d(4)]) { if (log.length > 4) break; } say("using", took());
  say("using return", (() => { using a = d(5); return note("r"); })(), took());
  try { using a = d(6, true), b = d(7, true); throw new Error("T"); } catch (e) { say("using throw", e.name, e.error.message, e.suppressed.error.message, e.suppressed.suppressed.message, took()); }
  const g = (function* () { using a = d(8); yield 1; yield 2; })(); g.next(); g.return(); say("using gen", took());
}
// scopes the program reads by name: direct eval, with, a sloppy function in a block
{
  function e(x) { let y = 2; const r = eval("var z = x + y; y = 5; z"); return [r, y, z]; } say("eval", e(1));
  function w(o) { with (o) { a = b + 1; var v = a; } return [o.a, v, typeof a]; } say("with", w({ a: 1, b: 2 }));
  function s() { { function inner() { return 1; } } return inner(); } say("annexb", s(), Function("a", "return a * 2")(4));
}
// what leaves by a throw or a return: an assignment to a constant, a pattern's iterator closed as its generator is left, the record of a with put
// back; and delete behind an optional chain that ends early (ECMA-262 §13.15.2, §8.6.2, §14.11.2, §13.5.1.2)
{
  say("const", (() => { const c = 1; try { c = note(2); } catch (e) { return [c, e.name]; } return "assigned"; })(), took());
  const it = (n) => ({ [Symbol.iterator]: () => ({ next: () => ({ done: false }), return: () => { note("closed" + n); return {}; } }) });
  const g = function* (n) { const [a = yield 1, b = yield 2] = it(n); return [a, b]; }; let i = g(1); i.next(); i.next(); say("pattern return", JSON.stringify(i.return(7)), took());
  i = g(2); i.next(); try { i.throw(new Error("T")); } catch (e) { say("pattern throw", e.message, took()); } i = g(3); i.next(); i.next(); say("pattern end", JSON.stringify(i.next(5)), took());
  function thrown(o) { var x = "outer"; try { with (o) { note(x); throw x; } } catch (e) { return [e, x]; } } say("with throw", thrown({ x: "inner" }), took());
  const none = null; say("delete optional", delete none?.x, delete none?.x.y, delete { x: 1 }?.x);
}
// async: the order of the jobs, locals over an await, a rejection caught, finally, async generators, for await, using
const order = []; const tick = (n) => new Promise((r) => r(n));
async function as(n) { let s = 0; for (let i = 0; i < n; i++) { order.push("a" + i); s += i * (await tick(10)); } return s; }
async function caught() { let v = 1; try { v = 2; await Promise.reject(new Error("rej")); v = 3; } catch (e) { return e.message + v; } finally { order.push("cf"); await null; } }
async function* ag(n) { try { for (let i = 0; i < n; i++) { const got = yield i; order.push("g" + got); } } finally { order.push("agf"); await tick(1); } }
async function all() {
  say("async", await as(3), await caught(), (await tick(1)) + (await tick(2)) * (await tick(3)));
  const r = []; for await (const x of ag(3)) { r.push(x); if (x === 1) break; } for await (const y of [tick(7), 8]) r.push(y); say("for await", r);
  const it = ag(2); say("async gen", JSON.stringify([await it.next(), await it.next("p"), await it.return("q"), await it.next()]));
  const fs = []; for (let i = 0; i < 3; i++) { await null; fs.push(() => i); } say("async cells", fs.map((f) => f()));
  try { for await (const x of (async function* () { yield 1; throw new Error("in"); })()) r.push(x); } catch (e) { say("async throw", e.message, r); }
  const arrow = async (a, b = await0()) => { const c = await a; return c + b; }; function await0() { return 4; } say("arrow", await arrow(tick(3)));
  const ad = (n) => ({ async [Symbol.asyncDispose]() { note("a" + n); await null; note("b" + n); } });
  { await using a = ad(1), b = ad(2); note("body"); } say("await using", took());
  try { await using a = ad(3); throw new Error("T"); } catch (e) { say("await using throw", e.message, took()); }
  for await (const x of { [Symbol.asyncIterator]() { let i = 0; return { async next() { return { value: i, done: i++ > 3 }; }, async return() { note("R"); return {}; } }; } }) { try { if (x === 1) break; } finally { await tick(note("f" + x)); } } say("for await close", took());
  const ai = (n) => ({ [Symbol.asyncIterator]: () => ({ next: async () => ({ value: n, done: false }), return: async () => { note("closing" + n); await null; note("closed" + n); return {}; } }) });
  try { for await (const x of ai(1)) throw new Error("body" + x); } catch (e) { say("for await throw", e.message, took()); }
  say("jobs", order);
}
order.push("start"); all().then(() => say("done"), (e) => say("FAILED", e, e.stack)); order.push("sync"); Promise.resolve().then(() => order.push("job"));
