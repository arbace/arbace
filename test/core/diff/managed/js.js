// made by test/core/diff/managed/gen.py: seeds 145 to 441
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
const v1_145 = "xyz";
function f2_145(n3) {
  "use strict";
  tick();
  if ((n3 <= 0)) {
    return [...[(-4294967295), 7]].reverse();
  }
  var v5 = [(n3 << 1)];
  return f2_145((n3 - 2));
}
function p145() {
  let v6 = (((-9223372036854775807) - 0) + ((123456789012345680.0 * NaN) / ((-0.0) / 1e-7)));
  try {
    const it = { [Symbol.iterator]() { let n = 0; return { next: () => ({ value: n++, done: n > 6 }), return() { out(145, "return"); return {}; } }; } };
    let [a7 = 9, , b8 = Math.trunc((0 + 4294967297) / 10)] = it;
    const { p: { q: c9 = a7 } = {}, ...rest } = { p: undefined, u: b8, v: 2 };
    out(145, [a7, b8, c9, rest.u, rest.v, rest.p, "p" in rest]);
    [a7, b8] = [b8, a7];
    const f = (a7, b8 = a7 + 1, ...r) => [a7, b8, r.length, ...r];
    out(145, f(...f2_145(0)));
    out(145, f(((2147483650 % 7) - (255 + (-7))), undefined, (((-2) & 7) % (-3))));
    for (const x of it) { if (x > 1) break; var v10 = String((-2)); }
  } catch (x) { out(145, "caught " + caught(x)); }
  try {
    function* gen(x11) {
      try {
        for (let y12 = 0; y12 < 4; y12++) {
          const got = yield Math.trunc((v6 + v6));
          if (got !== undefined) out(145, got);
          try {
            out(145, (y12 - y12));
            v6 = ((wm13) => wm13.k === 0 ? ((m13) => 3.0)(wm13.x) : wm13.k === 1 ? (({ x: m14, s: m15 }) => v6)(wm13) : ((m16, m17) => v6)(wm13.l, wm13.r))({ k: 1, x: x11, s: v1_145 });
            if (((x11 !== x11) && (y12 <= y12))) {
              throw new E2((v1_145 + v1_145));
            }
          } finally {
            v6 = (v6 - v6);
            const v18 = new Array(4).fill(y12);
          }
        }
      } catch (e) {
        if (!(e instanceof E1)) throw e;
        yield e.v;
      } finally {
        out(145, "closing");
        yield 77;
      }
      return x11;
    }
    function* deleg() { const r = yield* gen((((wm19) => wm19.k === 0 ? ((m19) => m19)(wm19.x) : wm19.k === 1 ? (({ x: m20, s: m21 }) => m20)(wm19) : ((m22, m23) => (-3))(wm19.l, wm19.r))({ k: 2, l: { k: 0, x: 10 }, r: { k: 0, x: (-9223372036854775809) } }) - 7)); out(145, r); yield r; }
    const it = deleg();
    const step = (r) => out(145, [r.value, r.done]);
    step(it.next()); step(it.next(3)); step(it.next()); for (const v of it) { out(145, v); if (v > 9) break; }
    step(it.next());
  } catch (x) { out(145, "caught " + caught(x)); }
  try {
    class P {
      #x = ((2 - 255) + 4294967296); static n = 0; y = this.x + 1;
      constructor(q) { P.n++; this.z = q; }
      get x() { return this.#x; }
      set x(a24) { this.#x = 1073741826; out(145, "set"); }
      m(a24) { return this.x + a24; }
      static has(o) { return #x in o; }
    }
    class Q extends P {
      constructor() { super(Math.trunc((255 + 0) / new Array(3).fill(255)[0])); }
      m(a24) { return super.m(a24) * 2; }
      get ["c" + 1]() { return new.target; }
    }
    const b25 = new Q();
    b25.x += 3; b25.x++;
    out(145, [b25.x, b25.y, b25.z, b25.m(2), P.n, P.has(b25), P.has({}), b25.c1]);
    const o = { v: 1, get w() { return this.v++; }, set w(a24) { this.v = a24 * 2; } };
    o.w = o.w + o.w; o.w ||= 5; o.u ??= ((1 + 9007199254740994) - fold((a27, x26) => 1, 2, [(-9223372036854775808), 1, (-9007199254740993)]));
    out(145, [o.v, o.w, o.u, o?.q?.r]);
  } catch (x) { out(145, "caught " + caught(x)); }
  try {
    out(145, f2_145(1));
  } catch (x) { out(145, "caught " + caught(x)); }
  try {
    out(145, v6);
  } catch (x) { out(145, "caught " + caught(x)); }
  try {
    out(145, v1_145);
  } catch (x) { out(145, "caught " + caught(x)); }
}
program(145, p145);

let v1_153 = "tab\tnl\n";
const f2_153 = function (n4, p5) {
  if ((n4 <= 0)) {
    return p5;
  }
  if ((3 < (-4294967297))) {
    return g3_153((n4 - 1), [n4, ...[1073741826, 100]].length);
  }
  return g3_153((n4 - 1), ((n4 * p5) - (p5 << 40)));
};
function g3_153(n6, p7) {
  if ((n6 <= 0)) {
    return p7;
  }
  if (((n6 & p7) < (p7 + 255))) {
    return f2_153((n6 - 1), ((-2) + (((x8) => n6))(n6)));
  }
  return f2_153((n6 - 1), new Array(5).fill(p7)[0]);
}
function f9_153(n10, p11) {
  "use strict";
  tick();
  if ((n10 <= 0)) {
    return [(-3), (-7), 3, 100].filter((x12) => (x12 === x12));
  }
  let v13 = f9_153((n10 - 2), new Array(2).fill(n10)[0]);
  let v15 = [p11, (-1), n10].map((x14) => (x14 - 255));
  for (let i16 = 0; i16 < 5; i16++) {
    tick();
    for (var i17 = 0; i17 < 5; i17++) {
      tick();
      if ((!(p11 > (-7)))) {
        break;
      }
      out(153, (0.0 - 3.0));
      const v18 = [2, 255, 5];
      v15 = [i17];
    }
    const v19 = (100 + 9007199254740993);
    try {
      if ((i16 === v19)) {
        return v13;
      }
      v13 = ((p11 !== v19) ? v15 : []);
      function k20(x21) {
        const v22 = 0.0;
        return (Math.trunc(v19 / (-7)) % (n10 * n10));
      }
      if ((i16 < i16)) {
        return cutl([...v13, ...v15]);
      }
    } catch (xe23) {
      if (xe23 instanceof Fuel) throw xe23;
      let v25 = ((x24) => (-4294967298));
    }
  }
  return cutl(f9_153((n10 - 1), ((p11 <= n10) ? 2 : p11)).concat(v13));
}
function f26_153(p27, p28) {
  try {
    function k29(x30) {
      "use strict";
      p28[imod((p27 << 2), p28.length)] = [x30, ...[]].reduce((a32, x31) => fold((a35, x34) => p27, x30, [9223372036854775807, 255, 0]), (((x33) => p27))(x30));
      v1_153 = cuts(("" + v1_153));
      return ((wm36) => wm36.k === 0 ? ((m36) => f2_153(0, p27))(wm36.x) : wm36.k === 1 ? (({ x: m37, s: m38 }) => ((-4294967295) + p27))(wm36) : ((m39, m40) => p27)(wm36.l, wm36.r))({ k: 2, l: { k: 1, x: p27, s: v1_153 }, r: { k: 2, l: { k: 0, x: 1 }, r: { k: 0, x: 100 } } });
    }
  } catch (xe41) {
    if (!(xe41 instanceof E2)) throw xe41;
    const e41 = xe41.v;
    p28[(-1)] = ((p27 * p27) & (p27 * p27));
    p28[imod((((-2) < p27) ? p27 : 7), p28.length)] = Math.round((4611686018427387904.0 + Infinity));
  }
  let v42 = { k: 0, x: 2 };
  try {
    const k43 = (x44) => {
      if ((x44 > x44)) {
        return (p27 - p27);
      }
      x44 = (5 % 3);
      return ((wm45) => wm45.k === 0 ? ((m45) => x44)(wm45.x) : wm45.k === 1 ? (({ x: m46, s: m47 }) => (m46 << 13))(wm45) : ((m48, m49) => p27)(wm45.l, wm45.r))({ k: 1, x: Math.min(p27, p27), s: (v1_153 + v1_153) });
    };
  } finally {
    for (let i50 = 0; i50 < 5; i50++) {
      tick();
      const v51 = p27;
      v42 = { k: 1, x: i50, s: v1_153 };
      let v52 = v42;
    }
  }
  return cuts((("" + v1_153) + v1_153));
}
function p153() {
  try {
    if (((9007199254740990 - 3) === (4294967294 * 5))) {
      out(153, (((-1) % (-3)) + (255 << 1)));
    }
  } catch (x) { out(153, "caught " + caught(x)); }
  try {
    out(153, f9_153(2, 3));
  } catch (x) { out(153, "caught " + caught(x)); }
  try {
    const a53 = BigInt(Math.trunc(((wm55) => wm55.k === 0 ? ((m55) => m55)(wm55.x) : wm55.k === 1 ? (({ x: m56, s: m57 }) => (m56 - m56))(wm55) : ((m58, m59) => 9223372036854775806)(wm55.l, wm55.r))({ k: 2, l: { k: 2, l: { k: 0, x: 9007199254740993 }, r: { k: 0, x: 2 } }, r: { k: 0, x: 3 } }) % 1e15) || 0), b54 = BigInt(Math.trunc(((-1) + (5 - 1073741823)) % 1e15) || 0);
    out(153, [a53 * a53, (a53 << 65n) - b54, a53 ** 5n, -a53 >> 3n, a53 & b54, a53 ^ -b54, ~a53, BigInt.asIntN(64, a53 * a53 * a53), BigInt.asUintN(33, b54), a53 < b54, a53 == Number(a53), typeof a53]);
    out(153, a53 / b54);
    out(153, a53 % (b54 || 7n));
    out(153, a53 + 1);
  } catch (x) { out(153, "caught " + caught(x)); }
  try {
    out(153, f9_153(5, Math.trunc(0 / 3)));
  } catch (x) { out(153, "caught " + caught(x)); }
  try {
    const mk = (a60 = (((-1) & 1073741826) % (-1))) => { let n = a60; return { inc: (k = 1) => (n += k), get: () => n, set: function (b61) { arguments[0] = b61 + 1; n = b61; return arguments.length; } }; };
    const p = mk(), q = mk(fold((a63, x62) => (x62 - (-2147483649)), (9007199254740993 - 10), [].map((x64) => x64)));
    p.inc(); p.inc(((7 - 9007199254740994) & new Array(5).fill(0)[0])); q.inc(p.get());
    out(153, [p.set(4, 5), p.get(), q.get()]);
    try { out(153, zz); let zz = 1; } catch (e) { out(153, e.name); }
    out(153, typeof undeclared + [1, 2, 3].map(parseInt) + hoisted(2));
    function hoisted(a60) { if (a60) { return a60; } }
  } catch (x) { out(153, "caught " + caught(x)); }
  try {
    out(153, v1_153);
  } catch (x) { out(153, "caught " + caught(x)); }
}
program(153, p153);

let v1_293 = 4611686018427387904.0;
const v2_293 = 3;
function f3_293(p4, p5, p6) {
  return Math.trunc(p4 / p6);
}
const f7_293 = function (l8, p9) {
  tick();
  return (l8.length === 0 ? ((p9 / 3) | 0) : (([h10, ...t11]) => f7_293(t11, (v2_293 * 5)))(l8));
};
function p293() {
  try {
    const o = { valueOf() { out(293, "v"); return (f7_293([10, 2, 2147483649], v2_293) % v2_293); }, toString() { return "o"; }, [1 + 1]: 3, b: (f3_293(v2_293, v1_293, 9007199254740992) + (2 + (-3))) };
    out(293, [o + 1, `${o}`, o * 2, o > 3, o == 5, [o] + "", o[2], delete o.b, "b" in o, Object.keys(o).join()]);
    const a12 = Object.create({ z: 1, get w() { return this.k + 1; } }, { k: { value: 4 } });
    a12.k = 9; a12.z++;
    out(293, [a12.k, a12.w, a12.z, a12.hasOwnProperty("z"), JSON.stringify(a12)]);
    (function () { "use strict"; a12.k = 1; })();
  } catch (x) { out(293, "caught " + caught(x)); }
  try {
    out(293, f7_293([].map((x13) => v2_293), (255 ^ 255)));
  } catch (x) { out(293, "caught " + caught(x)); }
  try {
    const a14 = [...[v2_293, 1, 10, v2_293], 3, 1, 2];
    a14[a14.length + 1] = (((x15) => 9007199254740993))((v2_293 << 62));
    out(293, a14);
    out(293, a14.slice(-3, -1));
    out(293, a14.splice(1, 2, 8, 9, 10));
    a14.length = 4;
    out(293, [...a14].sort((x, y) => y - x));
    out(293, [a14.indexOf(9), a14.at(-1), a14.join("-"), a14.some((x) => x > 5), a14.findLast((x) => x < 100), a14.flatMap((x) => [x, x]).length]);
    const t = new Int32Array([("tab\tnl\n".length ^ (v2_293 - v2_293)), (~~v1_293), 3]), u = new Uint8ClampedArray([(((v2_293 <= v2_293) && false) ? (((x16) => x16))(255) : (v2_293 - v2_293)), ((1e21 + v1_293) * v2_293)]), h = new Float32Array([1e308]);
    t[0] += t[1]; t[5] = 1;
    out(293, [t[0], t[1], t[5], u[0], u[1], h[0], t.length]);
  } catch (x) { out(293, "caught " + caught(x)); }
  try {
    out(293, { k: 1, x: ((false ? v2_293 : v2_293) >>> 13), s: "0" });
  } catch (x) { out(293, "caught " + caught(x)); }
  try {
    const f = function (a17) {
      outer: for (let i18 = 0; i18 < 3; i18++) {
        try {
          try {
            if ((f7_293([5, 2147483647], i18) === (a17 + a17))) return a17;
            for (let i19 = 0; i19 < 4; i19++) {
              tick();
              const v20 = i19;
              const v22 = ((x21) => i19);
              v1_293 = v1_293;
              if ((((-9007199254740992) !== v20) || (2 <= i19))) {
                throw new E2(((wm23) => wm23.k === 0 ? ((m23) => "tab\tnl\n")(wm23.x) : wm23.k === 1 ? (({ x: m24, s: m25 }) => m25)(wm23) : ((m26, m27) => "0")(wm23.l, wm23.r))({ k: 0, x: (-1) }));
              }
            }
          } finally {
            out(293, "inner");
            if (a17 > 3) return -1;
          }
        } catch (e) {
          return e.v;
        } finally {
          a17++;
          
        }
      }
      return f3_293(a17, v1_293, 3);
    };
    out(293, f(new Array(2).fill(v2_293)[0]));
    out(293, f(3));
  } catch (x) { out(293, "caught " + caught(x)); }
  try {
    out(293, v1_293);
  } catch (x) { out(293, "caught " + caught(x)); }
  try {
    out(293, v2_293);
  } catch (x) { out(293, "caught " + caught(x)); }
}
program(293, p293);

function p313() {
  const v1 = "";
  const v2 = [(-3), (-3), (-9223372036854775807), 100];
  let v3 = 2147483646;
  function f4(n5, p6) {
    tick();
    if ((n5 <= 0)) {
      return (1e308 | 0);
    }
    let v7 = f4((n5 - 1), (p6 << 1));
    const v8 = ((v7 > 255) ? (((-2) > v7) ? (-9007199254740991) : v3) : n5);
    for (var i9 = 0; i9 < 5; i9++) {
      tick();
      const v10 = new Array(4).fill((-9223372036854775808));
      if (((p6 < n5) ? (v1 === v1) : ((i9 !== i9) && true))) {
        const v11 = new Array(4).fill(Math.min(v3, 0));
        let v12 = { k: 0, x: 1 };
        v10[imod((v3 ^ n5), v10.length)] = ((wm13) => wm13.k === 0 ? ((m13) => v2.length)(wm13.x) : wm13.k === 1 ? (({ x: m14, s: m15 }) => v8)(wm13) : ((m16, m17) => v3)(wm13.l, wm13.r))({ k: 0, x: (-3) });
        if (((i9 <= v3) && (v3 === p6))) {
          continue;
        }
      } else {
        out(313, (p6 ^ 2147483647));
        const v18 = { k: 0, x: 9007199254740990 };
        if ((n5 > (-4294967294))) {
          throw new E2((v1 + v1));
        }
        const v19 = [2147483650];
      }
    }
    out(313, 1e-7);
    out(313, n5);
    return f4((n5 - 2), (v7 ^ n5));
  }
  const f20 = function (n22, p23, p24, p25) {
    if ((n22 <= 0)) {
      return p25;
    }
    if ((n22 < p24)) {
      return g21((n22 - 1), p23, 0, ((-p25) * p23));
    }
    return g21((n22 - 1), (((wm26) => wm26.k === 0 ? ((m26) => p23)(wm26.x) : wm26.k === 1 ? (({ x: m27, s: m28 }) => p25)(wm26) : ((m29, m30) => p25)(wm26.l, wm26.r))({ k: 0, x: v3 }) * 9007199254740993.0), (v1 + v1).length, ((1e308 - p23) * Math.sqrt(p23)));
  };
  function g21(n31, p32, p33, p34) {
    "use strict";
    if ((n31 <= 0)) {
      return p32;
    }
    if (false) {
      return f20((n31 - 1), ((-1.5) / p34), ((1073741824 + v3) * ((-3) & v3)), Math.sqrt((3.0 * p32)));
    }
    return f20((n31 - 1), Math.abs(((n31 <= n31) ? p34 : p34)), n31, (NaN - (p32 / p32)));
  }
  const f35 = function (n37, p38, p39) {
    if ((n37 <= 0)) {
      return p39;
    }
    if ((10 <= p38)) {
      return g36((n37 - 1), p38, (-Math.max(p38, p39)));
    }
    return g36((n37 - 1), ((p38 % n37) + (p39 & p38)), v3);
  };
  function g36(n40, p41, p42) {
    if ((n40 <= 0)) {
      return p41;
    }
    if (((Infinity < 4611686018427387904.0) || (p42 <= n40))) {
      return g36((n40 - 1), (v3 + (p42 * 5)), (((p41 === 7) ? 100 : (-2147483646)) - (((x43) => p41))(5)));
    }
    return f35((n40 - 1), ((v3 === 9007199254740994) ? (p42 << 1) : v3), (((x44) => new Array(1).fill(1)[(-1)]))(Math.min(v3, p41)));
  }
  try {
    out(313, f20(7, (-Infinity), (255 & v3), Math.sqrt(0.1)));
  } catch (x) { out(313, "caught " + caught(x)); }
  try {
    const fs = [];
    for (var i45 = 0; i45 < 4; i45++) {
      var a46 = ((v3 <= v3) ? (i45 << 0) : ((v3 / v3) | 0));
      if (i45 === 2) continue;
      fs.push(() => a46 + i45, () => (i45++, a46));
      const k47 = (x48) => {
        v3 = Math.min(v3, v3);
        return i45;
      };
    }
    out(313, fs.map((f) => f()));
    out(313, fs.map((f) => f()));
  } catch (x) { out(313, "caught " + caught(x)); }
  try {
    const f = async (a49) => {
      try {
        for (let i50 = 0; i50 < 2; i50++) { out(313, await a49 + i50); }
        if (((true ? a49 : a49) <= f35(1, (-3), a49))) throw new E1(a49);
        return ((a49 & v3) & ((-2147483648) - (-7)));
      } finally { await 0; out(313, "fin"); }
    };
    f(f4(3, v3)).then((v) => out(313, v), (e) => out(313, caught(e)));
    f(1).catch((e) => 3).then((v) => out(313, [v]));
    (async () => { async function* ag() { yield 1; try { yield (Math.max(v3, v3) + (v3 + v3)); } finally { out(313, "agf"); } } for await (const x of ag()) { out(313, x); if (x !== 1) break; } })();
    out(313, "sync");
  } catch (x) { out(313, "caught " + caught(x)); }
  try {
    out(313, (v3 >> 2));
  } catch (x) { out(313, "caught " + caught(x)); }
  try {
    const a51 = v3, b52 = ((5e-324 / 0.0) - 5e-324);
    out(313, [a51 | 0, a51 >>> 0, ~~b52, a51 << 3, Math.imul(a51, a51), Math.fround(b52), Math.clz32(a51), a51 ** 2, a51 % 3, -a51 % 3]);
    out(313, [String(b52), a51.toString(16), b52.toString(2).slice(0, 40), b52.toFixed(2), b52.toPrecision(4), b52.toExponential(3), parseInt(b52), parseFloat("1e3x"), Number(" 12 "), Number(""), +"0x1f", +"z"]);
    out(313, [b52 === b52, Object.is(b52, -0), b52 < a51, a51 == String(a51), [b52].includes(b52), [b52].indexOf(b52), Math.sign(b52), 1 / b52, Math.max(a51, b52), Math.hypot(b52, 3), Number.isInteger(b52), Number.isSafeInteger(a51)]);
  } catch (x) { out(313, "caught " + caught(x)); }
  try {
    out(313, v1);
  } catch (x) { out(313, "caught " + caught(x)); }
  try {
    out(313, v2);
  } catch (x) { out(313, "caught " + caught(x)); }
  try {
    out(313, v3);
  } catch (x) { out(313, "caught " + caught(x)); }
}
program(313, p313);

let v1_373 = 5;
const v2_373 = 1e21;
let v3_373 = v1_373;
function f4_373(p5, p6) {
  let v7 = cutv({ k: 2, l: { k: 2, l: { k: 0, x: (-2) }, r: { k: 0, x: (-4294967295) } }, r: { k: 2, l: { k: 0, x: 9223372036854775808 }, r: { k: 0, x: 2147483648 } } });
  if (((((x8) => (-1073741826)))(v1_373) !== (2 % p5))) {
    try {
      const v9 = [10, (-9007199254740993), 7, (-4294967294)];
      out(373, ((v1_373 + v3_373) & (v1_373 + 7)));
      if (((p5 === v1_373) ? (v1_373 !== p5) : true)) {
        throw new E2(("" + 7));
      }
    } finally {
      const v10 = ((-2) > v3_373);
      const v11 = [Math.round(Infinity)];
      return 3.0;
    }
    v3_373 = Math.max(fold((a13, x12) => a13, v1_373, [(-4294967297), 9223372036854775808, 5]), (v3_373 + v1_373));
  } else {
    if ((!(!(v3_373 === v1_373)))) {
      if (((v1_373 < 9007199254740993) ? true : (v3_373 <= v1_373))) {
        return (v2_373 - 2.5);
      }
      var v15 = ((x14) => p5);
    } else {
      let v16 = v3_373;
      out(373, p5);
      const v17 = "";
      v7 = cutv({ k: 2, l: { k: 0, x: 2 }, r: v7 });
    }
  }
  v1_373 = (fold((a19, x18) => (v3_373 - v1_373), ((v1_373 <= p5) ? p5 : v3_373), [p5, ...[100, 5, 2]]) * Math.trunc(Math.trunc(v2_373) / (v1_373 * v3_373)));
  return ((v2_373 < v2_373) ? ((v1_373 === v3_373) ? v2_373 : v2_373) : (v2_373 - v2_373));
}
function p373() {
  try {
    v3_373 = (((v3_373 - v3_373) * (v3_373 % v1_373)) - ((v1_373 & v1_373) % 10));
  } catch (x) { out(373, "caught " + caught(x)); }
  try {
    out(373, f4_373(Math.max(v3_373, v1_373), String(9223372036854775808)));
  } catch (x) { out(373, "caught " + caught(x)); }
  try {
    out(373, (((x20) => x20))(((wm21) => wm21.k === 0 ? ((m21) => m21)(wm21.x) : wm21.k === 1 ? (({ x: m22, s: m23 }) => m22)(wm21) : ((m24, m25) => v3_373)(wm21.l, wm21.r))({ k: 1, x: 100, s: "0" })));
  } catch (x) { out(373, "caught " + caught(x)); }
  try {
    out(373, v1_373);
  } catch (x) { out(373, "caught " + caught(x)); }
  try {
    out(373, v2_373);
  } catch (x) { out(373, "caught " + caught(x)); }
  try {
    out(373, v3_373);
  } catch (x) { out(373, "caught " + caught(x)); }
}
program(373, p373);

function p441() {
  let v1 = 100;
  function f2(p3, p4) {
    "use strict";
    return (("q\"uo\\te" + "xyz").length % ((true ? v1 : p3) % (p4 ^ 2147483649)));
  }
  function f5(l6, p7) {
    "use strict";
    tick();
    return (l6.length === 0 ? [(-3)].reduce((a12, x11) => x11, v1) : (([h8, ...t9]) => (f5(t9, (((x10) => v1))(v1)) - (h8 % p7)))(l6));
  }
  try {
    v1 = v1;
  } catch (x) { out(441, "caught " + caught(x)); }
  try {
    const f = (a13) => {
      let r = 0;
      switch (a13) {
        case 0: r += 1;
        case ((v1 - v1) - (((x15) => x15))((-2))): r += ((~~NaN) * a13); break;
        default: r = -1;
        case 5: r -= 7;
      }
      return r;
    };
    out(441, [f(0), f(5), f((v1 & (v1 * v1))), f(1), f("0")]);
    lb: for (let i14 = 0; i14 < 3; i14++) {
      for (const x in { a: 1, b: 2 }) {
        if (((0.5 === 3.0) && ((v1 !== v1) && (v1 === v1)))) continue lb;
        if ((`${v1}` === String(i14))) break lb;
        out(441, x + i14);
      }
    }
  } catch (x) { out(441, "caught " + caught(x)); }
  try {
    for (var i16 = 0; i16 < 5; i16++) {
      tick();
      let v17 = (-(i16 + v1));
      const v18 = String(2147483648);
    }
  } catch (x) { out(441, "caught " + caught(x)); }
  try {
    try {
      const k19 = (x20) => {
        const v21 = ((-1.5) !== 9007199254740993.0);
        if (v21) {
          throw new E2((v21 ? "tab\tnl\n" : "Zz9"));
        }
        return (((x22) => [2, 100, 7, (-1073741826)].length))(Math.trunc(v1 / (-3)));
      };
    } catch (xe23) {
      if (!(xe23 instanceof E1)) throw xe23;
      const e23 = xe23.v;
      function k24(x25) {
        out(441, Math.round(((-0.0) + 3.0)));
        return f5([5], v1);
      }
      if ((((-Infinity) + 123456789012345680.0) !== (3.0 / 0.1))) {
        if ((9223372036854775806 < (-2))) {
          throw new E1((e23 * e23));
        }
      } else {
        const v26 = [v1, v1];
      }
    }
  } catch (x) { out(441, "caught " + caught(x)); }
  try {
    out(441, v1);
  } catch (x) { out(441, "caught " + caught(x)); }
}
program(441, p441);
