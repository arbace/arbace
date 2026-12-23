// made by test/core/diff/managed/gen.py: seeds 115 to 187
class E1 extends Error { constructor(v) { super(); this.v = v; } }
class E2 extends Error { constructor(v) { super(); this.v = v; } }
class Fuel {}
var fuel = 0; const count = {};
function tick() { fuel--; if (fuel < 0) throw new Fuel(); }
function show(x) {
  if (typeof x === "string") return JSON.stringify(x);
  if (Object.is(x, -0)) return "-0";
  if (Array.isArray(x)) { let s = "["; for (let i = 0; i < x.length; i++) s += (i ? "," : "") + (i in x ? show(x[i]) : "hole"); return s + "]"; }
  if (x !== null && typeof x === "object") return x.k === 0 ? "(A " + show(x.x) + ")" : x.k === 1 ? "(B " + show(x.x) + " " + show(x.s) + ")" : x.k === 2 ? "(N " + show(x.l) + " " + show(x.r) + ")" : JSON.stringify(x);
  return typeof x === "bigint" ? x + "n" : typeof x === "function" ? "function" : String(x);
}
function out(id, x) { count[id] = (count[id] || 0) + 1; if (count[id] < 120) print(id + " " + show(x)); }
const cutl = (l) => l.length > 9 ? l.slice(0, 9) : l, cuts = (s) => s.slice(0, 24);
const cutv = (v, n = 4) => v.k === 2 ? (n ? { k: 2, l: cutv(v.l, n - 1), r: cutv(v.r, n - 1) } : { k: 0, x: 0 }) : v.k === 1 ? { k: 1, x: v.x, s: cuts(v.s) } : v;
const imod = (a, n) => ((a % n) + n) % n;
function fold(f, i, l) { for (const x of l) i = f(i, x); return i; }
const caught = (e) => e instanceof Fuel ? "Fuel" : e instanceof E1 ? "E1 " + show(e.v) : e instanceof E2 ? "E2 " + show(e.v) : e instanceof Error ? e.name : "other " + show(e);
function program(id, f) { fuel = 3000; try { f(); print(id + " end"); } catch (e) { print(id + " ended " + caught(e)); } }
function p115() {
  const v1 = 255;
  var v2 = v1;
  function f3(p4, p5, p6) {
    return 2147483649;
  }
  const f7 = function (p8, p9, p10) {
    return ((Math.min(p8, v1) | [(-7), 2].reduce((a12, x11) => x11, p8)) % 7);
  };
  try {
    const log = [];
    async function* ag(x13) { try { yield x13; const g = yield Promise.resolve(new Array(3).fill(v1).length); log.push(g); yield* [1, Promise.resolve(2)]; } finally { log.push("fin"); await 0; log.push("fin2"); } }
    (async () => {
      const it = ag(Math.trunc((v2 + v1) / (true ? v1 : (-1))));
      const [a, b, c] = [it.next(), it.next("g"), it.next("h")];
      for (const r of [c, a, b]) log.push((await r).value);
      log.push(JSON.stringify(await it.return(9)));
      for await (const v of ag(3)) { log.push(v); if (v === 2) break; }
      out(115, log);
    })().catch((e) => out(115, [caught(e), log]));
  } catch (x) { out(115, "caught " + caught(x)); }
  try {
    class A {
      static #c = 0; #v = (Math.max(v1, 10) + [(-3)].reduce((a16, x15) => v2, v2));
      static { A.s = A.#c + 1; }
      static get c() { return A.#c++; }
      get v() { return this.#v; } set v(x14) { this.#v = ((x14 === v1) ? ((v2 === v1) ? x14 : (-1)) : (v2 - v1)); }
      #m(x14) { return this.#v + x14; } get #g() { return this.#m(1); } call() { return this.#g; }
      static make(o) { try { return o.#v; } catch (e) { return e.name; } }
      ["x" + 1] = this.v; f = () => this.x1;
    }
    class B extends A { get v() { return super.v + 1; } set v(x) { super.v = x * 2; } static get c() { return super.c + 100; } toString() { return `B(${this.v})`; } }
    const b = new B(); b.v = (new Array(3).fill((-3))[0] + v1); b.v += 1; b.v++;
    out(115, [b.v, A.c, B.c, A.c, b.call(), A.make(b), A.make({}), b.f.call(null), `${b}`, A.s, B.s, b.x1, Object.getOwnPropertyNames(b).join()]);
    const o = Object.defineProperty({ y: 1 }, "z", { get() { return this.y++; }, enumerable: (v1 !== v1), configurable: ((v1 === (-2)) || (v2 !== 0)) });
    out(115, [o.z, o.z, JSON.stringify(o), Object.keys(o), delete o.z, "z" in o]);
    Object.freeze(o); o.y = 50; out(115, [o.y, Object.isFrozen(o)]);
    const c = Object.create(b, { w: { value: 3 } }); c.v = 1; c.w = 9; out(115, [c.v, c.w, c instanceof B, b.v]);
  } catch (x) { out(115, "caught " + caught(x)); }
  try {
    const log = [];
    const p = new Proxy({ a: fold((a19, x18) => (1073741825 | v2), (0 - v2), [100, 7, (-7), 0].map((x20) => x20)), b: 2 }, {
      get(t, k, r) { log.push("get " + String(k)); return k in t ? Reflect.get(t, k, r) : 0; },
      set(t, k, v) { log.push("set " + k); if (k === "b") return false; t[k] = v; return true; },
      has(t, k) { log.push("has " + k); return k === "q" || k in t; },
      deleteProperty(t, k) { log.push("del " + k); return delete t[k]; },
      ownKeys(t) { log.push("keys"); return Reflect.ownKeys(t).concat(["e"]); },
      getOwnPropertyDescriptor(t, k) { log.push("desc " + k); return k === "e" ? { value: 1, enumerable: true, configurable: true } : Reflect.getOwnPropertyDescriptor(t, k); },
    });
    p.a += 1; p.b = 9; p.c ??= (-3); out(115, [p.a, p.b, p.c, "q" in p, "zz" in p, delete p.c, Object.keys(p), { ...p }.e]);
    for (const k in p) log.push(k);
    out(115, JSON.stringify(p)); const { a, ...r } = p; out(115, [a, Object.keys(r)]);
    out(115, log.join(";"));
    const f = new Proxy(function (x17, y) { return x17 + y; }, { apply(t, th, a) { return Reflect.apply(t, th, a.reverse()) * 2; }, construct(t, a) { return { n: a.length }; } });
    out(115, [f("1", 2), new f(1, 2, 3).n, f.length, typeof f]);
    (function () { "use strict"; p.b = 1; })();
  } catch (x) { out(115, "caught " + caught(x)); }
  try {
    const log = [], L = (x) => { log.push(x); };
    const p = Promise.resolve((v1 & (v2 % v1)));
    (async () => { L("a1"); await null; L("a2"); await p; L("a3"); await { then(r) { L("then"); r(1); } }; L("a4"); try { await Promise.reject(new E1(3)); } catch (e) { L(caught(e)); } finally { L("af"); } return p; })().then((v) => L(["av", v]));
    p.then((v) => { L("p1"); return v; }).then((v) => L(["p2", v])).finally(() => L("p3")).then(L);
    Promise.reject(1).catch((e) => { L("c1"); throw new E2("x"); }).then(() => L("no"), (e) => L(caught(e))).then(() => L("p4"));
    Promise.all([p, 2, (async () => 3)()]).then((v) => L(["all", v.length]));
    Promise.race([new Promise(() => {}), p.then(() => "slow"), "now"]).then(L);
    Promise.allSettled([p, Promise.reject(4)]).then((r) => L(r.map((x) => x.status)));
    Promise.any([Promise.reject(1), 5]).then(L);
    let n = 0; const tick10 = () => (n++ < 12 ? Promise.resolve().then(tick10) : (out(115, log.map(show).join(" "))));
    tick10();
    L("sync");
  } catch (x) { out(115, "caught " + caught(x)); }
  try {
    const s = (("Zz9" + "0") + ("0" + "0")) + "aXbXc-12-345";
    const tag = (t, ...v) => t.raw.join("|") + v.map(show).join();
    out(115, [tag`a${Math.max((v1 * 255), v2)}\n${s.length}b`, s.replace(/(\w)X/g, (m, a, i) => a + i), s.replace(/(?<l>\d+)-(?<r>\d+)/, "$<r>:$1:$&:$$"), s.split(/X/), s.split("", 3), s.match(/\d+/g), s.search(/-/), /^(a|ab)(c|bcd)?$/.exec("abcd"), s.at(-1), s.slice(-4, -1), s.substring(4, 1), s.padStart(16, "*"), s.lastIndexOf("X"), "ß".toUpperCase(), "\u{1F600}".length, [..."\u{1F600}a"].length, s.codePointAt(0), " x ".trim(), "ab".repeat(2), "a" < "B", s.localeCompare === undefined]);
    const re = /a(?=X)|\d(?!\d)/gy; re.lastIndex = 1; out(115, [re.test(s), re.lastIndex, [...s.matchAll(/([a-c])X?/g)].map((m) => m[0] + m.index)]);
    out(115, [JSON.stringify({ a: [1, undefined, () => 1], b: undefined, c: ((2.5 * 123456789012345680.0) - ((-1.5) + 9007199254740993.0)), d: { toJSON() { return "J"; } }, e: "tab\tnl\n" }), JSON.stringify([1, { x: 2 }], null, 1), JSON.stringify({ a: 1, b: [2] }, (k, v) => (typeof v === "number" ? v + 1 : v)), show(JSON.parse("[1,2,{\"a\":3}]", function (k, v) { return k === "0" ? undefined : v; }).length)]);
    JSON.parse("{bad");
  } catch (x) { out(115, "caught " + caught(x)); }
  try {
    const log = [], t = (k, v) => { log.push(k); return v; };
    const o = { get a() { log.push("ga"); return undefined; }, get b() { log.push("gb"); return (((x23) => 7))(Math.trunc(v1 / v2)); }, c: { d: [1, null, , 4] }, 5: "five", [Symbol.for("s")]: 6 };
    const { a: a21 = t("da", ((-2) % 3)), b: b22 = t("db", 1), c: { d: [x, y = 9, z = t("dz", 7), ...w], e: { f = t("df", 2) } = {} }, [t("k", "5")]: v, ...rest } = o;
    out(115, [a21, b22, x, y, z, w, f, v, Object.keys(rest).length, rest[Symbol.for("s")]]);
    const g = ({ p = t("p", 1), q: { r = p + 1 } = {} } = {}, [s = r, ...u] = [], i = u.length) => [p, r, s, u, i];
    out(115, [g(), g({ p: [].map((x24) => v1).length, q: { r: null } }, [...[(-4294967297)], ...[]].map((x25) => [2147483649, (-2)].length)), g.length]);
    const h = {}; [h.x, h[t("hk", "y")] = t("hd", 3), ...h.z] = "abc"; out(115, [h.x, h.y, h.z]);
    for (const { length: n, 0: c = "none" } of ["xy", "", [new Array(5).fill(v1)[0]]]) out(115, [n, c]);
    let m = 1, k = 2; ({ m = 5, k: m } = { k: (((x26) => (v2 % 3)))(((wm27) => wm27.k === 0 ? ((m27) => 1)(wm27.x) : wm27.k === 1 ? (({ x: m28, s: m29 }) => m28)(wm27) : ((m30, m31) => v2)(wm27.l, wm27.r))({ k: 2, l: { k: 0, x: 9223372036854775809 }, r: { k: 0, x: 7 } })) }); out(115, [m, k]);
    out(115, log);
    const { q } = null; out(115, q);
  } catch (x) { out(115, "caught " + caught(x)); }
  try {
    out(115, v1);
  } catch (x) { out(115, "caught " + caught(x)); }
  try {
    out(115, v2);
  } catch (x) { out(115, "caught " + caught(x)); }
}
program(115, p115);

let v1_156 = [(-9223372036854775808), 0];
let v2_156 = Infinity;
let v3_156 = [];
const f4_156 = function (l5, p6) {
  tick();
  return (l5.length === 0 ? ((-3) << 2) : (([h7, ...t8]) => (f4_156(t8, v1_156.reduce((a10, x9) => h7, (-3))) - h7))(l5));
};
function f11_156(p12, p13, p14) {
  "use strict";
  return ((wm15) => wm15.k === 0 ? ((m15) => (-p12))(wm15.x) : wm15.k === 1 ? (({ x: m16, s: m17 }) => ((p13 / 0.0) - (v2_156 * v2_156)))(wm15) : ((m18, m19) => (-2.5))(wm15.l, wm15.r))({ k: 0, x: 3 });
}
function f20_156(n21, p22, p23) {
  tick();
  if ((n21 <= 0)) {
    return cuts((p22 + p22));
  }
  const v25 = [1073741823];
  v2_156 = ((wm26) => wm26.k === 0 ? ((m26) => ((-3) & 2))(wm26.x) : wm26.k === 1 ? (({ x: m27, s: m28 }) => ((wm31) => wm31.k === 0 ? ((m31) => v2_156)(wm31.x) : wm31.k === 1 ? (({ x: m32, s: m33 }) => (0.1 / v2_156))(wm31) : ((m34, m35) => v2_156)(wm31.l, wm31.r))({ k: 2, l: { k: 2, l: { k: 0, x: 10 }, r: { k: 0, x: 1 } }, r: { k: 2, l: { k: 0, x: 5 }, r: { k: 0, x: (-1073741822) } } }))(wm26) : ((m29, m30) => (v2_156 * v2_156))(wm26.l, wm26.r))({ k: 0, x: 9007199254740994 });
  const v38 = fold((a37, x36) => new Array(2).fill(p23)[0], p23, [p23, ...v25]);
  return cuts((f20_156((n21 - 1), cuts(("0" + p22)), p23) + ((n21 === 3) ? p22 : p22)));
}
function p156() {
  try {
    const log = [];
    const ie = { [Symbol.iterator]() { return this; }, i: 0, next(v) { log.push(["n", v]); return { value: this.i++, done: this.i > 3 }; }, return(v) { log.push(["r", v]); return { value: 1, done: false }; }, throw(e) { log.push("t"); return { value: "T", done: true }; } };
    function* d() { const r = yield* ie; log.push(r); const [a, , ...b] = (function* () { yield 1; yield ((-2) - ((-2) - (-1))); yield 3; return 4; })(); yield a + b.length; }
    const it = d();
    it.next("x"); out(156, it.next(5)); out(156, it.next(6)); out(156, it.next()); out(156, [...it]);
    out(156, JSON.stringify(log));
  } catch (x) { out(156, "caught " + caught(x)); }
  try {
    const f = (x39) => {
      const r = [];
      a: for (let i40 = 0; i40 < 3; i40++) {
        b: for (const j41 of [0, 1, 2]) {
          try {
            r.push(i40 * 10 + j41);
            if (((i40 !== i40) || (x39 === i40))) continue a;
            try { if ((j41 > (i40 - (-9223372036854775808)))) break b; if (j41 === 1) continue b; v3_156 = cutl([(j41 + (-9007199254740993)), ...v1_156.map((x42) => i40)]); } finally { r.push("i"); if (i40 === 2) return r; }
            r.push("n");
          } catch (e) { r.push(e.name || "fuel"); if (e instanceof Fuel) throw e; if (j41) continue a; }
          finally { r.push("o"); if (i40 === 0) continue b; }
        }
        r.push("e" + i40);
      }
      c: { r.push(1); if (x39 > 0) break c; r.push(2); }
      let n = 0; do { if (n === 1) continue; r.push("d" + n); } while (n++ < 2);
      return r;
    };
    out(156, f((255 + (2147483647 - 4294967297))).join(" ")); out(156, f(1).join(" "));
  } catch (x) { out(156, "caught " + caught(x)); }
  try {
    class A {
      static #c = 0; #v = new Array(2).fill(9007199254740994)[0];
      static { A.s = A.#c + 1; }
      static get c() { return A.#c++; }
      get v() { return this.#v; } set v(x43) { this.#v = (x43 >> 0); }
      #m(x43) { return this.#v + x43; } get #g() { return this.#m(1); } call() { return this.#g; }
      static make(o) { try { return o.#v; } catch (e) { return e.name; } }
      ["x" + 1] = this.v; f = () => this.x1;
    }
    class B extends A { get v() { return super.v + 1; } set v(x) { super.v = x * 2; } static get c() { return super.c + 100; } toString() { return `B(${this.v})`; } }
    const b = new B(); b.v = 7; b.v += 1; b.v++;
    out(156, [b.v, A.c, B.c, A.c, b.call(), A.make(b), A.make({}), b.f.call(null), `${b}`, A.s, B.s, b.x1, Object.getOwnPropertyNames(b).join()]);
    const o = Object.defineProperty({ y: 1 }, "z", { get() { return this.y++; }, enumerable: (1 !== 7), configurable: (((-9223372036854775810) + 5) === (2147483647 | (-7))) });
    out(156, [o.z, o.z, JSON.stringify(o), Object.keys(o), delete o.z, "z" in o]);
    Object.freeze(o); o.y = 50; out(156, [o.y, Object.isFrozen(o)]);
    const c = Object.create(b, { w: { value: 3 } }); c.v = 1; c.w = 9; out(156, [c.v, c.w, c instanceof B, b.v]);
  } catch (x) { out(156, "caught " + caught(x)); }
  try {
    out(156, v1_156);
  } catch (x) { out(156, "caught " + caught(x)); }
  try {
    out(156, v2_156);
  } catch (x) { out(156, "caught " + caught(x)); }
  try {
    out(156, v3_156);
  } catch (x) { out(156, "caught " + caught(x)); }
}
program(156, p156);

let v1_187 = [];
let v2_187 = 7;
function f3_187(n4) {
  tick();
  if ((n4 <= 0)) {
    return cutl([v2_187, ...[(-3), 2147483646, 5]]);
  }
  let v5 = f3_187((n4 - 2));
  if ((v2_187 <= n4)) {
    v5 = v5;
  }
  if (false) {
    v1_187 = v5;
    const v6 = cutl([(-1073741825), ...[3, 10, 1, (-1)]]);
    if ((n4 !== 7)) {
      return cutl([n4, ...v5]);
    }
  } else {
    out(187, ((n4 - 3) < (true ? n4 : v2_187)));
  }
  out(187, Math.min((v2_187 * n4), (((x7) => x7))(n4)));
  return f3_187((n4 - 1));
}
function f8_187(p9, p10, p11) {
  for (var i12 = 0; i12 < 1; i12++) {
    tick();
    v2_187 = v2_187;
    if ((p10 <= p10)) {
      continue;
    }
  }
  try {
    out(187, ((v2_187 - v2_187) + new Array(4).fill((-1))[3]));
    if (((v2_187 > v2_187) ? (p9 > 1) : (v2_187 <= 2147483646))) {
      out(187, fold((a14, x13) => (v2_187 * (-1)), (v2_187 & 7), [v2_187, ...p11]));
      let v15 = (p9 > p9);
      v2_187 &= v2_187;
    } else {
      v1_187 = ((p9 < 1073741825) ? v1_187 : [(-7), 3, (-9223372036854775807), 5]);
      v1_187 = p11.map((x16) => v2_187);
    }
    out(187, v2_187);
    try {
      if ((!(p9 <= v2_187))) {
        return ((255 > 10) ? v2_187 : 5);
      }
      let v17 = v2_187;
    } finally {
      if (((v2_187 === 9007199254740992) && ((-9007199254740994) < p9))) {
        throw new E1((v2_187 * v2_187));
      }
    }
  } finally {
    for (var i18 = 0; i18 < 1; i18++) {
      tick();
      let v19 = "tab\tnl\n";
      if ((9223372036854775806 !== p9)) {
        throw new E1(p9);
      }
      v19 = ((i18 <= v2_187) ? v19 : "tab\tnl\n");
    }
  }
  return p9;
}
function p187() {
  try {
    for (const i20 of [0, 1, 2, 3, 4]) {
      tick();
      for (const i21 of [0]) {
        tick();
        try {
          out(187, i21);
          out(187, i21);
        } catch (xe22) {
          if (xe22 instanceof Fuel) throw xe22;
          v2_187 = (((x23) => x23))(100);
          out(187, ((9007199254740990 * 9223372036854775810) | new Array(5).fill(i20).length));
        }
        for (const i24 of [0, 1]) {
          tick();
          var v25 = (i21 < i24);
          if ((2147483646 <= v2_187)) {
            break;
          }
        }
        out(187, f8_187((-9223372036854775808), 0.5, v1_187));
        v2_187 = (("Zz9" === "") ? (-v2_187) : new Array(4).fill(100)[0]);
      }
    }
  } catch (x) { out(187, "caught " + caught(x)); }
  try {
    const m = new Map([[1, "a"], [NaN, "n"], [-0, "z"]]), s = new Set((("" === "Zz9") ? v1_187 : v1_187.map((x27) => (-9007199254740992))));
    for (const x26 of [(v2_187 + v2_187), ...f3_187(3)]) m.set(x26, (m.get(x26) ?? 0) + 1);
    m.set(0, ((0 + 1) + ((-2) + v2_187))); m.delete(1); const seen = [];
    for (const [k, v] of m) { seen.push(k); if (seen.length < 6) { m.delete(k); m.set(k + 1000, v); } }
    out(187, [m.size, m.get(NaN), m.get(0), seen, [...m.keys()], m.has("1")]);
    s.forEach((v) => { s.delete(v); if (s.size < 3 && v > 0 && v < 50) s.add(v + 50); }); out(187, [...s]);
    const a = [5, 1, 4, , 3], b = [...[v2_187], 7]; a.k = 1;
    out(187, [a.map((x) => x + 1), a.reduce((x, y) => x - y), a.indexOf(undefined), a.includes(undefined), b.reduceRight((x, y) => y - x, 1), a.concat(b, [[1]]).length, Object.keys(a).join(), Array.from({ length: 3 }, (_, i) => i * 2), Array.of(7).fill(0), a.copyWithin(0, 3), [3, 20, 100].sort(), a.toString()]);
    out(187, [Object.entries(Object.groupBy(b, (x) => (x % 2 ? "o" : "e"))).join("|"), b.toSorted((x, y) => x - y), b.with(0, 9), [[1, [2, [3]]]].flat(Infinity), b.findLastIndex((x) => x < 5), [1, 2, 3].entries().next().value]);
    b.length = 0; b[3] = 1; out(187, b); out(187, [].reduce((x) => x));
  } catch (x) { out(187, "caught " + caught(x)); }
  try {
    const log = [], v = (n, x) => ({ valueOf() { log.push("v" + n); return x; }, toString() { log.push("s" + n); return "S" + n; } });
    const a = v(1, ((wm28) => wm28.k === 0 ? ((m28) => (9223372036854775806 + 1))(wm28.x) : wm28.k === 1 ? (({ x: m29, s: m30 }) => 10)(wm28) : ((m31, m32) => v2_187)(wm28.l, wm28.r))({ k: 0, x: (((x33) => v2_187))(v2_187) })), b = v(2, ((Infinity === 1e-7) ? (0.0 * 5e-324) : (5e-324 + 1e-7))), c = { [Symbol.toPrimitive](h) { log.push(h); return h === "number" ? 3 : "c"; } };
    out(187, [a + b, a < b, `${a}`, a + "", c * 2, c + 1, `${c}`, a == (~~Math.sqrt((-1.5))), [a] + 1, +c, b ** 2, -a, a > "5", null + 1, undefined + 1, [] + {}, [] == false, null == 0, null >= 0, "b" > "a", "10" < "9", "10" < 9, true + true, [2] * [3], "3" - 1, NaN != NaN, typeof null, void 0 ?? "d", 0 || "e", "" && 1]);
    out(187, log.join());
    let i = ((((x34) => x34))(v2_187) - (v2_187 + v2_187)); i = i++ + ++i; out(187, i); const o = { n: 1 }; const k = () => { log.push("k"); return "n"; }; o[k()] += o[k()] = 5; o[k()] ||= 9; o[k()] &&= (new Array(5).fill(1)[5] * v2_187); o.z?.(k()); out(187, [o.n, log.length, o.n?.toFixed(1), (0, o.n)]);
    out(187, [0.1 + 0.2, 5 % -3, -5 % 3, 1 / 3, 2 ** 53 + 1, 1e21 + 1, 123456789.123.toFixed(4), (25).toString(36), (-7.5).toString(2), 0.000001234, 1e-7, 5e-324, Number.MAX_VALUE * 10, ~~-3.7, -7 >> 1, -7 >>> 28, 1 << 33, parseInt("0x1fz"), Math.round(-0.5), Math.round(2.5), Math.atan2(1, -1), Number("1_0"), Number(null), [1, 2] == "1,2"]);
    out(187, Symbol() + 1);
  } catch (x) { out(187, "caught " + caught(x)); }
  try {
    var x = 1; const g = [];
    function f(a35, b = () => a35, c = arguments.length) { var a35 = 5; a35++; g.push(b(), a35, c); { function inner() { return a35; } } return inner() + (typeof late); var late = 1; }
    out(187, [f((Math.trunc(1e21) - v1_187.length)), f(1, undefined, 3), g]);
    const fs = []; for (let i = 0, n = 2; i < n; fs.push(() => i), i++) { let i = 9; fs.push(() => i); } out(187, fs.map((h) => h()));
    const fact = function me(n) { try { me = 1; } catch (e) { return e.name; } return n < 2 ? 1 : n * me(n - 1); }; out(187, fact(5));
    function A(a35) { if (!new.target) return new A(a35); this.a = a35; return 3; } A.prototype.m = function () { return [this.a, (() => this.a)(), (function () { return this === undefined || typeof this; })()]; }; out(187, [A(((3 + v2_187) * (((x36) => v2_187))(1073741822))).a, A(1) instanceof A, A.prototype.m.call({ a: 4 }), A.prototype.m.bind({ a: 5 }, 1)()]);
    function ar(a35) { a35 = 2; arguments[0]++; return [a35, arguments.length, arguments[0]]; } out(187, [ar((((wm37) => wm37.k === 0 ? ((m37) => 5e-324)(wm37.x) : wm37.k === 1 ? (({ x: m38, s: m39 }) => NaN)(wm37) : ((m40, m41) => (-1.5))(wm37.l, wm37.r))({ k: 2, l: { k: 0, x: (-3) }, r: { k: 0, x: 4294967296 } }) | 0), 1), ar()]);
    (function (a35) { "use strict"; a35 = 2; out(187, [arguments[0], this === undefined]); })(8);
    out(187, [typeof tdz, (() => { try { return typeof q; let q; } catch (e) { return e.name; } })()]); switch (new Array(4).fill(v2_187)[0]) { case 0: let z = 1; default: try { z = 2; out(187, z); } catch (e) { out(187, e.name); } }
  } catch (x) { out(187, "caught " + caught(x)); }
  try {
    const log = [];
    const p = new Proxy({ a: ((v2_187 - v2_187) + new Array(4).fill(v2_187)[0]), b: 2 }, {
      get(t, k, r) { log.push("get " + String(k)); return k in t ? Reflect.get(t, k, r) : undefined; },
      set(t, k, v) { log.push("set " + k); if (k === "b") return false; t[k] = v; return true; },
      has(t, k) { log.push("has " + k); return k === "q" || k in t; },
      deleteProperty(t, k) { log.push("del " + k); return delete t[k]; },
      ownKeys(t) { log.push("keys"); return Reflect.ownKeys(t).concat(["e"]); },
      getOwnPropertyDescriptor(t, k) { log.push("desc " + k); return k === "e" ? { value: 1, enumerable: true, configurable: true } : Reflect.getOwnPropertyDescriptor(t, k); },
    });
    p.a += 1; p.b = 9; p.c ??= ((v2_187 - v2_187) - f8_187(v2_187, (-1.5), v1_187)); out(187, [p.a, p.b, p.c, "q" in p, "zz" in p, delete p.c, Object.keys(p), { ...p }.e]);
    for (const k in p) log.push(k);
    out(187, JSON.stringify(p)); const { a, ...r } = p; out(187, [a, Object.keys(r)]);
    out(187, log.join(";"));
    const f = new Proxy(function (x42, y) { return x42 + y; }, { apply(t, th, a) { return Reflect.apply(t, th, a.reverse()) * 2; }, construct(t, a) { return { n: a.length }; } });
    out(187, [f("1", 2), new f(1, 2, 3).n, f.length, typeof f]);
    (function () { "use strict"; p.b = 1; })();
  } catch (x) { out(187, "caught " + caught(x)); }
  try {
    function* g(x43) {
      let y44 = 0;
      while (true) {
        try { x43 = yield [x43, y44]; out(187, (y44 & (0.1 | 0))); }
        catch (e) { if (!(e instanceof E1)) throw e; y44 = e.v; if (y44 > 3) return y44; }
        finally { y44++; if (y44 === 2) continue; }
      }
      return -1;
    }
    const it = g((new Array(2).fill(v2_187)[0] + (v2_187 + v2_187))), st = (r) => out(187, [r.value, r.done]);
    st(it.next("lost")); st(it.next(Math.trunc(((9007199254740991 <= v2_187) ? v2_187 : v2_187) / f8_187(v2_187, Infinity, v1_187)))); st(it.throw(new E1(9))); st(it.next(4)); st(it.return(8)); st(it.next());
    try { it.throw(new E2("late")); } catch (e) { out(187, caught(e)); }
  } catch (x) { out(187, "caught " + caught(x)); }
  try {
    out(187, v1_187);
  } catch (x) { out(187, "caught " + caught(x)); }
  try {
    out(187, v2_187);
  } catch (x) { out(187, "caught " + caught(x)); }
}
program(187, p187);
