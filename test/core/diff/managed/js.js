// made by test/core/diff/managed/gen.py: seeds 1 to 296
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
let v1_1 = [7, 5, 1073741825];
let v2_1 = "";
let v3_1 = (-2);
function f4_1(n6, p7) {
  if ((n6 <= 0)) {
    return p7;
  }
  if ((v3_1 < (v3_1 + n6))) {
    return f4_1((n6 - 1), ((p7 + (-0.0)) - ((wm8) => wm8.k === 0 ? ((m8) => p7)(wm8.x) : wm8.k === 1 ? (({ x: m9, s: m10 }) => p7)(wm8) : ((m11, m12) => p7)(wm8.l, wm8.r))({ k: 2, l: { k: 0, x: (-4294967297) }, r: { k: 0, x: (-1) } })));
  }
  return g5_1((n6 - 1), Math.abs((p7 / 5e-324)));
}
function g5_1(n13, p14) {
  if ((n13 <= 0)) {
    return p14;
  }
  return f4_1((n13 - 1), p14);
}
function f15_1(n16, p17) {
  "use strict";
  tick();
  if ((n16 <= 0)) {
    return n16;
  }
  out(1, { k: 1, x: ((n16 + 3) + (v3_1 & 10)), s: `${(-n16)}` });
  return (((wm19) => wm19.k === 0 ? ((m19) => 2)(wm19.x) : wm19.k === 1 ? (({ x: m20, s: m21 }) => 7)(wm19) : ((m22, m23) => 3)(wm19.l, wm19.r))({ k: 2, l: { k: 0, x: (-7) }, r: { k: 0, x: (-1) } }) + f15_1((n16 - 2), p17));
}
function f24_1(n26, p27) {
  if ((n26 <= 0)) {
    return p27;
  }
  if ((1 !== (n26 + 255))) {
    return g25_1((n26 - 1), p27);
  }
  return g25_1((n26 - 1), ((true ? NaN : p27) + (p27 * p27)));
}
function g25_1(n28, p29) {
  "use strict";
  if ((n28 <= 0)) {
    return p29;
  }
  if ((v3_1 <= v3_1)) {
    return f24_1((n28 - 1), ((p29 - p29) - (0.5 * p29)));
  }
  return f24_1((n28 - 1), p29);
}
function f30_1(n31) {
  tick();
  if ((n31 <= 0)) {
    return (10 > v3_1);
  }
  for (let i33 = 0; i33 < 1; i33++) {
    tick();
    try {
      v1_1 = (((-1073741822) < n31) ? v1_1 : [(-1), 9223372036854775807, 100]);
      out(1, []);
      out(1, (1e308 | 0));
      out(1, (n31 + (v3_1 * v3_1)));
    } catch (xe34) {
      if (xe34 instanceof Fuel) throw xe34;
      out(1, Math.trunc(n31 / 3));
    }
    const v35 = ((1 !== 255) ? 5 : v3_1);
    const v36 = (v35 > i33);
    out(1, 3.0);
  }
  if (((-Infinity) !== (-9007199254740993.0))) {
    for (const i37 of [0, 1, 2, 3]) {
      tick();
      if ((i37 > n31)) {
        return ((n31 !== (-1)) ? (v3_1 <= v3_1) : (n31 <= v3_1));
      }
      out(1, v1_1);
    }
    var v38 = n31;
    try {
      out(1, (v2_1 + "a"));
      out(1, (((wm39) => wm39.k === 0 ? ((m39) => n31)(wm39.x) : wm39.k === 1 ? (({ x: m40, s: m41 }) => v3_1)(wm39) : ((m42, m43) => v3_1)(wm39.l, wm39.r))(((n31 <= n31) ? { k: 0, x: 100 } : { k: 0, x: (-3) })) + (((x44) => n31))(v3_1)));
      const v45 = (100 < n31);
    } catch (xe46) {
      if (xe46 instanceof Fuel) throw xe46;
      var v47 = n31;
    }
    var v48 = (v38 | 0);
  } else {
    v3_1 = (Math.max(9223372036854775808, v3_1) + f15_1(2, ((x49) => x49)));
    try {
      out(1, ((v3_1 + (-2)) + (((x50) => (-1)))(1073741823)));
      v1_1 = v1_1;
      out(1, f15_1(1, ((x51) => v3_1)));
      const v53 = ((x52) => 3);
    } finally {
      if ((v3_1 <= 1073741826)) {
        throw new E2(("Zz9" + "xyz"));
      }
    }
    v1_1 = [...[3]].reverse().map((x54) => new Array(1).fill(1073741826)[0]);
    try {
      function k55(x56) {
        const v57 = { k: 0, x: 9223372036854775807 };
        const v58 = v1_1;
        return ((v3_1 % n31) + (((x59) => x59))(2));
      }
    } finally {
      let v60 = v3_1;
      if ((v2_1 === v2_1)) {
        return (n31 === v60);
      }
    }
  }
  return ((true && true) || f30_1((n31 - 2)));
}
function p1() {
  try {
    try {
      const k61 = (x62) => {
        let v63 = (NaN >>> 0);
        return x62;
      };
      try {
        v2_1 = cuts((((v3_1 <= v3_1) ? (v3_1 <= 9223372036854775810) : ((-7) <= v3_1)) ? v2_1 : (v2_1 + "a")));
        for (var i64 = 0; i64 < 2; i64++) {
          tick();
          v2_1 = cuts((v2_1 + v2_1));
          out(1, (-v3_1));
          const v67 = [f15_1(5, k61), new Array(2).fill(i64)[0], (v3_1 * i64), fold((a66, x65) => v3_1, v3_1, v1_1)];
        }
        if (((-1.5) <= 0.5)) {
          throw new E1(fold((a69, x68) => v3_1, 255, v1_1));
        }
        try {
          out(1, v3_1);
          out(1, ((123456789012345680.0 | 0) - new Array(4).fill(v3_1)[3]));
          const v70 = v3_1;
        } catch (xe71) {
          if (xe71 instanceof Fuel) throw xe71;
          const v72 = v3_1;
          out(1, v1_1.map((x73) => x73));
        }
      } catch (xe74) {
        if (!(xe74 instanceof E1)) throw xe74;
        const e74 = xe74.v;
        v1_1 = cutl([e74, ...v1_1].map((x75) => (2147483649 + e74)));
      }
      if ((!(v3_1 < v3_1))) {
        try {
          if ((v3_1 <= v3_1)) {
            throw new E2((v2_1 + v2_1));
          }
          out(1, (Infinity * 0.0));
        } finally {
          out(1, new Array(5).fill(v3_1)[0]);
          out(1, f15_1(0, k61));
        }
        v2_1 = String(v1_1.length);
        out(1, Math.max(Math.round(123456789012345680.0), new Array(4).fill(v3_1)[0]));
        var v76 = f15_1(3, k61);
      } else {
        if ((v3_1 <= 1073741822)) {
          out(1, ((v3_1 % v3_1) + Math.trunc(9223372036854775806 / 1073741822)));
        }
      }
    } catch (xe77) {
      if (!(xe77 instanceof E1)) throw xe77;
      const e77 = xe77.v;
      function k78(x79) {
        out(1, (v3_1 * ((-1) % e77)));
        if ((fold((a81, x80) => (-2147483646), e77, v1_1) <= v3_1)) {
          out(1, (-(v3_1 + x79)));
          const v82 = (x79 === (-1));
        }
        return (-new Array(2).fill(0)[0]);
      }
    }
  } catch (x) { out(1, "caught " + caught(x)); }
  try {
    const f = (a83) => {
      let r = 0;
      switch (a83) {
        case 0: r += 1;
        case new Array(2).fill(v3_1)[0]: r += Math.min((2 + 3), ((wm85) => wm85.k === 0 ? ((m85) => v3_1)(wm85.x) : wm85.k === 1 ? (({ x: m86, s: m87 }) => m86)(wm85) : ((m88, m89) => v3_1)(wm85.l, wm85.r))({ k: 0, x: a83 })); break;
        default: r = -1;
        case 5: r -= 7;
      }
      return r;
    };
    out(1, [f(0), f(5), f(f15_1(5, ((x90) => x90))), f(1), f("0")]);
    lb: for (let i84 = 0; i84 < 3; i84++) {
      for (const x in { a: 1, b: 2 }) {
        if ((0.0 === Math.abs(5e-324))) continue lb;
        if (((i84 * v3_1) < (2 << 1))) break lb;
        out(1, x + i84);
      }
    }
  } catch (x) { out(1, "caught " + caught(x)); }
  try {
    out(1, f4_1(7, 0.1));
  } catch (x) { out(1, "caught " + caught(x)); }
  try {
    const f = async (a91) => {
      try {
        for (let i92 = 0; i92 < 2; i92++) { out(1, await a91 + i92); }
        if (f30_1(1)) throw new E1(a91);
        return v3_1;
      } finally { await 0; out(1, "fin"); }
    };
    f((v2_1.length << 61)).then((v) => out(1, v), (e) => out(1, caught(e)));
    f(1).catch((e) => 3).then((v) => out(1, [v]));
    (async () => { async function* ag() { yield 1; try { yield ((3.0 / 5e-324) >>> 0); } finally { out(1, "agf"); } } for await (const x of ag()) { out(1, x); if (x !== 1) break; } })();
    out(1, "sync");
  } catch (x) { out(1, "caught " + caught(x)); }
  try {
    out(1, v1_1);
  } catch (x) { out(1, "caught " + caught(x)); }
  try {
    out(1, v2_1);
  } catch (x) { out(1, "caught " + caught(x)); }
  try {
    out(1, v3_1);
  } catch (x) { out(1, "caught " + caught(x)); }
}
program(1, p1);

let v1_2 = 1e21;
function f2_2(n3) {
  tick();
  if ((n3 <= 0)) {
    return ("" === "0");
  }
  if (("q\"uo\\te" === ("tab\tnl\n" + ""))) {
    let v10 = ((wm5) => wm5.k === 0 ? ((m5) => n3)(wm5.x) : wm5.k === 1 ? (({ x: m6, s: m7 }) => n3)(wm5) : ((m8, m9) => n3)(wm5.l, wm5.r))({ k: 1, x: n3, s: "" });
    if ((v10 === n3)) {
      return (!false);
    }
  } else {
    try {
      v1_2 *= v1_2;
      out(2, (n3 * (-2)));
      v1_2 = v1_2;
      out(2, n3);
    } finally {
      v1_2 += v1_2;
    }
    for (const i11 of [0, 1, 2]) {
      tick();
      let v12 = i11;
      v12 = (-3);
      let v13 = { k: 0, x: (-9223372036854775806) };
    }
    out(2, (((x14) => ((n3 / n3) | 0)))(((n3 <= n3) ? 10 : n3)));
  }
  for (var i15 = 0; i15 < 2; i15++) {
    tick();
    out(2, ((((n3 <= n3) ? n3 : n3) / 2) | 0));
    for (let i16 = 0; i16 < 1; i16++) {
      tick();
      let v17 = i15;
      const v18 = v17;
      const v19 = [9007199254740990, 7, 9007199254740990, (-1)];
      const v20 = v19;
    }
    if (false) {
      v1_2 += v1_2;
      const v21 = 100;
    } else {
      if ((100 < (-1))) {
        return ((1 === (-2147483646)) && (i15 < 7));
      }
    }
  }
  for (let i22 = 0; i22 < 1; i22++) {
    tick();
    try {
      out(2, (i22 + n3));
      var v23 = n3;
      const v24 = [];
    } finally {
      if ((true && (n3 <= n3))) {
        throw new E1(((wm25) => wm25.k === 0 ? ((m25) => m25)(wm25.x) : wm25.k === 1 ? (({ x: m26, s: m27 }) => n3)(wm25) : ((m28, m29) => n3)(wm25.l, wm25.r))({ k: 0, x: (-1) }));
      }
      const v30 = i22;
    }
  }
  return (true || f2_2((n3 - 2)));
}
const f31_2 = function (n33, p34, p35, p36) {
  if ((n33 <= 0)) {
    return p35;
  }
  return g32_2((n33 - 1), ((n33 !== 255) ? Math.max(p36, (-1)) : (255 % n33)), (4294967295 - p34), (((x37) => (p34 * x37)))(Math.round(p35)));
};
function g32_2(n38, p39, p40, p41) {
  if ((n38 <= 0)) {
    return p40;
  }
  return f31_2((n38 - 1), (-2), ((wm42) => wm42.k === 0 ? ((m42) => (1e-7 / p40))(wm42.x) : wm42.k === 1 ? (({ x: m43, s: m44 }) => (p40 / v1_2))(wm42) : ((m45, m46) => v1_2)(wm42.l, wm42.r))(((p41 > 7) ? { k: 2, l: { k: 0, x: 1073741824 }, r: { k: 0, x: (-1) } } : { k: 2, l: { k: 0, x: 2147483648 }, r: { k: 0, x: (-3) } })), (Math.trunc(p39 / (-1)) - (0.5 | 0)));
}
const f47_2 = function (n49, p50) {
  if ((n49 <= 0)) {
    return p50;
  }
  if ((((-1) === 9223372036854775808) ? (p50 !== p50) : (n49 !== p50))) {
    return g48_2((n49 - 1), ((((x51) => x51))(n49) - new Array(2).fill(p50)[0]));
  }
  return g48_2((n49 - 1), (((x52) => (n49 % 10)))((((x53) => p50))(1)));
};
function g48_2(n54, p55) {
  if ((n54 <= 0)) {
    return p55;
  }
  if (((v1_2 + v1_2) < ((wm56) => wm56.k === 0 ? ((m56) => 123456789012345680.0)(wm56.x) : wm56.k === 1 ? (({ x: m57, s: m58 }) => v1_2)(wm56) : ((m59, m60) => v1_2)(wm56.l, wm56.r))({ k: 1, x: p55, s: "" }))) {
    return f47_2((n54 - 1), n54);
  }
  return f47_2((n54 - 1), (("Zz9" === "q\"uo\\te") ? n54 : (p55 ^ n54)));
}
function p2() {
  try {
    if ((f2_2(4) ? ((9223372036854775806 <= 2147483648) ? ((-2) > (-4294967296)) : ((-1) === (-3))) : ((0 > (-7)) || (1 <= 100)))) {
      if ((((3 === 3) || (100 <= (-9223372036854775810))) ? (4294967296 <= (-9007199254740992)) : (255 < 1073741824))) {
        out(2, fold((a62, x61) => (x61 - a62), (0 + 0), ((wm63) => wm63.k === 0 ? ((m63) => [(-7), 5])(wm63.x) : wm63.k === 1 ? (({ x: m64, s: m65 }) => [9223372036854775808, 10, 1])(wm63) : ((m66, m67) => [3, (-1), 3])(wm63.l, wm63.r))({ k: 1, x: 1, s: "" })));
        let v68 = ((0 / 10) | 0);
        v68 = new Array(2).fill((-9223372036854775810))[0];
        out(2, { k: 0, x: (v68 & v68) });
      } else {
        if (((-9223372036854775808) !== 4294967296)) {
          throw new E1((2 + 9007199254740992));
        }
        if ((0 <= 7)) {
          var v69 = "";
          var v70 = (-0.0);
        }
      }
      out(2, [1073741824, 100]);
    }
  } catch (x) { out(2, "caught " + caught(x)); }
  try {
    const it = { [Symbol.iterator]() { let n = 0; return { next: () => ({ value: n++, done: n > 3 }), return() { out(2, "return"); return {}; } }; } };
    let [a71 = 9, , b72 = ((1 - 9223372036854775807) * new Array(5).fill((-4294967297))[0])] = it;
    const { p: { q: c73 = a71 } = {}, ...rest } = { p: undefined, u: b72, v: 2 };
    out(2, [a71, b72, c73, rest.u, rest.v, rest.p, "p" in rest]);
    [a71, b72] = [b72, a71];
    const f = (a71, b72 = a71 + 1, ...r) => [a71, b72, r.length, ...r];
    out(2, f(...[((-7) << 1), ...[...[3], ...[]]]));
    out(2, f((((-3) * (-3)) + (100 + 4294967294)), undefined, ((((x74) => x74))(4294967295) % (5 | (-1)))));
    for (const x of it) { if (x > 4) break; out(2, f47_2(150, 4294967297)); }
  } catch (x) { out(2, "caught " + caught(x)); }
  try {
    const fs = [];
    for (let i75 = 0; i75 < 4; i75++) {
      let a76 = (((i75 <= i75) || ((-2) < i75)) ? 100 : [1, 3, 1073741825].reduce((a78, x77) => a78, (-7)));
      if (i75 === 4) continue;
      fs.push(() => a76 + i75, () => (i75++, a76));
      out(2, "0");
    }
    out(2, fs.map((f) => f()));
    out(2, fs.map((f) => f()));
  } catch (x) { out(2, "caught " + caught(x)); }
  try {
    function* gen(x79) {
      try {
        for (let y80 = 0; y80 < 4; y80++) {
          const got = yield [x79, x79].length;
          if (got !== undefined) out(2, got);
          try {
            const v81 = [];
            out(2, x79);
            out(2, v81.reduce((a83, x82) => x79, x79));
            if ((y80 > 7)) {
              throw new E1((((x84) => (-3)))(y80));
            }
          } catch (xe85) {
            if (!(xe85 instanceof E2)) throw xe85;
            const e85 = xe85.v;
            out(2, [(-9007199254740992), 2, 7]);
            out(2, (v1_2 | 0));
          }
        }
      } catch (e) {
        if (!(e instanceof E1)) throw e;
        yield e.v;
      } finally {
        out(2, "closing");
        yield 77;
      }
      return x79;
    }
    function* deleg() { const r = yield* gen(5); out(2, r); yield r; }
    const it = gen(5);
    const step = (r) => out(2, [r.value, r.done]);
    step(it.next()); step(it.next(3)); step(it.throw(new E1(9))); for (const v of it) { out(2, v); if (v > 0) break; }
    step(it.next());
  } catch (x) { out(2, "caught " + caught(x)); }
  try {
    out(2, v1_2);
  } catch (x) { out(2, "caught " + caught(x)); }
}
program(2, p2);

let v1_90 = 3;
function f2_90() {
  for (const i4 of [0, 1]) {
    tick();
    if ((i4 <= (v1_90 ^ i4))) {
      v1_90 = ((-3) << 5);
      out(90, ("".length - (((x5) => v1_90))(v1_90)));
      const v6 = [v1_90, Math.trunc(i4 / 7), (2 * v1_90)];
    } else {
      v1_90 = (((x7) => v1_90))(v1_90);
    }
    try {
      out(90, 9007199254740993.0);
      out(90, new Array(5).fill(2).length);
      if (((v1_90 < v1_90) ? (2 === 5) : (v1_90 === v1_90))) {
        break;
      }
    } finally {
      let v8 = v1_90;
      var v9 = [4294967294, 2];
    }
  }
  return ((((x10) => v1_90))(v1_90) * (v1_90 - v1_90));
}
function p90() {
  try {
    if ((((-Infinity) - (-Infinity)) < (3.0 - 0.5))) {
      v1_90 = Math.trunc((([255].reduce((a12, x11) => v1_90, v1_90) / 7) | 0) / "".length);
      v1_90 = v1_90;
    } else {
      let v13 = cutl([(v1_90 + v1_90), ...[v1_90, v1_90]]);
      v1_90 = v1_90;
      const v14 = (new Array(4).fill(v1_90)[0] % Math.trunc(v1_90 / v1_90));
    }
  } catch (x) { out(90, "caught " + caught(x)); }
  try {
    try {
      if ((7 <= v1_90)) {
        throw new E2("a");
      }
    } catch (xe15) {
      if (!(xe15 instanceof E1)) throw xe15;
      const e15 = xe15.v;
      for (let i16 = 0; i16 < 1; i16++) {
        tick();
        const v17 = (i16 + 0);
      }
    }
  } catch (x) { out(90, "caught " + caught(x)); }
  try {
    out(90, f2_90());
  } catch (x) { out(90, "caught " + caught(x)); }
  try {
    out(90, ((~~0.0) % (((x18) => v1_90))((-2))));
  } catch (x) { out(90, "caught " + caught(x)); }
  try {
    out(90, v1_90);
  } catch (x) { out(90, "caught " + caught(x)); }
}
program(90, p90);

const v1_94 = [(-9007199254740992), 100, 100, 2];
function f2_94(n4, p5, p6) {
  if ((n4 <= 0)) {
    return p5;
  }
  return g3_94((n4 - 1), (~~((-0.0) - 1e308)), ((NaN | 0) % 10));
}
function g3_94(n7, p8, p9) {
  if ((n7 <= 0)) {
    return p8;
  }
  if (((!(p9 <= (-7))) || (!(p9 < p8)))) {
    return f2_94((n7 - 1), p9, (-new Array(2).fill(p8)[0]));
  }
  return f2_94((n7 - 1), p9, ((n7 % p9) + ((n7 <= p8) ? n7 : n7)));
}
const f10_94 = function (p11, p12, p13) {
  return (((p12 !== p12) ? ((-2) % p12) : ((wm14) => wm14.k === 0 ? ((m14) => p12)(wm14.x) : wm14.k === 1 ? (({ x: m15, s: m16 }) => p12)(wm14) : ((m17, m18) => p12)(wm14.l, wm14.r))({ k: 0, x: 1073741825 })) - p11);
};
function f19_94(p20, p21) {
  for (let i22 = 0; i22 < 3; i22++) {
    tick();
    for (const i23 of [0, 1, 2, 3, 4]) {
      tick();
      out(94, (i22 % 2));
      if ((123456789012345680.0 <= 123456789012345680.0)) {
        continue;
      }
      const v24 = v1_94;
      const v25 = { k: 0, x: (-3) };
    }
    const v27 = f10_94(i22, i22, ((x26) => x26));
  }
  try {
    if ((p20 > p20)) {
      const v28 = p21;
      out(94, Math.trunc(p20 / (-1)));
    } else {
      let v29 = (p20 === 10);
      v29 = ((-0.0) !== 0.1);
      var v30 = new Array(1).fill(p20);
    }
    out(94, ((((x31) => (-9007199254740992)))(100) + p20));
    out(94, (((p20 !== (-2)) ? p20 : p20) + (p20 ^ p20)));
    try {
      out(94, { k: 2, l: { k: 0, x: 2 }, r: { k: 0, x: 100 } });
    } catch (xe32) {
      if (xe32 instanceof Fuel) throw xe32;
      if ((p20 === p20)) {
        throw new E1(1);
      }
      const v33 = v1_94;
    }
  } finally {
    try {
      let v34 = { k: 0, x: 3 };
      const v35 = p20;
    } finally {
      var v36 = "";
      function k37(x38) {
        let v39 = x38;
        if ((p20 > p20)) {
          return ((wm40) => wm40.k === 0 ? ((m40) => x38)(wm40.x) : wm40.k === 1 ? (({ x: m41, s: m42 }) => p20)(wm40) : ((m43, m44) => 7)(wm40.l, wm40.r))(((v39 !== x38) ? { k: 0, x: 100 } : { k: 0, x: (-2) }));
        }
        return ((p20 > p20) ? f2_94(1, p20, (-2)) : (x38 + x38));
      }
    }
    const v45 = (p20 & p20);
    return [];
  }
  out(94, (p20 - f2_94(150, p20, p20)));
  return [p20, (-2147483648), p20, p20].map((x46) => (p20 & p20));
}
function p94() {
  try {
    for (const i47 of [0, 1]) {
      tick();
      let v48 = [];
    }
  } catch (x) { out(94, "caught " + caught(x)); }
  try {
    const a49 = (4294967298 << 2), b50 = ((false && (100 > 10)) ? 255 : ((255 !== (-9223372036854775809)) ? NaN : 2.5));
    out(94, [a49 | 0, a49 >>> 0, ~~b50, a49 << 3, Math.imul(a49, a49), Math.fround(b50), Math.clz32(a49), a49 ** 2, a49 % 3, -a49 % 3]);
    out(94, [String(b50), a49.toString(16), b50.toString(2).slice(0, 40), b50.toFixed(2), b50.toPrecision(4), b50.toExponential(3), parseInt(b50), parseFloat("1e3x"), Number(" 12 "), Number(""), +"0x1f", +"z"]);
    out(94, [b50 === b50, Object.is(b50, -0), b50 < a49, a49 == String(a49), [b50].includes(b50), [b50].indexOf(b50), Math.sign(b50), 1 / b50, Math.max(a49, b50), Math.hypot(b50, 3), Number.isInteger(b50), Number.isSafeInteger(a49)]);
  } catch (x) { out(94, "caught " + caught(x)); }
  try {
    class P {
      #x = v1_94.map((x55) => 255).reduce((a54, x53) => fold((a57, x56) => x53, a54, [9223372036854775808]), Math.trunc((-7) / 3)); static n = 0; y = this.x + 1;
      constructor(q) { P.n++; this.z = q; }
      get x() { return this.#x; }
      set x(a51) { this.#x = new Array(1).fill(2)[3]; out(94, "set"); }
      m(a51) { return this.x + a51; }
      static has(o) { return #x in o; }
    }
    class Q extends P {
      constructor() { super(((2 * 10) & v1_94.reduce((a59, x58) => a59, (-7)))); }
      m(a51) { return super.m(a51) * 2; }
      get ["c" + 1]() { return new.target; }
    }
    const b52 = new Q();
    b52.x += 3; b52.x++;
    out(94, [b52.x, b52.y, b52.z, b52.m(2), P.n, P.has(b52), P.has({}), b52.c1]);
    const o = { v: 1, get w() { return this.v++; }, set w(a51) { this.v = a51 * 2; } };
    o.w = o.w + o.w; o.w ||= 5; o.u ??= f19_94((-2147483649), "0").reduce((a61, x60) => (a61 - x60), (((-1) / 7) | 0));
    out(94, [o.v, o.w, o.u, o?.q?.r]);
  } catch (x) { out(94, "caught " + caught(x)); }
  try {
    out(94, v1_94);
  } catch (x) { out(94, "caught " + caught(x)); }
}
program(94, p94);

const v1_134 = 1e21;
function f2_134(l3, p4) {
  tick();
  return (l3.length === 0 ? p4 : (([h5, ...t6]) => (f2_134(t6, (p4 + 9223372036854775810)) - [1073741823, 1, 2147483650, 3].reduce((a8, x7) => a8, p4)))(l3));
}
const f9_134 = function (n10, p11, p12) {
  "use strict";
  tick();
  if ((n10 <= 0)) {
    return cuts(("0" + "a"));
  }
  try {
    out(134, (("xyz" + "q\"uo\\te") + ("q\"uo\\te" + "q\"uo\\te")));
    if (((v1_134 / NaN) === Math.abs(v1_134))) {
      const k14 = (x15) => {
        if ((!(5 === x15))) {
          return [(-4294967298), (-7), 100, 1].length;
        }
        out(134, (((-2) | p12) + f2_134([], 2)));
        return Math.min(new Array(1).fill(4294967297)[0], (3 + x15));
      };
    }
    var v16 = n10;
    if ((255 === (v16 << 40))) {
      out(134, { k: 1, x: 7, s: "q\"uo\\te" });
    } else {
      out(134, ((n10 !== n10) ? { k: 0, x: (-2) } : { k: 0, x: 1073741824 }));
      let v17 = "tab\tnl\n";
      if (((-1) !== n10)) {
        return v17;
      }
    }
  } catch (xe18) {
    if (xe18 instanceof Fuel) throw xe18;
    out(134, (((-7) - p12) - (p11)(n10)));
    if ((p12 <= p12)) {
      return cuts(("tab\tnl\n" + ""));
    }
  }
  return cuts((("xyz" + "") + f9_134((n10 - 1), p11, new Array(5).fill(n10)[0])));
};
function f19_134(n20, p21, p22) {
  tick();
  if ((n20 <= 0)) {
    return (3.0 >>> 0);
  }
  const v26 = [1073741822, 0, 2, (-1)].map((x25) => x25).map((x24) => f2_134([(-2147483649), (-4294967298), (-2)], x24));
  return (f19_134((n20 - 1), p21, ("" + n20)) + (1 + n20));
}
function p134() {
  try {
    for (let i27 = 0; i27 < 3; i27++) {
      tick();
      out(134, (1073741826 <= 2));
    }
  } catch (x) { out(134, "caught " + caught(x)); }
  try {
    const f = function (a28) {
      outer: for (let i29 = 0; i29 < 3; i29++) {
        try {
          try {
            if ((i29 > a28)) return a28;
            if ((a28 !== a28)) {
              return (a28 % 7);
            }
          } finally {
            out(134, "inner");
            if (i29 > 0) continue outer;
          }
        } catch (e) {
          continue;
        } finally {
          a28++;
          
        }
      }
      return ((a28 > a28) ? Math.max(9223372036854775807, a28) : (-a28));
    };
    out(134, f(((255 * 7) << 5)));
    out(134, f(3));
  } catch (x) { out(134, "caught " + caught(x)); }
  try {
    out(134, f9_134(0, ((x30) => (x30 * x30)), (((-9007199254740991) <= (-2)) ? 9007199254740992 : (-1))));
  } catch (x) { out(134, "caught " + caught(x)); }
  try {
    const f = (a31) => {
      let r = 0;
      switch (a31) {
        case 0: r += 1;
        case (((x33) => f2_134([0], x33)))(((1073741826 / 10) | 0)): r += ((a31 + a31) ^ (a31 - 7)); break;
        default: r = -1;
        case 5: r -= 7;
      }
      return r;
    };
    out(134, [f(0), f(5), f((9007199254740990 | ((-9007199254740994) - (-4294967295)))), f(1), f("0")]);
    lb: for (let i32 = 0; i32 < 3; i32++) {
      for (const x in { a: 1, b: 2 }) {
        if (([].reduce((a35, x34) => a35, i32) > (i32 + i32))) continue lb;
        if (((0.1 === v1_134) && (i32 === i32))) break lb;
        out(134, x + i32);
      }
    }
  } catch (x) { out(134, "caught " + caught(x)); }
  try {
    out(134, v1_134);
  } catch (x) { out(134, "caught " + caught(x)); }
}
program(134, p134);

const v1_135 = 255;
let v2_135 = [];
const f3_135 = function (n4) {
  "use strict";
  tick();
  if ((n4 <= 0)) {
    return v1_135;
  }
  try {
    const v7 = ((x6) => (~~1e308));
    try {
      out(135, [...v2_135, ...v2_135]);
      if (((1 < n4) && (v1_135 !== 10))) {
        return Math.min(n4, n4);
      }
      v2_135 = [...v2_135].reverse();
    } catch (xe8) {
      if (!(xe8 instanceof E1)) throw xe8;
      const e8 = xe8.v;
      if ((!(9007199254740991 !== (-9007199254740990)))) {
        return (v1_135 | v1_135);
      }
    }
    out(135, (Math.trunc((-0.0)) + (n4 >> 62)));
  } finally {
    for (const i9 of [0, 1, 2, 3, 4]) {
      tick();
      out(135, ("q\"uo\\te" + "a"));
    }
    if ((((n4 !== n4) || true) && (0.0 < 3.0))) {
      out(135, ((n4 - n4) | (v1_135 % (-3))));
    }
  }
  const k10 = (x11) => {
    "use strict";
    out(135, ((x11 - x11) % (-1)));
    return 5;
  };
  return (f3_135((n4 - 1)) - (1e-7 >>> 0));
};
function p135() {
  var v12 = (0.0 | 0);
  try {
    out(135, f3_135(4));
  } catch (x) { out(135, "caught " + caught(x)); }
  try {
    const f = async (a13) => {
      try {
        for (let i14 = 0; i14 < 2; i14++) { out(135, await a13 + i14); }
        if (((((-4294967294) / v1_135) | 0) !== (v1_135 % a13))) throw new E1(a13);
        return new Array(4).fill(7)[(-1)];
      } finally { await 0; out(135, "fin"); }
    };
    f(((v1_135 + v1_135) * (v1_135 | v12))).then((v) => out(135, v), (e) => out(135, caught(e)));
    f(1).catch((e) => 3).then((v) => out(135, [v]));
    (async () => { async function* ag() { yield 1; try { yield (f3_135(2) + f3_135(3)); } finally { out(135, "agf"); } } for await (const x of ag()) { out(135, x); if (x !== 1) break; } })();
    out(135, "sync");
  } catch (x) { out(135, "caught " + caught(x)); }
  try {
    out(135, v12);
  } catch (x) { out(135, "caught " + caught(x)); }
  try {
    out(135, v1_135);
  } catch (x) { out(135, "caught " + caught(x)); }
  try {
    out(135, v2_135);
  } catch (x) { out(135, "caught " + caught(x)); }
}
program(135, p135);

function p260() {
  var v1 = 7;
  let v2 = "0";
  function f3(l4, p5) {
    "use strict";
    tick();
    return (l4.length === 0 ? [255, 9223372036854775808, 3].reduce((a11, x10) => v1, v1) : (([h6, ...t7]) => ((v1 + v1) + f3(t7, [2, 0, 0].reduce((a9, x8) => (-2147483650), h6))))(l4));
  }
  function f12(l13, p14) {
    tick();
    return (l13.length === 0 ? (p14 % 2) : (([h15, ...t16]) => (((wm17) => wm17.k === 0 ? ((m17) => 255)(wm17.x) : wm17.k === 1 ? (({ x: m18, s: m19 }) => v1)(wm17) : ((m20, m21) => v1)(wm17.l, wm17.r))({ k: 2, l: { k: 0, x: 3 }, r: { k: 0, x: (-9223372036854775806) } }) + f12(t16, f3([7], v1))))(l13));
  }
  const v22 = { k: 0, x: v1 };
  try {
    const it = { [Symbol.iterator]() { let n = 0; return { next: () => ({ value: n++, done: n > 5 }), return() { out(260, "return"); return {}; } }; } };
    let [a23 = 9, , b24 = (-(v1 - v1))] = it;
    const { p: { q: c25 = a23 } = {}, ...rest } = { p: undefined, u: b24, v: 2 };
    out(260, [a23, b24, c25, rest.u, rest.v, rest.p, "p" in rest]);
    [a23, b24] = [b24, a23];
    const f = (a23, b24 = a23 + 1, ...r) => [a23, b24, r.length, ...r];
    out(260, f(...[5, 2147483650, (-7)]));
    out(260, f(((!false) ? new Array(2).fill(v1)[0] : (v1 - v1)), undefined, v1));
    for (const x of it) { if (x > 4) break; const v26 = { k: 0, x: 5 }; }
  } catch (x) { out(260, "caught " + caught(x)); }
  try {
    const o = { valueOf() { out(260, "v"); return (v1 + [].reduce((a29, x28) => v1, 0)); }, toString() { return "o"; }, [1 + 1]: 3, b: v1 };
    out(260, [o + 1, `${o}`, o * 2, o > 3, o == 5, [o] + "", o[2], delete o.b, "b" in o, Object.keys(o).join()]);
    const a27 = Object.create({ z: 1, get w() { return this.k + 1; } }, { k: { value: 4 } });
    a27.k = 9; a27.z++;
    out(260, [a27.k, a27.w, a27.z, a27.hasOwnProperty("z"), JSON.stringify(a27)]);
    (function () { "use strict"; a27.k = 1; })();
  } catch (x) { out(260, "caught " + caught(x)); }
  const v30 = (((1e308 + 2.5) / Math.abs((-0.0))) - (0.5 - ((v1 === v1) ? 1e-7 : (-0.0))));
  try {
    out(260, v22);
  } catch (x) { out(260, "caught " + caught(x)); }
  try {
    out(260, v30);
  } catch (x) { out(260, "caught " + caught(x)); }
  try {
    out(260, v1);
  } catch (x) { out(260, "caught " + caught(x)); }
  try {
    out(260, v2);
  } catch (x) { out(260, "caught " + caught(x)); }
}
program(260, p260);

function p267() {
  let v1 = 3;
  let v2 = 1e308;
  function f3(n4, p5) {
    tick();
    if ((n4 <= 0)) {
      return ("" + (-9007199254740992));
    }
    try {
      if (((7 !== n4) && (n4 <= n4))) {
        return "tab\tnl\n";
      }
      try {
        out(267, Math.trunc(p5));
        v2 *= p5;
        v2 = Math.sqrt(0.5);
        const v7 = n4;
      } finally {
        var v8 = [4294967298, (-7), (-7), (-7)];
        let v9 = n4;
        return "q\"uo\\te";
      }
      try {
        if ((p5 === v2)) {
          throw new E1(new Array(1).fill(v1)[0]);
        }
      } catch (xe10) {
        if (xe10 instanceof Fuel) throw xe10;
        const v11 = "0";
        out(267, fold((a13, x12) => ((wm15) => wm15.k === 0 ? ((m15) => (-2147483650))(wm15.x) : wm15.k === 1 ? (({ x: m16, s: m17 }) => m16)(wm15) : ((m18, m19) => (-2147483647))(wm15.l, wm15.r))((false ? { k: 0, x: (-7) } : { k: 0, x: 9007199254740993 })), ((-2) % (-1)), [(-7)].map((x14) => x14)));
      }
    } catch (xe20) {
      if (!(xe20 instanceof E2)) throw xe20;
      const e20 = xe20.v;
      try {
        out(267, ((v1 > v1) || (v1 > v1)));
        const v21 = new Array(1).fill(Math.max(1, v1));
        v21[imod(fold((a23, x22) => a23, n4, [2147483647, 10, (-9007199254740993)]), v21.length)] = ((n4 * n4) + [10, 5, 255, (-3)].reduce((a25, x24) => x24, (-2)));
      } catch (xe26) {
        if (!(xe26 instanceof E1)) throw xe26;
        const e26 = xe26.v;
        let v27 = v1;
      }
    }
    v1 = ((((-2) << 2) + new Array(4).fill(n4)[0]) + ((n4 - v1) - (-n4)));
    if (((n4 === 1073741823) || (v1 !== 7))) {
      return cuts(("0" + "a"));
    }
    return cuts(("a" + f3((n4 - 1), (p5 + p5))));
  }
  try {
    const mk = (a28 = v1) => { let n = a28; return { inc: (k = 1) => (n += k), get: () => n, set: function (b29) { arguments[0] = b29 + 1; n = b29; return arguments.length; } }; };
    const p = mk(), q = mk((-"xyz".length));
    p.inc(); p.inc(new Array(2).fill(v1)[0]); q.inc(p.get());
    out(267, [p.set(4, 5), p.get(), q.get()]);
    try { out(267, zz); let zz = 1; } catch (e) { out(267, e.name); }
    out(267, typeof undeclared + [1, 2, 3].map(parseInt) + hoisted(2));
    function hoisted(a28) { if (a28) { return Math.round(((a28 <= 7) ? (-1.5) : v2)); } }
  } catch (x) { out(267, "caught " + caught(x)); }
  try {
    const a30 = BigInt(Math.trunc((-(v1 % 3)) % 1e15) || 0), b31 = BigInt(Math.trunc(100 % 1e15) || 0);
    out(267, [a30 * a30, (a30 << 65n) - b31, a30 ** 5n, -a30 >> 3n, a30 & b31, a30 ^ -b31, ~a30, BigInt.asIntN(64, a30 * a30 * a30), BigInt.asUintN(33, b31), a30 < b31, a30 == Number(a30), typeof a30]);
    out(267, a30 / b31);
    out(267, a30 % (b31 || 7n));
    out(267, a30 + 1);
  } catch (x) { out(267, "caught " + caught(x)); }
  try {
    out(267, f3(0, (1e-7 + v2)));
  } catch (x) { out(267, "caught " + caught(x)); }
  try {
    out(267, v1);
  } catch (x) { out(267, "caught " + caught(x)); }
  try {
    out(267, v2);
  } catch (x) { out(267, "caught " + caught(x)); }
}
program(267, p267);

function p291() {
  let v1 = 2147483650;
  let v2 = (-7);
  function f3(p4) {
    "use strict";
    return ((-new Array(3).fill(v1).length) - (p4 - (-p4)));
  }
  try {
    function* gen(x5) {
      try {
        for (let y6 = 0; y6 < 4; y6++) {
          const got = yield (((x7) => ((-3) - 4294967298)))(x5);
          if (got !== undefined) out(291, got);
          try {
            v1 = Math.max(v2, x5);
            v2 = Math.min(v2, x5);
          } catch (xe8) {
            if (!(xe8 instanceof E1)) throw xe8;
            const e8 = xe8.v;
            out(291, 0);
            v2 = (((x9) => e8))(100);
          }
        }
      } catch (e) {
        if (!(e instanceof E1)) throw e;
        yield e.v;
      } finally {
        out(291, "closing");
        yield 77;
      }
      return x5;
    }
    function* deleg() { const r = yield* gen(Math.round((Infinity - 0.1))); out(291, r); yield r; }
    const it = deleg();
    const step = (r) => out(291, [r.value, r.done]);
    step(it.next()); step(it.next(3)); step(it.return(8)); for (const v of it) { out(291, v); if (v > 9) break; }
    step(it.next());
  } catch (x) { out(291, "caught " + caught(x)); }
  try {
    const fs = [];
    for (var i10 = 0; i10 < 4; i10++) {
      var a11 = ((v1 + 10) % (v2 + v1));
      if (i10 === 3) continue;
      fs.push(() => a11 + i10, () => (i10++, a11));
      out(291, ((-v2) + ((-7) % 2)));
    }
    out(291, fs.map((f) => f()));
    out(291, fs.map((f) => f()));
  } catch (x) { out(291, "caught " + caught(x)); }
  try {
    const a12 = BigInt(Math.trunc(Math.trunc(((-1.5) * (-Infinity))) % 1e15) || 0), b13 = BigInt(Math.trunc(((4294967296 + 10) % 2) % 1e15) || 0);
    out(291, [a12 * a12, (a12 << 65n) - b13, a12 ** 5n, -a12 >> 3n, a12 & b13, a12 ^ -b13, ~a12, BigInt.asIntN(64, a12 * a12 * a12), BigInt.asUintN(33, b13), a12 < b13, a12 == Number(a12), typeof a12]);
    out(291, a12 / b13);
    out(291, a12 % (b13 || 7n));
    out(291, a12 + 1);
  } catch (x) { out(291, "caught " + caught(x)); }
  try {
    out(291, v1);
  } catch (x) { out(291, "caught " + caught(x)); }
  try {
    out(291, v2);
  } catch (x) { out(291, "caught " + caught(x)); }
}
program(291, p291);

let v1_296 = (-3);
function f2_296(n3) {
  tick();
  if ((n3 <= 0)) {
    return Math.min(v1_296, v1_296);
  }
  const v4 = f2_296((n3 - 1));
  v1_296 = (-7);
  v1_296 = new Array(2).fill(n3)[5];
  return (v4 - f2_296((n3 - 1)));
}
const f5_296 = function (n7, p8) {
  if ((n7 <= 0)) {
    return p8;
  }
  return g6_296((n7 - 1), [v1_296, ...[]].reduce((a10, x9) => ((p8 <= v1_296) ? 4294967297 : n7), (n7 - n7)));
};
function g6_296(n11, p12) {
  "use strict";
  if ((n11 <= 0)) {
    return p12;
  }
  if (((n11 !== v1_296) && (Infinity !== 3.0))) {
    return g6_296((n11 - 1), ((wm13) => wm13.k === 0 ? ((m13) => n11)(wm13.x) : wm13.k === 1 ? (({ x: m14, s: m15 }) => (v1_296 % v1_296))(wm13) : ((m16, m17) => 10)(wm13.l, wm13.r))({ k: 0, x: 255 }));
  }
  return f5_296((n11 - 1), new Array(2).fill((-7)).length);
}
function p296() {
  try {
    if ((((-0.0) - (-0.0)) < 3.0)) {
      let v18 = (f5_296(60, v1_296) << 40);
    }
  } catch (x) { out(296, "caught " + caught(x)); }
  try {
    const a19 = [...[2], 3, 1, 2];
    a19[a19.length + 1] = (255 + (((x20) => v1_296))(v1_296));
    out(296, a19);
    out(296, a19.slice(-3, -1));
    out(296, a19.splice(1, 2, 8, 9, 10));
    a19.length = 4;
    out(296, [...a19].sort((x, y) => y - x));
    out(296, [a19.indexOf(9), a19.at(-1), a19.join("-"), a19.some((x) => x > 5), a19.findLast((x) => x < 100), a19.flatMap((x) => [x, x]).length]);
    const t = new Int32Array([((((x21) => x21))(v1_296) - (1e-7 | 0)), v1_296, 3]), u = new Uint8ClampedArray([((((x22) => x22))(v1_296) + (100 & v1_296)), 3.0]), h = new Float32Array([((1e-7 * Infinity) * ((wm23) => wm23.k === 0 ? ((m23) => 1e21)(wm23.x) : wm23.k === 1 ? (({ x: m24, s: m25 }) => Infinity)(wm23) : ((m26, m27) => (-1.5))(wm23.l, wm23.r))({ k: 0, x: 0 }))]);
    t[0] += t[1]; t[5] = 1;
    out(296, [t[0], t[1], t[5], u[0], u[1], h[0], t.length]);
  } catch (x) { out(296, "caught " + caught(x)); }
  try {
    out(296, f2_296(4));
  } catch (x) { out(296, "caught " + caught(x)); }
  try {
    v1_296 = [(-3), 100, (-3)].map((x31) => v1_296).filter((x30) => (3 !== x30)).reduce((a29, x28) => (((x32) => [255, (-1073741824), 2147483650, (-9223372036854775806)].reduce((a34, x33) => x32, x32)))((5 >>> 1)), new Array(5).fill(2147483650)[0]);
  } catch (x) { out(296, "caught " + caught(x)); }
  try {
    out(296, v1_296);
  } catch (x) { out(296, "caught " + caught(x)); }
}
program(296, p296);
