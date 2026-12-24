#!/usr/bin/env python3
"""Random Rust programs of one right answer for Arbace's roads for Rust (doc/rust/FRONTEND-SURVEY.md, "As built: random Rust programs").

Usage: python3 -I gen.py --out FILE.rs [--families F,...] [--bare] [--without FILE] LO-HI     the cases of seeds LO..HI in one program
       python3 -I gen.py --list

A case is a seed: a module cSEED of its own items and a function run, of one family (the seed's turn among the families named).
main runs each case under catch_unwind and prints "== SEED FAMILY" before it, a panic's message and place after it, so a line
that differs names its case; with an argument, main begins at that case (what follows one that ended the process is still run).
The same seed, families and generator give the same case. Every case is deterministic by the language: no address, no time, no
hash order, no NaN's bits. --bare: a program without std, of the families written, names, assoc, arrays, drops, macros, pats, clos and flow2, which print
integers by C's printf (the front's route with no record: test/core/k2/probes/run.bash). --without: a file of seeds left out (what rustc refuses, the generator's fault).
"""
import random
import sys

INTS = ["i8", "i16", "i32", "i64", "i128", "isize", "u8", "u16", "u32", "u64", "u128", "usize"]
BITS = {t: 64 if t.endswith("size") else int(t[1:]) for t in INTS}
FLOATS = ["f32", "f64"]


def signed(t):
    return t[0] == "i"


class G:
    """A case's text: its items (module level) and its statements, with the variables in scope by type."""

    def __init__(self, seed, fam):
        self.r = random.Random(f"{fam}:{seed}")
        self.items, self.k, self.env, self.nt = [], 0, {}, 0

    def fresh(self, p="v"):
        self.k += 1
        return f"{p}{self.k}"

    def pick(self, *xs):
        return self.r.choice(xs)

    def p(self, x):
        return self.r.random() < x

    def n(self, a, b):
        return self.r.randint(a, b)

    # ---- integers
    def value(self, t):
        b, s = BITS[t], signed(t)
        lo, hi = (-(1 << (b - 1)), (1 << (b - 1)) - 1) if s else (0, (1 << b) - 1)
        c = self.r.random()
        if c < 0.35:
            v = self.pick(lo, hi, lo + 1, hi - 1, 0, 1, hi // 2 + 1, -1 if s else 2)
        elif c < 0.75:
            v = self.n(-9 if s else 0, 20)
        else:
            v = self.r.getrandbits(self.n(1, b)) + (lo if s and self.p(0.5) else 0)
        return max(lo, min(hi, v))

    def lit(self, t, v=None):
        v = self.value(t) if v is None else v
        b = BITS[t]
        if signed(t) and v == -(1 << (b - 1)):
            return f"{t}::MIN"
        s = str(abs(v)) if self.p(0.7) else self.pick(hex, oct, bin)(abs(v))
        return f"(-{s}{'_' if self.p(0.2) else ''}{t})" if v < 0 else f"{s}{t}"

    def var(self, t):
        vs = self.env.get(t)
        return self.r.choice(vs) if vs else None

    def ie(self, t, d):
        """An expression of integer type t, depth d; it may panic."""
        if d <= 0:
            v = self.var(t)
            if v and self.p(0.6):
                return v
            return f"bb({self.lit(t)})" if self.p(0.7) else self.lit(t)
        c = self.n(0, 21)
        e = lambda: self.ie(t, d - 1)
        if c <= 3:
            return f"({e()} {self.pick('+', '-', '*', '/', '%', '&', '|', '^', '+', '-')} {e()})"
        if c == 4:
            t2 = self.r.choice(INTS)
            sh = self.ie(t2, d - 1) if self.p(0.25) else f"bb({self.lit(t2, self.n(0, min(127, BITS[t] + 1)))})"
            return f"({e()} {self.pick('<<', '>>')} {sh})"
        if c == 5:
            return f"({'-' if signed(t) and self.p(0.5) else '!'}{e()})"
        if c == 6:
            return f"{e()}.wrapping_{self.pick('add', 'sub', 'mul', 'div', 'rem')}({e()})"
        if c == 7:
            return f"{e()}.checked_{self.pick('add', 'sub', 'mul', 'div', 'rem', 'div_euclid', 'rem_euclid')}({e()}).unwrap_or({e()})"
        if c == 8:
            return f"{e()}.saturating_{self.pick('add', 'sub', 'mul')}({e()})"
        if c == 9:
            o = self.fresh("o")
            return f"{{ let ({o}, f) = {e()}.overflowing_{self.pick('add', 'sub', 'mul')}({e()}); if f {{ {o} ^ {self.lit(t, 1)} }} else {{ {o} }} }}"
        if c in (10, 11):
            t2 = self.r.choice(INTS)
            return f"({self.ie(t2, d - 1)} as {t})"
        if c == 12:
            return f"({self.fe(self.r.choice(FLOATS), d - 1)} as {t})"
        if c == 13:
            m = self.pick("count_ones", "leading_zeros", "trailing_zeros", "count_zeros", "leading_ones", "trailing_ones")
            return f"({e()}.{m}() as {t})"
        if c == 14:
            return f"{e()}.{self.pick('swap_bytes()', 'reverse_bits()', f'rotate_left({self.n(0, 140)})', f'rotate_right({self.n(0, 140)})')}"
        if c == 15:
            return f"{e()}.{self.pick('pow', 'wrapping_pow', 'saturating_pow')}({self.n(0, 5)})"
        if c == 16:
            m = self.pick("div_euclid", "rem_euclid", "min", "max", "midpoint" if t not in ("i128",) else "min")
            return f"{e()}.{m}({e()})"
        if c == 17:
            u = "u" + t[1:]
            return f"({e()}.abs_diff({e()}) as {t})" if self.p(0.5) else (f"{e()}.{self.pick('signum()', 'wrapping_abs()', 'wrapping_neg()')}" if signed(t) else f"({e()}.is_power_of_two() as {t})")
        if c == 18:
            return f"(if {self.be(d - 1)} {{ {e()} }} else {{ {e()} }})"
        if c == 19:
            self.nt += 1
            return f"t({self.nt}, {e()})"
        if c == 20:
            sh = self.n(0, 140)
            return self.pick(f"{e()}.wrapping_{self.pick('shl', 'shr')}({sh})", f"{e()}.checked_{self.pick('shl', 'shr')}({sh}).unwrap_or({e()})")
        v = self.fresh()
        a = e()
        self.env.setdefault(t, []).append(v)
        b = e()
        self.env[t].remove(v)
        return f"{{ let {v} = {a}; {b} }}"

    def flit(self, t):
        c = self.r.random()
        if c < 0.3:
            return self.pick(f"{t}::MAX", f"{t}::MIN_POSITIVE", f"{t}::EPSILON", f"{t}::INFINITY", f"{t}::NEG_INFINITY", f"{t}::NAN", f"(-0.0{t})", f"0.0{t}")
        if c < 0.7:
            return f"{self.n(0, 40) / self.pick(1, 2, 4, 8, 10)}{t}"
        v = self.r.uniform(-1, 1) * 10.0 ** self.n(-12, 25)
        return f"({v!r}{t})" if self.p(0.5) else f"({float(int(v))!r}{t})"

    def fe(self, t, d):
        if d <= 0:
            v = self.var(t)
            return v if v and self.p(0.6) else f"bb({self.flit(t)})"
        e = lambda: self.fe(t, d - 1)
        c = self.n(0, 10)
        if c <= 3:
            return f"({e()} {self.pick('+', '-', '*', '/', '%')} {e()})"
        if c == 4:
            return f"(-{e()})"
        if c == 5:
            return f"{e()}.{self.pick('abs()', 'floor()', 'ceil()', 'trunc()', 'round()', 'round_ties_even()', 'sqrt()', 'fract()', 'signum()', 'recip()')}"
        if c == 6:
            o = "f32" if t == "f64" else "f64"
            return f"({self.fe(o, d - 1)} as {t})"
        if c in (7, 8):
            return f"({self.ie(self.r.choice(INTS), d - 1)} as {t})"
        if c == 9:
            return self.pick(f"{e()}.min({e()})", f"{e()}.max({e()})", f"{e()}.mul_add({e()}, {e()})", f"{e()}.copysign({e()})", f"{e()}.rem_euclid({e()})")
        return f"(if {self.be(d - 1)} {{ {e()} }} else {{ {e()} }})"

    def be(self, d):
        c = self.n(0, 7)
        if d <= 0 or c == 0:
            return f"bb({self.pick('true', 'false')})"
        if c <= 3:
            t = self.r.choice(INTS)
            return f"({self.ie(t, d - 1)} {self.pick('<', '<=', '>', '>=', '==', '!=')} {self.ie(t, d - 1)})"
        if c == 4:
            t = self.r.choice(FLOATS)
            return f"({self.fe(t, d - 1)} {self.pick('<', '<=', '>', '>=', '==', '!=')} {self.fe(t, d - 1)})"
        if c == 5:
            return f"({self.be(d - 1)} {self.pick('&&', '||', '&', '|', '^')} {self.be(d - 1)})"
        if c == 6:
            return f"(!{self.be(d - 1)})"
        self.nt += 1
        return f"t({self.nt}, {self.be(d - 1)})"

    def iv(self, lo=0, hi=9):
        return f"bb({self.n(lo, hi)})"


def f_int(g):
    out = []
    for _ in range(g.n(1, 3)):
        t = g.r.choice(INTS)
        v = g.fresh()
        out.append(f"let {v} = {g.ie(t, g.n(0, 2))};")
        g.env.setdefault(t, []).append(v)
    for _ in range(g.n(2, 4)):
        t = g.r.choice(INTS)
        e = g.ie(t, g.n(1, 4))
        out.append(f"q(|| {{ let x: {t} = {e}; println!(\"{{}} {{x:x}}\", x) }});" if g.p(0.6) else f"let x: {t} = {e}; println!(\"{{x}}\");")
    if g.p(0.4):
        t, t2 = g.r.choice(INTS), g.r.choice(INTS)
        o = g.pick("+=", "-=", "*=", "/=", "%=", "^=", "|=", "&=")
        out.append(f"let mut m = {g.ie(t, 1)}; for i in 0..{g.n(1, 4)} {{ m {o} {g.ie(t, 1)}; println!(\"{{i}} {{m}}\"); }}")
    return out


def f_float(g):
    out = []
    for _ in range(g.n(1, 2)):
        t = g.r.choice(FLOATS)
        v = g.fresh()
        out.append(f"let {v} = {g.fe(t, g.n(0, 2))};")
        g.env.setdefault(t, []).append(v)
    for _ in range(g.n(2, 4)):
        t = g.r.choice(FLOATS)
        f = g.pick("{x}", "{x:?}", "{x:e}", "{x:.3}", "{x:>+12.2}", "{x:08.1}", "{x:E}", "{x:.0}")
        out.append(f"q(|| {{ let x: {t} = {g.fe(t, g.n(1, 3))}; println!(\"{f} {{}} {{}} {{:?}}\", x.is_nan(), if x.is_nan() {{ 0 }} else {{ x.to_bits() }}, x.partial_cmp(&{g.fe(t, 0)})) }});")
    t = g.r.choice(FLOATS)
    if g.p(0.4):
        xs = ", ".join(g.flit(t) for _ in range(g.n(2, 5)))
        out.append(f"let mut a = [{xs}]; a.sort_by(|a, b| a.total_cmp(b)); println!(\"{{a:?}} {{:?}}\", a.iter().copied().fold({t}::NAN, {t}::min));")
    if g.p(0.4):
        out.append(f"println!(\"{{:?}} {{:?}}\", {g.fe(t, 1)}.classify(), {g.fe(t, 1)} as {g.r.choice(INTS)});")
    return out


# ---- patterns: a type is a tuple; a value of it, a pattern of it
def ptype(g, d, enums):
    if d <= 0:
        return g.pick(("i", "i32"), ("i", "u8"), ("i", "i64"), ("b",), ("c",), ("i", "i8"), ("s",))
    c = g.n(0, 9)
    if c <= 1:
        return ptype(g, 0, enums)
    if c <= 3:
        return ("t",) + tuple(ptype(g, d - 1, enums) for _ in range(g.n(2, 3)))
    if c == 4:
        return ("o", ptype(g, d - 1, enums))
    if c == 5:
        return ("a", ptype(g, d - 1, enums), g.n(1, 4))
    if c == 6:
        return ("r", ptype(g, d - 1, enums))
    if c == 7:
        return ("v", ptype(g, d - 1, enums))
    name = g.fresh("E")
    vs = []
    for i in range(g.n(1, 4)):
        k = g.pick("unit", "tuple", "struct")
        vs.append((f"V{i}", k, [ptype(g, d - 1, enums) for _ in range(0 if k == "unit" else g.n(1, 3))]))
    ty = ("e", name, tuple((a, b, tuple(c)) for a, b, c in vs))
    body = ", ".join(a + ("" if b == "unit" else "(" + ", ".join(tstr(x) for x in c) + ")" if b == "tuple" else " { " + ", ".join(f"f{i}: {tstr(x)}" for i, x in enumerate(c)) + " }") for a, b, c in vs)
    g.items.append(f"#[derive(Debug, Clone, PartialEq)] enum {name} {{ {body} }}")
    return ty


def tstr(t):
    k = t[0]
    if k == "i":
        return t[1]
    if k in "bcs":
        return {"b": "bool", "c": "char", "s": "&'static str"}[k]
    if k == "t":
        return "(" + ", ".join(map(tstr, t[1:])) + ")"
    if k == "o":
        return f"Option<{tstr(t[1])}>"
    if k == "a":
        return f"[{tstr(t[1])}; {t[2]}]"
    if k == "v":
        return f"Vec<{tstr(t[1])}>"
    if k == "r":
        return f"Box<{tstr(t[1])}>"
    return t[1]


CHARS = ["'a'", "'z'", "'m'", "'0'", "'\\n'", "'é'", "'\\u{10FFFF}'"]
STRS = ['""', '"a"', '"ab"', '"héé"', '"zz top"']


def small(g, t):
    return g.pick(0, 1, 2, 3, 5, 7, 100, (1 << (BITS[t] - 1)) - 1, *([-1, -2, -5, -(1 << (BITS[t] - 1))] if signed(t) else [(1 << BITS[t]) - 1]))


def pvalue(g, t):
    k = t[0]
    if k == "i":
        return f"bb({g.lit(t[1], small(g, t[1]))})"
    if k == "b":
        return f"bb({g.pick('true', 'false')})"
    if k == "c":
        return f"bb({g.r.choice(CHARS)})"
    if k == "s":
        return f"bb({g.r.choice(STRS)})"
    if k == "t":
        return "(" + ", ".join(pvalue(g, x) for x in t[1:]) + ")"
    if k == "o":
        return "None" if g.p(0.3) else f"Some({pvalue(g, t[1])})"
    if k == "a":
        return "[" + ", ".join(pvalue(g, t[1]) for _ in range(t[2])) + "]"
    if k == "v":
        return "vec![" + ", ".join(pvalue(g, t[1]) for _ in range(g.n(0, 4))) + "]"
    if k == "r":
        return f"Box::new({pvalue(g, t[1])})"
    a, b, c = g.r.choice(t[2])
    if b == "unit":
        return f"{t[1]}::{a}"
    if b == "tuple":
        return f"{t[1]}::{a}(" + ", ".join(pvalue(g, x) for x in c) + ")"
    return f"{t[1]}::{a} {{ " + ", ".join(f"f{i}: {pvalue(g, x)}" for i, x in enumerate(c)) + " }"


def ilit(t, v):
    return f"{t}::MIN" if signed(t) and v == -(1 << (BITS[t] - 1)) else str(v)


def pat(g, t, binds, d=3, alt=False):
    """A pattern of type t (matched on a reference: bindings are references); binds collects names, None: no binding allowed."""
    k = t[0]
    if binds is not None and g.p(0.18):
        v = g.fresh("b")
        binds.append(v)
        if g.p(0.5) and k in "ibc":
            return f"{v} @ {g.pick('(', '(')}{pat(g, t, None, 0)})"
        return v
    if g.p(0.15) or d < 0:
        return "_"
    if g.p(0.15):
        return " | ".join(pat(g, t, None, d - 1, True) for _ in range(g.n(2, 3))) if alt is None else "(" + " | ".join(pat(g, t, None, d - 1) for _ in range(g.n(2, 3))) + ")"
    if k == "i":
        a, b = sorted((small(g, t[1]), small(g, t[1])))
        c = g.n(0, 4)
        if c == 0 or a == b:
            return ilit(t[1], a)
        return [None, f"{ilit(t[1], a)}..={ilit(t[1], b)}", f"{ilit(t[1], a)}..{ilit(t[1], b)}", f"({ilit(t[1], a)}..)", f"..={ilit(t[1], b)}"][c]
    if k == "b":
        return g.pick("true", "false")
    if k == "c":
        a, b = sorted(g.r.sample(["0", "a", "m", "z", "é"], 2))
        return g.pick(f"'{a}'", f"'{a}'..='{b}'", f"('{a}'..)")
    if k == "s":
        return g.r.choice(STRS)
    if k == "t":
        ps = [pat(g, x, binds, d - 1) for x in t[1:]]
        if g.p(0.2):
            i = g.n(0, len(ps) - 1)
            return "(" + ", ".join(["_"] * 0 + ps[:0] + ([".."] + ps[-1:] if i else ps[:1] + [".."])) + ")" if binds is None else "(" + ", ".join(ps) + ")"
        return "(" + ", ".join(ps) + ")"
    if k == "o":
        return "None" if g.p(0.3) else f"Some({pat(g, t[1], binds, d - 1)})"
    if k in "av":
        if k == "v":
            return "_"
        n = g.n(0, t[2])
        rest = n < t[2]
        ps = [pat(g, t[1], binds, d - 1) for _ in range(n)]
        if rest:
            r = ".."
            if binds is not None and g.p(0.6):
                v = g.fresh("b")
                binds.append(v)
                r = f"{v} @ .."
            ps.insert(g.n(0, n), r)
        return "[" + ", ".join(ps) + "]"
    if k == "r":
        return "_"
    a, b, c = g.r.choice(t[2])
    if b == "unit":
        return f"{t[1]}::{a}"
    if b == "tuple":
        return f"{t[1]}::{a}(" + ", ".join(pat(g, x, binds, d - 1) for x in c) + ")"
    fs = [f"f{i}: {pat(g, x, binds, d - 1)}" for i, x in enumerate(c) if g.p(0.7)]
    g.r.shuffle(fs)
    return f"{t[1]}::{a} {{ " + ", ".join(fs + [".."]) + " }"


def slicepat(g, el, binds):
    n = g.n(0, 3)
    ps = [pat(g, el, binds, 1) for _ in range(n)]
    if g.p(0.6):
        v = g.fresh("b")
        if g.p(0.6):
            binds.append(v)
            ps.insert(g.n(0, n), f"{v} @ ..")
        else:
            ps.insert(g.n(0, n), "..")
    return "[" + ", ".join(ps) + "]"


def f_pattern(g):
    t = ptype(g, g.n(1, 3), None)
    f = g.fresh("f")
    arms = []
    sl = t[0] == "v"
    for i in range(g.n(2, 7)):
        b = []
        p = slicepat(g, t[1], b) if sl else pat(g, t, b, 3)
        gd = f" if {g.be(1)}" if g.p(0.2) else (f" if format!(\"{{:?}}\", {b[0]}).len() % 2 == {g.n(0, 1)}" if b and g.p(0.3) else "")
        show = ", ".join(b)
        arms.append(f"        {p}{gd} => format!(\"a{i}{' {:?}' * len(b)}\"{', ' + show if b else ''}),")
    arms.append('        _ => format!("none"),')
    arg = f"&[{tstr(t[1])}]" if sl else f"&{tstr(t)}"
    g.items.append(f"fn {f}(x: {arg}) -> String {{\n    match x {{\n" + "\n".join(arms) + "\n    }\n}")
    out = []
    for _ in range(g.n(3, 7)):
        out.append(f"{{ let x: {tstr(t)} = {pvalue(g, t)}; println!(\"{{}} {{:?}}\", {f}(&x), x); }}")
    # by value: bindings move out of it
    if t[0] in "teao":
        b = []
        p = pat(g, t, b, 3)
        out.append(f"let x: {tstr(t)} = {pvalue(g, t)}; if let {p} = x {{ println!(\"in{' {:?}' * len(b)}\"{''.join(', ' + v for v in b)}); }} else {{ println!(\"out\"); }}")
    return out


def f_closure(g):
    out = [f"let mut n: i64 = {g.iv()}; let s = String::from({g.r.choice(STRS)}); let mut v: Vec<i64> = vec![{', '.join(str(g.n(0, 9)) for _ in range(g.n(0, 3)))}];"]
    hs = []
    if g.p(0.7):
        g.items.append("fn twice(mut f: impl FnMut(i64) -> i64) -> i64 { let a = f(1); f(a) }\nfn once<F: FnOnce() -> String>(f: F) -> String { f() }\nfn dynf(f: &dyn Fn(i64) -> i64, x: i64) -> i64 { f(f(x)) }")
        hs = ["twice", "once", "dynf"]
    g.items.append("fn adder(k: i64) -> impl Fn(i64) -> i64 { move |x| x * 2 + k }\nfn boxed(k: i64) -> Box<dyn FnMut(i64) -> i64> { let mut a = k; Box::new(move |x| { a += x; a }) }\nstruct P { a: String, b: i64, c: (i64, String) }")
    for _ in range(g.n(3, 6)):
        c = g.n(0, 13)
        k = g.n(1, 9)
        if c == 0:
            out.append(f"{{ let mut inc = |x: i64| {{ n += x * {k}; n }}; let a = inc(1) {g.pick('+', '-')} inc(2); println!(\"{{a}}\"); }} println!(\"{{n}}\");")
        elif c == 1:
            out.append(f"{{ let m = n; let f = move |x: i64| x {g.pick('+', '-', '*')} m; n += 1; println!(\"{{}} {{}}\", f({k}), n); }}")
        elif c == 2:
            out.append(f"{{ let mut c = n; let mut f = move || {{ c += {k}; c }}; f(); println!(\"{{}} {{c}}\", f()); }}")
        elif c == 3 and hs:
            out.append(f"println!(\"{{}}\", twice(|x| {{ v.push(x); x + v.len() as i64 * {k} }})); println!(\"{{v:?}}\");")
        elif c == 4 and hs:
            out.append(f"{{ let s2 = s.clone(); println!(\"{{}}\", once(move || s2 + {g.r.choice(STRS)})); }}")
        elif c == 5 and hs:
            out.append(f"println!(\"{{}} {{}}\", dynf(&|x| x * {k} + n, 3), dynf(&adder(n), {k}));")
        elif c == 6:
            out.append(f"{{ let mut b = boxed({k}); b(1); let x = b(n); println!(\"{{x}} {{}}\", b(-1)); }}")
        elif c == 7:
            out.append(f"{{ let mut p = P {{ a: s.clone(), b: {k}, c: (n, s.clone()) }}; let r = &p.a; let mut f = || {{ p.b += 1; p.c.0 += p.b; p.c.0 }}; f(); f(); println!(\"{{r}} {{}} {{}}\", p.b, p.c.0); let g = move || p.c.1.len() + p.a.len(); println!(\"{{}} {{}}\", g(), p.b); }}")
        elif c == 8:
            out.append(f"{{ let fs: Vec<Box<dyn Fn(i64) -> i64>> = vec![Box::new(|x| x + 1), Box::new(move |x| x * n), Box::new(adder({k}))]; println!(\"{{}}\", fs.iter().{g.pick('', 'rev().')}fold({k}, |a, f| f(a))); }}")
        elif c == 9:
            out.append(f"{{ let t: [fn(i64) -> i64; 3] = [|x| x - 1, |x| x * x, i64::abs]; let mut a = -{k}i64; for f in t {{ a = f(a); }} println!(\"{{a}}\"); }}")
        elif c == 10:
            out.append(f"{{ let mk = |a: i64| move |b: i64| move |c: i64| a * 100 + b * 10 + c; println!(\"{{}}\", mk({k})(2)(n)); }}")
        elif c == 11:
            out.append(f"{{ let d = D({k}); let f = move || {{ let _x = &d; {g.n(1, 5)} }}; println!(\"{{}}\", f()); {g.pick('drop(f); ', '', 'let _g = f; ')}println!(\"end\"); }}")
        elif c == 12:
            out.append(f"{{ let d = (D({k}), D({k + 1})); let f = move || {{ let _x = d.{g.n(0, 1)}; println!(\"in\"); }}; println!(\"made\"); {g.pick('f(); ', '')}println!(\"end\"); }}")
        else:
            out.append(f"{{ let mut o = Some({k}); let mut f = || o.take().map(|x| x + n); println!(\"{{:?}} {{:?}}\", f(), f()); }}")
    return out


class Drops:
    def __init__(self, g):
        self.g, self.n = g, 0

    def d(self):
        self.n += 1
        return f"D({self.n})"

    def expr(self, k=2):
        """An expression of type D."""
        g = self.g
        c = g.n(0, 9) if k > 0 else 0
        if c <= 1:
            return self.d()
        if c == 2:
            return f"{{ let _t = {self.expr(k - 1)}; {self.expr(k - 1)} }}"
        if c == 3:
            return f"id({self.expr(k - 1)})"
        if c == 4:
            return f"pair({self.expr(k - 1)}, {self.expr(k - 1)}).{g.n(0, 1)}"
        if c == 5:
            return f"(if {self.expr(k - 1)}.0 % 2 == {g.n(0, 1)} {{ {self.expr(k - 1)} }} else {{ {self.expr(k - 1)} }})"
        if c == 6:
            return f"(match {self.expr(k - 1)}.0 {{ {g.n(1, 6)}..={g.n(7, 20)} => {self.expr(k - 1)}, _ => {self.expr(k - 1)} }})"
        if c == 7:
            return f"[{self.expr(k - 1)}, {self.expr(k - 1)}].into_iter().{g.pick('next()', 'last()', 'nth(1)')}.unwrap()"
        if c == 8:
            return f"(*Box::new({self.expr(k - 1)}))"
        return f"(S {{ y: {self.expr(k - 1)}, x: {self.expr(k - 1)} }}).{g.pick('x', 'y')}"

    def num(self, k=1):
        g = self.g
        return g.pick(f"{self.expr(k)}.0", f"{self.expr(k)}.get()", f"look(&{self.expr(k)})", f"({self.expr(k)}, {self.d()}).{g.n(0, 1)}.0")

    def stmt(self, k):
        g = self.g
        c = g.n(0, 19)
        v = g.fresh("d")
        if c == 0:
            return f"let {v} = {self.expr()};"
        if c == 1:
            return f"let _ = {self.expr()};"
        if c == 2:
            return f"println!(\"n {{}}\", {self.num()});"
        if c == 3:
            return f"let mut {v} = {self.expr(1)}; println!(\"re\"); {v} = {self.expr(1)};"
        if c == 4:
            return f"let mut {v} = {self.expr(1)}; let _o = std::mem::{g.pick(f'replace(&mut {v}, {self.d()})', f'replace(&mut {v}, {self.expr(1)})')}; println!(\"{{}}\", {v}.0);"
        if c == 5:
            return f"let {v} = S {{ x: {self.expr(1)}, y: {self.expr(1)} }}; {g.pick(f'drop({v}.x);', f'let _m = {v}.y;', f'let S {{ x, .. }} = {v}; println!(\"{{}}\", x.0);', f'let S {{ y: ref z, .. }} = {v}; println!(\"{{}}\", z.0);')} println!(\"part\");"
        if c == 6:
            return f"let mut {v} = vec![{', '.join(self.expr(1) for _ in range(g.n(1, 3)))}]; {g.pick(f'{v}.pop();', f'{v}.truncate(1);', f'{v}.remove(0);', f'{v}.insert(0, {self.d()});', f'{v}.clear();', f'{v}[0] = {self.d()};', f'drop({v}.drain(..1));', f'{v}.retain(|d| d.0 % 2 == 0);')} println!(\"{{}}\", {v}.len());"
        if c == 7:
            return f"match {self.expr(1)} {{ D(n) if n > {g.n(1, 30)} => println!(\"big {{n}}\"), D(n) => println!(\"small {{n}}\") }}"
        if c == 8:
            return f"match {self.num()} {{ 0..=5 => println!(\"m1\"), _ => {{ {self.stmt(k - 1) if k > 0 else ''} println!(\"m2\") }} }}"
        if c == 9:
            return f"if let D(n) = {self.expr(1)} {{ println!(\"let {{n}}\"); }} else {{ println!(\"no\"); }}"
        if c == 10:
            return f"if let Some(n) = opt({self.expr(1)}, {g.n(0, 1)}).as_ref().map(|d| d.0) {{ println!(\"some {{n}}\"); }} else {{ println!(\"else\"); }}"
        if c == 11:
            return f"let {v} = {self.expr(1)}; if bb({g.pick('true', 'false')}) {{ drop({v}); println!(\"moved\"); }} else {{ println!(\"kept\"); }}"
        if c == 12:
            b = g.pick("break", "continue")
            return f"for i in 0..3 {{ let _a = {self.d()}; if i == {g.n(0, 2)} {{ {b}; }} let _b = {self.expr(1)}; println!(\"i{{i}}\"); }}"
        if c == 13:
            return f"let {v} = {self.expr(1)}; let {v} = D({v}.0 + 100); println!(\"shadow {{}}\", {v}.0);"
        if c == 14:
            return f"let {v}; let _w = {self.expr(1)}; {v} = {self.expr(1)}; println!(\"late {{}}\", {v}.0);"
        if c == 15:
            return f"q(|| {{ let _p = {self.expr(1)}; let _q = pair({self.d()}, boom({self.expr(1)}, {g.pick('true', 'true', 'false')})); println!(\"not\"); }});"
        if c == 16:
            return f"let {v} = &{self.expr(1)}; println!(\"ext {{}}\", {v}.0);"
        if c == 17:
            return f"let ({v}, _) = pair({self.expr(1)}, {self.expr(1)}); println!(\"tup {{}}\", {v}.0);"
        if c == 18:
            return f"let mut {v} = Some({self.expr(1)}); while let Some(d) = {v}.take() {{ println!(\"w {{}}\", d.0); if d.0 < 200 {{ {v} = Some(D(d.0 + 100)); }} }}"
        return f"{{ {self.stmt(k - 1) if k > 0 else 'let _z = ' + self.d() + ';'} println!(\"blk\"); }}"


def f_drop(g):
    g.items.append("struct S { x: D, y: D }\nfn id(d: D) -> D { println!(\"id {}\", d.0); d }\nfn pair(a: D, b: D) -> (D, D) { (a, b) }\nfn look(d: &D) -> u32 { d.0 }\nfn opt(d: D, k: u32) -> Option<D> { if d.0 % 2 == k { Some(d) } else { None } }\nfn boom(d: D, b: bool) -> D { if bb(b) { panic!(\"boom {}\", d.0) } d }")
    dr = Drops(g)
    f = g.fresh("f")
    g.items.append(f"fn {f}() -> u32 {{ let _l = {dr.expr(1)}; {dr.stmt(1)} {dr.num()} }}")
    return [f"println!(\"tail {{}}\", {f}());"] + [dr.stmt(2) for _ in range(g.n(2, 5))] + ['println!("end");']


def f_generic(g):
    """Traits, one method a name; associated types and constants, defaults, bounds, blanket implementations."""
    n = g.fresh("Shape")
    k = [g.n(1, 90) for _ in range(6)]
    tys = g.r.sample(["i32", "u8", "bool", "String", "(i32, u8)", "[u8; 3]", "char"], 3)
    val = {"i32": lambda: g.iv(), "u8": lambda: g.iv(), "bool": lambda: "bb(true)", "String": lambda: f"String::from({g.r.choice(STRS)})", "(i32, u8)": lambda: f"({g.iv()}, {g.iv()})", "[u8; 3]": lambda: f"[{g.iv()}; 3]", "char": lambda: g.r.choice(CHARS)}
    g.items.append(f"trait {n} {{ const K: i64{g.pick('', f' = {k[0]}')}; type Out: Debug + Clone; fn out{n}(&self) -> Self::Out; fn deg{n}(&self) -> i64 {{ Self::K * {k[1]} + 1 }} fn mk{n}() -> i64 where Self: Sized {{ {k[2]} + Self::K }} }}")
    ims = []
    for t in tys:
        o = g.pick(t, "i64", "Vec<i64>")
        e = {"i64": f"Self::K + {k[3]}", "Vec<i64>": f"vec![Self::K; {g.n(0, 3)}]"}.get(o, "self.clone()")
        ov = f" fn deg{n}(&self) -> i64 {{ {g.n(1, 99)} - Self::K }}" if g.p(0.4) else ""
        ims.append(f"impl {n} for {t} {{ const K: i64 = {g.n(-9, 99)}; type Out = {o}; fn out{n}(&self) -> {o} {{ {e} }}{ov} }}")
    g.items += ims
    g.items.append(f"impl<T: {n}> {n} for Option<T> {{ const K: i64 = T::K * 2 + 1; type Out = Option<T::Out>; fn out{n}(&self) -> Self::Out {{ self.as_ref().map(|x| x.out{n}()) }} }}\nimpl<A: {n}, B: {n}> {n} for (A, B, u8) {{ const K: i64 = A::K - B::K; type Out = (A::Out, B::Out); fn out{n}(&self) -> Self::Out {{ (self.0.out{n}(), self.1.out{n}()) }} fn deg{n}(&self) -> i64 {{ self.0.deg{n}() * 3 + self.1.deg{n}() }} }}")
    g.items.append(f"fn show<T: {n}>(x: &T) -> String {{ format!(\"{{:?}} {{}} {{}} {{}}\", x.out{n}(), x.deg{n}(), T::mk{n}(), T::K) }}\nfn all<T>(xs: &[T]) -> i64 where T: {n} {{ xs.iter().map(|x| x.deg{n}()).sum::<i64>() + T::K }}")
    g.items.append(f"struct W<T, const N: usize> {{ a: [T; N] }}\nimpl<T: Copy + PartialOrd, const N: usize> W<T, N> {{ const M: usize = N * {g.n(1, 5)} + 1; fn best(&self) -> Option<T> {{ let mut it = self.a.iter(); let mut b = *it.next()?; for x in it {{ if *x {g.pick('>', '<', '>=')} b {{ b = *x; }} }} Some(b) }} fn size() -> usize {{ Self::M + size_of::<T>() }} }}")

    def v(d):
        if d <= 0 or g.p(0.3):
            t = g.r.choice(tys)
            return t, val[t]()
        if g.p(0.5):
            t, e = v(d - 1)
            return f"Option<{t}>", f"Some({e})" if g.p(0.8) else "None"
        (a, x), (b, y) = v(d - 1), v(d - 1)
        return f"({a}, {b}, u8)", f"({x}, {y}, 0u8)"
    out = []
    for _ in range(g.n(2, 4)):
        t, e = v(g.n(0, 3))
        out.append(f"{{ let x: {t} = {e}; println!(\"{{}}\", show(&x)); }}")
    t = g.r.choice(tys)
    out.append(f"println!(\"{{}} {{}}\", all::<{t}>(&[{', '.join(val[t]() for _ in range(g.n(0, 3)))}]), <Option<{t}> as {n}>::K);")
    et, m = g.pick("i32", "u8", "f64", "char"), g.n(0, 4)
    ev = lambda: {"f64": f"{g.n(0, 9)}.5", "char": g.r.choice(CHARS)}.get(et, str(g.n(0, 100)))
    out.append(f"{{ let w = W::<{et}, {m}> {{ a: [{', '.join(ev() for _ in range(m))}] }}; println!(\"{{:?}} {{}}\", w.best(), W::<{et}, {m}>::size()); }}")
    return out


def f_iter(g):
    def chain(d):
        src = g.pick(f"({g.n(-3, 3)}i64..{g.n(0, 12)})", f"({g.n(0, 3)}i64..={g.n(0, 9)})", f"vec![{', '.join(str(g.n(-9, 9)) + 'i64' for _ in range(g.n(1, 6)))}].into_iter()", f"[{', '.join(str(g.n(-9, 9)) + 'i64' for _ in range(g.n(1, 5)))}].iter().copied()", f"std::iter::successors(Some({g.n(1, 9)}i64), |x| if *x < 200 {{ Some(x * {g.n(2, 4)}) }} else {{ None }})", f"std::iter::repeat({g.n(0, 9)}i64).take({g.n(0, 4)})", f"std::iter::once({g.n(0, 9)}i64)")
        de = not src.startswith("std::iter::succ") and "repeat" not in src
        s = src
        for _ in range(g.n(0, 4)):
            a, b = g.n(1, 4), g.n(-3, 5)
            o = g.n(0, 14)
            if o == 0:
                s += f".map(|x| x * {a} + {b})"
            elif o == 1:
                s += f".filter(|x| x % {a + 1} != {g.n(0, 1)})"
            elif o == 2:
                s += f".skip({a - 1})"; de = False
            elif o == 3:
                s += f".take({a + 1})"; de = False
            elif o == 4:
                s += f".step_by({a})"; de = False
            elif o == 5 and d > 0:
                s += f".chain({chain(d - 1)[0]})"; de = False
            elif o == 6 and d > 0:
                s += f".zip({chain(d - 1)[0]}).map(|(a, b)| a - b * {a})"; de = False
            elif o == 7:
                s += ".enumerate().map(|(i, x)| i as i64 * 10 + x)"; de = False
            elif o == 8:
                s += f".flat_map(|x| (0..x.rem_euclid({a + 1})).map(move |y| x + y))"
            elif o == 9:
                s += f".take_while(|x| *x < {g.n(0, 20)})"; de = False
            elif o == 10:
                s += f".skip_while(|x| *x < {g.n(-3, 5)})"; de = False
            elif o == 11:
                s += f".scan({b}i64, |a, x| {{ *a += x; if *a > {g.n(20, 99)} {{ None }} else {{ Some(*a) }} }})"; de = False
            elif o == 12:
                s += f".inspect(|x| if x % 5 == {g.n(0, 4)} {{ println!(\"see {{x}}\") }})"
            elif o == 13:
                s += f".filter_map(|x| x.checked_rem({b}).map(|r| r + x))"
            elif o == 14 and de:
                s += ".rev()"
        return s, de
    out = []
    for _ in range(g.n(2, 4)):
        s, de = chain(2)
        a = g.n(1, 5)
        t = g.pick(".collect::<Vec<i64>>()", ".sum::<i64>()", ".product::<i64>()", ".max()", ".min_by_key(|x| (x % 3, *x))", f".position(|x| x == {a})", f".partition::<Vec<i64>, _>(|x| x % 2 == 0)", ".count()", ".last()", f".nth({a})", ".fold(String::new(), |s, x| format!(\"{s}{x},\"))", f".any(|x| x > {a})", f".all(|x| x < {a + 5})", ".reduce(|a, b| a * 2 - b)", f".try_fold(0i8, |a, x| a.checked_add(x as i8))", ".map(|x| x.to_string()).collect::<Vec<_>>().join(\"-\")", ".map(|x| if x < 0 { Err(x) } else { Ok(x) }).collect::<Result<Vec<_>, _>>()", ".size_hint()", ".max_by(|a, b| (a % 4).cmp(&(b % 4)))", ".unzip_pairs()")
        if t == ".unzip_pairs()":
            t = ".map(|x| (x, x * x)).unzip::<i64, i64, Vec<_>, Vec<_>>()"
        out.append(f"q(|| println!(\"{{:?}}\", {s}{t}));")
    if g.p(0.4):
        out.append(f"{{ let mut v: Vec<i64> = {chain(1)[0]}.take(20).collect(); {g.pick('v.sort();', 'v.sort_by(|a, b| b.cmp(a));', 'v.sort_by_key(|x| x % 3);', 'v.dedup();', 'v.reverse();')} for w in v.{g.pick('windows', 'chunks', 'rchunks')}({g.n(1, 3)}) {{ print!(\"{{w:?}} \"); }} println!(); }}")
    if g.p(0.3):
        out.append(f"{{ let mut p = {chain(1)[0]}.take(9).peekable(); while let Some(x) = p.next() {{ if let Some(y) = p.next_if(|y| *y > x) {{ print!(\"({{x}} {{y}})\"); }} else {{ print!(\"{{x}}{{}} \", p.peek().is_some()); }} }} println!(); }}")
    return out


def f_slice(g):
    out = [f"let s = String::from({g.pick(*STRS, chr(34) + 'a,b,,c d' + chr(34), chr(34) + 'Straße ok' + chr(34))}); let mut a = [{', '.join(str(g.n(0, 99)) + 'i32' for _ in range(g.n(2, 6)))}]; let v = a.to_vec();"]
    i = lambda hi=7: g.iv(0, hi)
    for _ in range(g.n(3, 6)):
        e = g.pick(
            f"&a[{i()}..{i()}]", f"&v[{i(3)}..]", f"&v[..={i()}]", f"a[{i()}]", f"v.get({i()})", f"v.get({i()}..{i()})", f"v.split_at({i()})",
            f"&s[{i(4)}..]", f"&s[..{i(4)}]", f"s.get({i(3)}..{i()})", f"s.find('{g.pick('a', 'c', 'z', 'é')}')", f"s.split({g.pick(chr(39) + ',' + chr(39), chr(34) + 'a' + chr(34), 'char::is_whitespace')}).collect::<Vec<_>>()",
            "s.chars().rev().collect::<String>()", "s.char_indices().last()", f"s.bytes().nth({i()})", "s.to_uppercase()", f"s.repeat({i(3)})", f"s.replace(\"a\", \"{g.pick('xy', '', 'é')}\")", "s.trim_start_matches('a')", "s.as_bytes()",
            f"s.strip_prefix(\"{g.pick('a', 'h', 'z')}\")", "s.split_once(',')", f"s < String::from({g.r.choice(STRS)})", f"s.cmp(&String::from({g.r.choice(STRS)}))", f"v.binary_search(&{i(99)})", f"v.iter().rposition(|x| *x > {i(99)})", f"v.contains(&{i(99)})", f"v.concat_pairs()",
            f"v.first().zip(v.last())", f"[&a[..1], &v[..]].concat()", f"v.starts_with(&a[..{i(3)}])", f"&v[{g.n(0, 5)}..][..{i(3)}]", f"s.parse::<{g.pick('i32', 'f64', 'bool', 'char')}>()", f"v.partition_point(|x| *x < {i(99)})", f"a == v[..]", f"v.iter().max().map(|x| x / {i(3)})", f"std::str::from_utf8(&s.as_bytes()[..{i(4)}]).is_ok()")
        if "concat_pairs" in e:
            e = "v.chunks_exact(2).map(|c| c[0] * c[1]).collect::<Vec<_>>()"
        out.append(f"q(|| println!(\"{{:?}}\", {e}));")
        if g.p(0.3):
            out.append(g.pick(f"a.swap({g.n(0, 1)}, {g.n(0, 1)});", "a.reverse();", f"a.rotate_left({g.n(0, 2)});", f"a[{g.n(0, 1)}..].fill({g.n(0, 9)});", "a.sort_unstable();", f"a.copy_within(..1, 1);", f"for x in a.iter_mut().skip({g.n(0, 2)}) {{ *x += {g.n(1, 9)}; }}", f"if let [x, .., y] = &mut a {{ std::mem::swap(x, y); }}", f"let (l, r) = a.split_at_mut(1); l[0] += r[0];") + " println!(\"{a:?}\");")
    if g.p(0.4):
        out.append(f"{{ let mut s = s.clone(); q(AssertUnwindSafe(|| {{ {g.pick(f's.insert({i(4)}, {g.r.choice(CHARS)});', f's.truncate({i(4)});', f's.remove({i(4)});', 's.pop();', f's.insert_str({i(2)}, {g.r.choice(STRS)});', f's.drain(..{i(3)});', f's.replace_range({i(2)}..{i(4)}, {g.r.choice(STRS)});')} }})); println!(\"{{s:?}} {{}}\", s.len()); }}")
    return out


def f_const(g):
    """A constant's evaluation against the run's: the same expression in both."""
    out = []
    g2t = g.r.choice(["i8", "i16", "i32", "i64", "u8", "u32", "u64", "i128", "u128"])
    f = g.fresh("f")
    a, b = g.lit(g2t), g.lit(g2t)
    n = g.n(1, 12)
    st = [f"r = r.wrapping_{g.pick('add', 'mul', 'sub')}(a);", f"if r {g.pick('<', '>')} b {{ r ^= {g.lit(g2t)}; }}", f"r = r.rotate_left({g.n(1, 40)});", f"r = match r {{ 0..=9 => r.wrapping_mul({g.lit(g2t)}), _ => r >> {g.n(0, 7)} }};", f"if i == {n - 1} {{ return r; }}", f"r = !r;", f"r = r.wrapping_add(r.count_ones() as {g2t});", f"if i % 3 == 1 {{ i += 1; continue; }}", f"t[i % 4] = r; r = r.wrapping_add(t[(i + {g.n(0, 3)}) % 4]);"]
    body = " ".join(s for s in g.r.sample(st, g.n(2, 5)))
    g.items.append(f"const fn {f}(a: {g2t}, b: {g2t}) -> {g2t} {{ let mut r = a; let mut t = [b; 4]; let mut i = 0; while i < {n} {{ {body} i += 1; }} t[0] = r; t[0] }}")
    g.items.append(f"const C0: {g2t} = {f}({a}, {b}); static S0: [{g2t}; 3] = [C0, {f}({b}, {a}), {a}]; const T0: (&str, Option<{g2t}>, [u8; {n % 4 + 1}]) = ({g.r.choice(STRS)}, {a}.checked_{g.pick('add', 'mul', 'sub')}({b}), [{g.n(0, 255)}; {n % 4 + 1}]);")
    out.append(f"println!(\"{{}} {{}} {{:?}} {{:?}}\", C0, C0 == {f}(bb({a}), bb({b})), S0, T0);")
    out.append(f"println!(\"{{}}\", S0[bb(1)] == {f}(bb({b}), bb({a})));")
    if g.p(0.6):
        ft = g.r.choice(FLOATS)
        x, y = g.flit(ft), g.flit(ft)
        o = g.pick("+", "-", "*", "/", "%")
        g.items.append(f"const F0: {ft} = {x} {o} {y}; const F1: {g2t} = ({x} {o} {y}) as {g2t};")
        out.append(f"println!(\"{{:?}} {{:?}} {{}} {{}}\", F0, bb({x}) {o} bb({y}), F1, (bb({x}) {o} bb({y})) as {g2t});")
    if g.p(0.5):
        k = g.n(1, 6)
        g.items.append(f"const N0: usize = {{ let mut n = 0; let mut i = 0; while i < {k} {{ n += i * {g.n(1, 4)}; i += 1; }} n % 7 + 1 }}; struct Z([u16; N0]); impl Z {{ const L: usize = size_of::<Self>() + N0; const NAME: &'static [&'static str] = &[\"p\", \"q{g.n(0, 9)}\"]; }}")
        out.append(f"println!(\"{{}} {{}} {{:?}} {{:?}}\", N0, Z::L, Z::NAME, Z([{g.n(0, 9)}; N0]).0);")
    out.append(f"println!(\"{{}}\", const {{ {f}({b}, {b}) }});")
    return out


def f_flow(g):
    c = [g.n(1, 9) for _ in range(12)]
    out = []
    for _ in range(g.n(2, 4)):
        k = g.n(0, 8)
        if k == 0:
            out.append(f"let x = 'a: {{ if bb({c[0]}) > {c[1]} {{ break 'a {c[2]}; }} let y = 'b: {{ if bb({c[3]}) % 2 == 0 {{ break 'a {c[4]} * 2; }} if bb({c[5]}) > 4 {{ break 'b 7; }} 9 }}; y * {c[6]} }}; println!(\"{{x}}\");")
        elif k == 1:
            out.append(f"let mut n = 0; let x = 'o: loop {{ n += 1; if n > 6 {{ break n; }} for j in 0.. {{ let _d = D(n * 10 + j); if j == {c[0] % 3} {{ continue 'o; }} if n * j > {c[1]} {{ break 'o n * 100 + j; }} if n > {c[2]} {{ break; }} }} if n > {c[2] + 1} {{ break -1i32 as u32; }} }}; println!(\"{{x}} {{n}}\");")
        elif k == 2:
            f = g.fresh("le")
            g.items.append(f"fn {f}(o: Option<(i32, &str)>) -> String {{ let Some((n @ {g.n(-3, 2)}..={g.n(3, 9)}, s)) = o else {{ return format!(\"else {{o:?}}\"); }}; let [a, .., b] = s.as_bytes() else {{ panic!(\"short {{s:?}} {{n}}\") }}; format!(\"{{n}} {{a}} {{b}}\") }}")
            out += [f"q(|| println!(\"{{}}\", {f}({v})));" for v in (f"Some((bb({c[0]}), {g.r.choice(STRS)}))", f"Some((bb({c[1]}), {g.r.choice(STRS)}))", "None")]
        elif k == 3:
            out.append(f"for i in 0..{c[0]} {{ let o = if i % 2 == 0 {{ Some(i * {c[1]}) }} else {{ None }}; if let Some(x) = o && x > {c[2]} && let y = x - {c[2]} && y % 3 != {c[3] % 3} {{ println!(\"{{x}} {{y}}\"); }} else if i > {c[4]} {{ println!(\"e{{i}}\"); }} }}")
        elif k == 4:
            f = g.fresh("q")
            g.items.append(f"#[derive(Debug)] enum X{f} {{ P(std::num::ParseIntError), N(i32) }} impl From<std::num::ParseIntError> for X{f} {{ fn from(e: std::num::ParseIntError) -> Self {{ X{f}::P(e) }} }}\nfn {f}(s: &str) -> Result<i32, X{f}> {{ let _d = D({c[0]}); let mut a = 0; for p in s.split(',') {{ let n: i32 = p.trim().parse()?; if n < 0 {{ return Err(X{f}::N(n)); }} a = a * {c[1]} + n; }} Ok(a) }}")
            out += [f"println!(\"{{:?}}\", {f}({v}));" for v in ('"1, 2,3"', f'"{c[2]},-{c[3]}"', '"4,x"', '""')]
        elif k == 5:
            out.append(f"let mut st = vec![{c[0]}u32, {c[1]}]; let mut n = 0; while let Some(x) = st.pop() {{ n += x; if x > 2 && n < {c[2] * 9} {{ st.push(x / 2); st.push(x - 2); }} }} println!(\"{{n}}\");")
        elif k == 6:
            out.append(f"let v: Vec<u64> = (0..{c[0] + 3}).map(|i| match i {{ 0 => {c[1]}, x if x % 3 == 0 => x * 2, 4 | 7 => 0, 5..=6 => return i + 50, _ => i }}).collect(); println!(\"{{v:?}}\");")
        elif k == 7:
            out.append(f"let mut i = bb({c[0]}u8); let r = loop {{ i = match i.checked_mul({c[1] % 3 + 2}) {{ Some(x) if x % 7 == {c[2] % 7} => break Ok(x), Some(x) => x + 1, None => break Err(i) }} }}; println!(\"{{r:?}}\");")
        else:
            out.append(f"let s: u32 = {{ let mut t = 0; for (i, c) in {g.r.choice(STRS)}.chars().enumerate() {{ if c == 'z' {{ continue }} t += (c as u32) * (i as u32 + 1); }} t }}; println!(\"{{s}}\");")
    return [f"{{ {o} }}" for o in out]


def f_fmt(g):
    out = ["let w = bb(12usize); let p = bb(3usize);"]
    for _ in range(g.n(3, 6)):
        c = g.n(0, 9)
        fl = g.pick("", "<", ">", "^", "*^", "0>", "é<") + g.pick("", "+") + g.pick("", "#") + g.pick("", "0") + g.pick("", "5", "12", "w$", "1")
        if c <= 2:
            t = g.r.choice(INTS)
            out.append(f"println!(\"[{{:{fl}{g.pick('', 'x', 'X', 'o', 'b', '?', 'x?', 'e')}}}]\", {g.ie(t, 0)});")
        elif c == 3:
            t = g.r.choice(FLOATS)
            out.append(f"println!(\"[{{:{fl}{g.pick('', '.0', '.1', '.p$', '.12')}{g.pick('', '?', 'e')}}}]\", {g.fe(t, 0)});")
        elif c == 4:
            out.append(f"println!(\"[{{:{fl.replace('+', '').replace('#', '').replace('0', '')}{g.pick('', '.2', '.p$')}}}] [{{:?}}]\", {g.r.choice(STRS)}, {g.r.choice(CHARS)});")
        elif c == 5:
            t = g.r.choice(INTS)
            s = g.pick("", "+", "-", "0", "12", "-128", "255", "256", "99999999999999999999", "1_0", " 1", "+-1", "ff")
            out.append(f"println!(\"{{:?}} {{:?}}\", bb(\"{s}\").parse::<{t}>(), {t}::from_str_radix(bb(\"{s}\"), {g.pick(2, 8, 16, 36)}));")
        elif c == 6:
            t = g.r.choice(FLOATS)
            s = g.pick("1", "1.5e3", ".5", "5.", "inf", "-NaN", "1e400", "1e-400", "0.1", "123456789012345678901234567890", "e5", "", "-0", "3.4028236e38", "4.9e-324", "1_0")
            out.append(f"println!(\"{{:?}}\", bb(\"{s}\").parse::<{t}>());")
        elif c == 7:
            out.append(f"println!(\"{{:{g.pick('?', '#?', '02x?', '5?', '#x?')}}}\", (vec![Some({g.n(0, 99)}), None], [{g.n(0, 9)}u8; {g.n(0, 2)}], ()));")
        elif c == 8:
            n = g.fresh("F")
            g.items.append(f"#[derive(Debug, Clone, Default, PartialEq, PartialOrd)] struct {n} {{ a: i32, r#type: Option<{g.pick('u8', 'String', 'f32')}>, c: (), d: [u8; 2] }} #[derive(Debug)] struct U{n}; #[derive(Debug)] struct T{n}(i8, U{n});\nimpl std::fmt::Display for {n} {{ fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {{ if f.alternate() {{ write!(f, \"alt \")?; }} {g.pick('f.pad(' + chr(34) + 'padded' + chr(34) + ')', 'write!(f, ' + chr(34) + '{:>4}|{:?}' + chr(34) + ', self.a, f.width())', 'f.debug_list().entry(&self.a).entry(&self.c).finish()', 'f.pad_integral(self.a >= 0, ' + chr(34) + '0q' + chr(34) + ', ' + chr(34) + '77' + chr(34) + ')')} }} }}")
            out.append(f"{{ let x = {n} {{ a: {g.n(-9, 99)}, ..Default::default() }}; println!(\"{{x:{g.pick('?', '#?')}}} [{{x}}] [{{x:{g.pick('#', '>9', '#^12', '012', '+')}}}] {{:?}} {{:?}}\", T{n}({g.n(-9, 9)}, U{n}), x.partial_cmp(&{n}::default())); }}")
        else:
            out.append(f"println!(\"{{0:>1$}} {{0:<w$}}| {{name}} {{1:.*}} {{{{}}}}\", {g.n(0, 999)}, w, name = {g.r.choice(STRS)});".replace("{1:.*}", "{1}"))
    return out


OPS = [("Add", "add", "+"), ("Sub", "sub", "-"), ("Mul", "mul", "*"), ("Div", "div", "/"), ("Rem", "rem", "%"), ("BitAnd", "bitand", "&"), ("BitOr", "bitor", "|"), ("BitXor", "bitxor", "^"), ("Shl", "shl", "<<"), ("Shr", "shr", ">>")]


def f_ops(g):
    n = g.fresh("N")
    ops = g.r.sample(OPS, g.n(2, 4))
    cp = g.p(0.5)
    der = "#[derive(Debug, PartialEq" + (", Clone, Copy" if cp else ", Clone") + ")]"
    g.items.append(f"{der} struct {n}(i64);")
    g.items.append("use std::ops::*;")
    for tr, m, o in ops:
        k = g.n(1, 9)
        g.items.append(f"impl {tr} for {n} {{ type Output = {n}; fn {m}(self, r: {n}) -> {n} {{ println!(\"{m} {{}} {{}}\", self.0, r.0); {n}((self.0 * {k} + r.0) % 1000) }} }}")
        g.items.append(f"impl {tr}Assign<i64> for {n} {{ fn {m}_assign(&mut self, r: i64) {{ println!(\"{m}= {{}} {{r}}\", self.0); self.0 = (self.0 * {k} - r) % 1000; }} }}")
    g.items.append(f"impl Neg for {n} {{ type Output = {n}; fn neg(self) -> {n} {{ println!(\"neg\"); {n}(-self.0) }} }} impl Not for {n} {{ type Output = i64; fn not(self) -> i64 {{ self.0 + 7 }} }}")
    g.items.append(f"struct B{n} {{ v: Vec<{n}>, k: i64 }} impl Index<usize> for B{n} {{ type Output = {n}; fn index(&self, i: usize) -> &{n} {{ println!(\"ix {{i}}\"); &self.v[i] }} }} impl IndexMut<usize> for B{n} {{ fn index_mut(&mut self, i: usize) -> &mut {n} {{ println!(\"ixm {{i}}\"); self.k += 1; &mut self.v[i] }} }} impl Deref for B{n} {{ type Target = Vec<{n}>; fn deref(&self) -> &Vec<{n}> {{ println!(\"deref\"); &self.v }} }} impl DerefMut for B{n} {{ fn deref_mut(&mut self) -> &mut Vec<{n}> {{ println!(\"derefm\"); &mut self.v }} }}")

    def e(d):
        if d <= 0:
            return f"{n}(t({g.n(1, 99)}, {g.n(0, 50)}))"
        c = g.n(0, 6)
        if c <= 3:
            return f"({e(d - 1)} {g.r.choice(ops)[2]} {e(d - 1)})"
        if c == 4:
            return f"(-{e(d - 1)})"
        if c == 5:
            return f"{n}(!{e(d - 1)})"
        return f"{{ let x = {e(d - 1)}; {e(d - 1)} {g.r.choice(ops)[2]} x }}"
    out = [f"println!(\"{{:?}}\", {e(g.n(1, 3))});", f"let mut b = B{n} {{ v: vec![{', '.join(f'{n}({g.n(0, 9)})' for _ in range(3))}], k: 0 }};"]
    for _ in range(g.n(2, 5)):
        o, i, j = g.r.choice(ops)[2], g.n(0, 2), g.n(0, 2)
        out.append(g.pick(f"b[t(1, {i})] {o}= t(2, {g.n(1, 9)});", f"b[{i}] = {e(1)};", f"println!(\"{{:?}} {{}}\", b[{i}], b.len());", f"b.push({e(0)}); println!(\"{{}}\", b.v.len());", f"b[{i}].0 += t(3, {j});", f"for x in b.iter_mut() {{ *x {o}= {j}; }}", f"let mut z = {e(0)}; z {o}= {{ let y = z.0; t(4, y) }}; println!(\"{{z:?}}\");", f"println!(\"{{}}\", {e(1)} == {e(0)});", f"let q = &mut b[{i}]; *q {o}= 1; q.0 -= 1;",
                          f"let mut a = [t(5, 1), 2, 3]; a[t(6, {i}) as usize] += {{ t(7, 5) }}; let mut u = 1; u += {{ u = 10; u }} + a[{j}]; println!(\"{{a:?}} {{u}}\");"))
    out.append(f"println!(\"{{:?}} {{}}\", b.v, b.k);")
    return out


def f_dyn(g):
    n = g.fresh("T")
    k = [g.n(1, 99) for _ in range(8)]
    g.items.append(f"trait A{n} {{ fn a{n}(&self) -> i64; fn n{n}(&self) -> String {{ format!(\"a{{}}\", self.a{n}()) }} }}\ntrait B{n}: Debug {{ fn b{n}(&mut self, x: i64) -> i64 {{ x + {k[0]} }} }}\ntrait C{n}: A{n} + B{n} {{ fn c{n}(&self) -> i64 {{ self.a{n}() * {k[1]} }} fn own{n}(self: Box<Self>) -> i64; fn gen{n}<T: Into<i64>>(&self, t: T) -> i64 where Self: Sized {{ t.into() + self.a{n}() }} }}")
    tys = []
    for i in range(g.n(2, 3)):
        s = f"S{i}{n}"
        fs = g.pick("i64", "u8", "(i64, u8)", "String", "()", "D")
        mk = {"i64": str(g.n(0, 99)), "u8": str(g.n(0, 255)), "(i64, u8)": f"({g.n(0, 9)}, {g.n(0, 9)})", "String": f"String::from({g.r.choice(STRS)})", "()": "()", "D": f"D({g.n(1, 99)})"}[fs]
        val = {"i64": "self.0", "u8": "self.0 as i64", "(i64, u8)": "self.0.0 + self.0.1 as i64", "String": "self.0.len() as i64", "()": str(g.n(1, 50)), "D": "self.0.0 as i64"}[fs]
        g.items.append(f"#[derive(Debug)] struct {s}({fs}, i64); impl A{n} for {s} {{ fn a{n}(&self) -> i64 {{ {val} + self.1 }}{f' fn n{n}(&self) -> String {{ String::from({chr(34)}own{chr(34)}) }}' if g.p(0.4) else ''} }} impl B{n} for {s} {{{f' fn b{n}(&mut self, x: i64) -> i64 {{ self.1 += x; self.1 * {g.n(1, 9)} }}' if g.p(0.6) else ''} }} impl C{n} for {s} {{{f' fn c{n}(&self) -> i64 {{ -self.a{n}() }}' if g.p(0.3) else ''} fn own{n}(self: Box<Self>) -> i64 {{ self.a{n}() + {g.n(1, 9)} }} }}")
        tys.append(f"{s}({mk}, {g.n(-5, 5)})")
    g.items.append(f"fn up{n}(x: &dyn C{n}) -> &dyn A{n} {{ x }} fn st{n}<X: A{n} + ?Sized>(x: &X) -> i64 {{ x.a{n}() + size_of_val(x) as i64 }}\nimpl dyn A{n} + '_ {{ fn inh{n}(&self) -> i64 {{ self.a{n}() ^ {k[2]} }} }}")
    out = [f"let mut v: Vec<Box<dyn C{n}>> = vec![{', '.join(f'Box::new({x})' for x in tys)}];", f"for x in v.iter_mut() {{ println!(\"{{}} {{}} {{}} {{}} {{x:?}}\", x.a{n}(), x.b{n}({k[3]}), x.c{n}(), x.n{n}()); }}"]
    for _ in range(g.n(2, 5)):
        i = g.n(0, len(tys) - 1)
        out.append(g.pick(f"println!(\"{{}}\", up{n}(&*v[{i}]).n{n}());", f"println!(\"{{}}\", st{n}(&*v[{i}]));", f"let u: &mut dyn B{n} = &mut *v[{i}]; println!(\"{{}} {{u:?}}\", u.b{n}({g.n(1, 9)}));", f"println!(\"{{}}\", up{n}(v[{i}].as_ref()).inh{n}());", f"println!(\"{{}}\", v.iter().map(|x| x.c{n}()).max().unwrap());", f"v.sort_by_key(|x| x.a{n}()); println!(\"{{v:?}}\");", f"println!(\"{{}}\", {tys[i]}.gen{n}({g.n(0, 9)}u8));", f"{{ let r: std::rc::Rc<dyn A{n}> = std::rc::Rc::new({tys[i]}); let r2 = r.clone(); drop(r); println!(\"{{}}\", r2.a{n}()); }}", f"{{ let w: &dyn std::any::Any = &{g.pick('5i32', '7u8', chr(34) + 'x' + chr(34))}; println!(\"{{:?}} {{}}\", w.downcast_ref::<i32>(), w.is::<&str>()); }}"))
    out.append(f"while let Some(x) = v.pop() {{ println!(\"{{}}\", x.own{n}()); }}")
    return out


def f_niche(g):
    e = g.fresh("E")
    m = g.n(1, 5)
    g.items.append(f"#[derive(Debug, Clone, Copy, PartialEq, Eq, PartialOrd, Ord, Hash)] enum {e} {{ {', '.join(f'V{i}' for i in range(m))} }}\n#[derive(Debug, Clone, PartialEq)] enum M{e} {{ A(bool, u32), B, C(Option<char>), D({e}), F(Box<i32>) }}\n#[repr({g.pick('u8', 'i8', 'i16', 'u32')})] #[derive(Debug, Clone, Copy, PartialEq)] enum R{e} {{ P = {g.n(0, 9)}, Q = {g.n(20, 90)}, R }}")
    base = [("bool", ["true", "false"]), ("char", CHARS), (e, [f"{e}::V{i}" for i in range(m)]), ("std::num::NonZeroU8", ["std::num::NonZeroU8::MIN", "std::num::NonZeroU8::MAX"]), ("Box<u8>", ["Box::new(3)"]), ("&'static str", STRS), ("u8", ["0", "255"]), ("std::cmp::Ordering", ["std::cmp::Ordering::Less", "std::cmp::Ordering::Greater"]), ("String", ["String::new()", "String::from(\"q\")"]), ("Vec<u8>", ["vec![1]", "vec![]"]), ("()", ["()"]), (f"M{e}", [f"M{e}::A(true, 9)", f"M{e}::B", f"M{e}::C(None)", f"M{e}::C(Some('x'))", f"M{e}::D({e}::V0)", f"M{e}::F(Box::new(4))"]), (f"R{e}", [f"R{e}::P", f"R{e}::R"]), ("fn(i32) -> i32", None)]
    base = [b for b in base if b[1]]

    def ty(d):
        c = g.n(0, 5)
        if d <= 0 or c <= 1:
            b = g.r.choice(base)
            return b[0], lambda: g.r.choice(b[1])
        t, v = ty(d - 1)
        if c <= 3:
            return f"Option<{t}>", lambda: "None" if g.p(0.35) else f"Some({v()})"
        t2, v2 = ty(d - 1)
        if c == 4:
            return f"Result<{t}, {t2}>", lambda: f"Ok({v()})" if g.p(0.5) else f"Err({v2()})"
        return f"({t}, {t2})", lambda: f"({v()}, {v2()})"
    out = []
    for _ in range(g.n(2, 4)):
        t, v = ty(g.n(1, 4))
        out.append(f"{{ let a: [{t}; 3] = bb([{v()}, {v()}, {v()}]); println!(\"{{}} {{}} {{a:?}} {{}} {{:?}}\", size_of::<{t}>(), align_of::<{t}>(), a[0] == a[1], a.iter().rposition(|x| *x == a[0])); }}")
        if t.startswith("Option<"):
            out.append(f"{{ let mut o: {t} = bb({v()}); let p = o.take(); println!(\"{{o:?}} {{p:?}} {{}}\", p.is_some()); let mut o = p; {g.pick(f'o = o.or_else(|| {v()}); println!({chr(34)}{{o:?}}{chr(34)});', f'if let Some(x) = o.as_mut() {{ println!({chr(34)}{{x:?}}{chr(34)}); }} else {{ println!({chr(34)}no{chr(34)}); }}')} }}")
    out.append(f"println!(\"{{}} {{}} {{:?}}\", R{e}::Q as i64, bb(R{e}::R) as u8, {{ let mut a = [{', '.join(f'{e}::V{g.n(0, m - 1)}' for _ in range(4))}]; a.sort(); a.map(|x| x as u8) }});")
    return out


# ---- the bare families (--bare): core alone, integers printed by p, no panic; a value's type is told by Id's constant, so a
# literal whose written type is lost (i32 in its place) shows
IDS = ["u8", "i16", "u32", "i64", "i8", "u64", "i32"]


class Ty:
    """A generic type of the case: its parameters, types (T..) and constants (N.. usize, K.. of others), in a random order."""

    def __init__(self, g, enum):
        self.g, self.enum, self.name = g, enum, g.fresh("E" if enum else "S")
        ps = [("t", g.fresh("T")) for _ in range(g.n(1, 2))] + [("n", g.fresh("N")) for _ in range(g.n(0, 2))] + [(g.pick("k", "b", "c"), g.fresh("K")) for _ in range(g.n(0, 1))]
        g.r.shuffle(ps)
        self.ps = ps
        self.ts, self.ns = [n for k, n in ps if k == "t"], [n for k, n in ps if k == "n"]
        ct = {"n": "usize", "k": "i8", "b": "bool", "c": "char"}
        self.decl = ", ".join(n if k == "t" else f"const {n}: {ct[k]}" for k, n in ps)
        self.fs = [(f"f{i}", t, self.g.pick(None, *self.ns) if self.ns else None) for i, t in enumerate(self.ts)]
        ft = lambda t, n: f"[{t}; {n}]" if n else t
        if enum:
            self.vs = [(f"V{i}", g.pick("tuple", "struct"), f) for i, f in enumerate(self.fs)] + [("U", "unit", None)]
            g.items.append(f"enum {self.name}<{self.decl}> {{ " + ", ".join(v if k == "unit" else (f"{v}({ft(*f[1:])})" if k == "tuple" else f"{v} {{ {f[0]}: {ft(*f[1:])} }}") for v, k, f in self.vs) + " }")
        else:
            self.tuple = g.p(0.3)
            g.items.append(f"struct {self.name}<{self.decl}>" + ("(" + ", ".join(ft(*f[1:]) for f in self.fs) + ");" if self.tuple else " { " + ", ".join(f"{f[0]}: {ft(*f[1:])}" for f in self.fs) + " }"))
        cs = [f"{n} as i64" for k, n in ps if k != "t" and k != "c"] + [f"{n} as u32 as i64" for k, n in ps if k == "c"]
        g.items.append("impl<" + ", ".join(n + ": Id" if k == "t" else f"const {n}: {ct[k]}" for k, n in ps) + f"> {self.name}<{', '.join(n for _, n in ps)}> {{ const H: i64 = " + " * 7 + ".join([f"{t}::I" for t in self.ts] + cs) + "; const A: [i64; 2] = [Self::H, " + str(g.n(1, 9)) + "]; fn h(&self) -> i64 { Self::H } fn st() -> i64 { Self::H * 3 + Self::A[1] } }")

    def args(self):
        g = self.g
        self.at = {n: (g.r.choice(IDS) if k == "t" else g.n(1, 4) if k == "n" else g.n(-5, 5) if k == "k" else g.pick("true", "false") if k == "b" else g.pick("'a'", "'z'")) for k, n in self.ps}

        def w(k, n):
            v = self.at[n]
            if k == "n":
                c = g.n(0, 5)
                if c == 0:
                    q = g.fresh("Q")
                    g.items.append(f"const {q}: usize = {v};")
                    return q
                return f"{{ {v - 1} + 1 }}" if c == 1 else str(v)
            return f"{{ {v} }}" if k == "k" and g.p(0.3) else str(v)
        return ", ".join(w(k, n) for k, n in self.ps)

    def fv(self, f):
        _, t, n = f
        v = str(self.g.n(0, 100))
        return f"[{v}; {self.at[n]}]" if n else v


def f_written(g):
    out = []
    for _ in range(g.n(2, 4)):
        ty = Ty(g, g.p(0.4))
        x, a = g.fresh("x"), ty.args()
        ids = lambda f, v: f"p(id(&{v}{'[0]' if f[2] else ''}));"
        if ty.enum:
            v, k, f = g.r.choice(ty.vs)
            pre = f"{ty.name}::<{a}>::{v}" if g.p(0.6) else f"{ty.name}::{v}::<{a}>"
            e = pre if k == "unit" else f"{pre}({ty.fv(f)})" if k == "tuple" else f"{pre} {{ {f[0]}: {ty.fv(f)} }}"
            out.append(f"let {x} = {e}; p({x}.h()); p(sz(&{x}));")
            if f:
                y = g.fresh("y")
                pt = f"{ty.name}::{v}({y})" if k == "tuple" else f"{ty.name}::{v} {{ {f[0]}: {y} }}"
                out.append(f"if let {pt} = &{x} {{ p(id({'&' if f[2] else ''}{y}{'[0]' if f[2] else ''})); }}")
        else:
            fs = ty.fs[::-1] if g.p(0.3) and not ty.tuple else ty.fs
            e = f"{ty.name}::<{a}>" + ("(" + ", ".join(ty.fv(f) for f in fs) + ")" if ty.tuple else " { " + ", ".join(f"{f[0]}: {ty.fv(f)}" for f in fs) + " }")
            c = g.n(0, 3)
            if c == 0 and not ty.tuple:
                f, y = g.r.choice(ty.fs), g.fresh("y")
                e2 = f"{ty.name} {{ " + ", ".join(f"{h[0]}: {ty.fv(h)}" for h in ty.fs) + " }"
                out.append(f"let {ty.name}::<{a}> {{ {f[0]}: {y}, .. }} = {e2}; {ids(f, y)}")
            elif c == 1 and not ty.tuple:
                al, tn = g.fresh("Al"), g.fresh("X")
                free = g.r.choice(ty.ts)
                w = ", ".join(tn if n == free else str(ty.at[n]) for _, n in ty.ps)
                g.items.append(f"type {al}<{tn}> = {ty.name}<{w}>;")
                e = f"{al}::<{ty.at[free]}>" + e[e.index(" {", len(ty.name) + len(a) + 4):]
                out.append(f"let {x} = {e}; p({x}.h()); p({al}::<{ty.at[free]}>::st());")
            else:
                f = g.r.choice(ty.fs)
                out.append(f"let {x} = {e}; p({x}.h()); p(sz(&{x})); {ids(f, x + '.' + (f[0][1:] if ty.tuple else f[0]))}")
        if g.p(0.4):
            out.append(f"p({ty.name}::<{ty.args()}>::st()); p({ty.name}::<{ty.args()}>::H); p({ty.name}::<{ty.args()}>::A[0]);")
    for _ in range(g.n(1, 3)):
        i, j, x = g.r.choice(IDS), g.r.choice(IDS), g.fresh("x")
        c = g.n(0, 9)
        n1, n2 = g.n(0, 9), g.n(1, 4)
        if c <= 3:
            e, a = g.pick((f"Option::<{i}>::Some({n1})", ".as_ref().unwrap()"), (f"Some::<{i}>({n1})", ".as_ref().unwrap()"), (f"core::ops::Range::<{i}> {{ start: {n1}, end: 9 }}", ".start"),
                          (f"core::ops::RangeFrom::<{i}> {{{{ start: {n1} }}}}", ".start"), (f"core::num::Wrapping::<{i}>({n1})", ".0"), (f"core::cmp::Reverse::<{i}>({n1})", ".0"), (f"Result::<{i}, {j}>::Err({n1})", ""), (f"None::<{i}>", ""), (f"Result::<{i}, {j}>::Ok({n1})", ""))
            out.append(f"let {x} = {e}; p(sz(&{x}));" + (f" p(id({'' if a.startswith('.as') or a.endswith('()') else '&'}{x}{a}));" if a else ""))
        elif c <= 5:
            f = g.fresh("f")
            g.items.append(f"fn {f}<A: Id, const N: usize, B: Id>(a: A, b: B) -> i64 {{ A::I * 100 + B::I * 10 + N as i64 + sz(&[a]) }}")
            out.append(f"p({f}::<{i}, {n2}, {j}>({n1}, 2)); p({f}::<{i}, {{ {n2} * 2 }}, _>({n1}, 2{j})); p({f}::<_, {n2}, {j}>({n1}{i}, 2));")
        elif c <= 7:
            t = g.fresh("Tr")
            g.items.append(f"trait {t}<const N: usize, T> {{ const C: i64; fn {t.lower()}(x: T) -> i64; }} impl<T: Id, const N: usize> {t}<N, T> for u8 {{ const C: i64 = T::I - N as i64; fn {t.lower()}(x: T) -> i64 {{ T::I * 10 + N as i64 }} }}")
            out.append(f"p(<u8 as {t}<{n2}, {i}>>::{t.lower()}({n1})); p(<u8 as {t}<{n2}, {j}>>::C); ")
        else:
            s, m = g.fresh("M"), g.fresh("m")
            g.items.append(f"struct {s}; impl {s} {{ fn {m}<const N: usize, T: Id>(&self, x: T) -> i64 {{ T::I * 10 + N as i64 }} }}")
            out.append(f"p({s}.{m}::<{n2}, {i}>({n1})); p({s}::{m}::<{n2}, {j}>(&{s}, {n1}));")
    return out


def f_names(g):
    """Items of few names in the blocks of one function: each block's are its own."""
    out, nm = [], g.pick("f", "g")
    names = g.r.sample(["A", "Be", "Cc"], 2)

    def item():
        n, v = g.r.choice(names), g.n(1, 99)
        k = g.n(0, 9)
        l = n.lower()
        if k == 0:
            return f"fn {l}() -> i64 {{ {v} }}", f"p({l}());"
        if k == 1:
            return f"fn {l}<T: Id>(x: T) -> i64 {{ T::I * 100 + {v} }}", f"p({l}(1{g.r.choice(IDS)})); p({l}::<{g.r.choice(IDS)}>(2));"
        if k == 2:
            return f"const {n}: i64 = {v};", f"p({n}); p(*(&{n}));"
        if k == 3:
            return f"static {n}: i64 = {v};", f"p({n});"
        if k == 4:
            return f"static mut {n}: i64 = {v};", f"unsafe {{ {n} += 1; p({n}); }}"
        if k == 5:
            i = g.r.choice(IDS)
            return f"struct {n}({i}); impl {n} {{ const C: i64 = {v}; fn m(&self) -> i64 {{ {n}::C * 10 + self.0 as i64 }} }}" + (f" impl Drop for {n} {{ fn drop(&mut self) {{ p(-{v}); }} }}" if g.p(0.4) else ""), f"{{ let x = {n}({g.n(0, 9)}); p(x.m()); p(sz(&x)); }}"
        if k == 6:
            return f"enum {n} {{ X = {v}, Y, Z = {v + g.n(3, 9)} }}", f"p({n}::Y as i64); p({n}::Z as i64);"
        if k == 7:
            return f"struct {n}; impl Nm for {n} {{ const K: i64 = {v}; fn nm(&self) -> i64 {{ Self::K + {g.n(1, 9)} }} }}", f"p({n}.nm()); {{ let d: &dyn Nd = &{n}; p(d.nd()); }} p(<{n} as Nm>::K);"
        if k == 8:
            return f"const {n}: usize = {v % 5 + 1}; ", f"p([0u8; {n}].len() as i64); p(match bb(3i64) as usize {{ {n} => 1, _ => 2 }});"
        return f"union {n} {{ a: u{g.pick(8, 16, 32)}, b: u8 }}", f"p(size_of::<{n}>() as i64);"

    def block(d):
        i, u = item()
        b = [i, u] if g.p(0.6) else [u, i]
        for _ in range(g.n(0, 2) if d else 0):
            c = g.n(0, 4)
            x = block(d - 1)
            b.insert(g.n(0, len(b)), x if c <= 2 else f"let c = |z: i64| {{ {x} z }}; c(1);" if c == 3 else f"let mut i = 0; while i < 2 {{ i += 1; {x} }}")
        return "{ " + " ".join(b) + " }"
    for _ in range(g.n(2, 5)):
        out.append(block(2))
    if g.p(0.5):
        m = g.fresh("mk")
        g.items.append(f"macro_rules! {m} {{ ($n:ident, $v:expr) => {{ fn $n() {{ static S: i64 = $v; const Q: i64 = $v + 1; fn h() -> i64 {{ $v * 2 }} p(S + Q * h()); }} }}; }} {m}!({m}a, {g.n(1, 9)}); {m}!({m}b, {g.n(1, 9)});")
        out.append(f"{m}a(); {m}b(); {m}a();")
    return out


def f_assoc(g):
    """Associated constants: defaults, through one another and through generic implementations, in lengths and patterns."""
    t, out = g.fresh("Tc"), []
    tys = g.r.sample(IDS, 3)
    g.items.append(f"trait {t} {{ const A: i64 = {g.n(1, 9)}; const B: i64 = Self::A * {g.n(2, 5)} + {g.n(0, 9)}; const N: usize = {g.n(1, 4)}; const S: Self::O; type O: Oo; const G: i64 = {g.pick('Self::B - Self::N as i64', 'if Self::A > 3 { Self::B } else { -Self::A }', 'cf(Self::A, Self::B)')}; fn w(&self) -> i64 {{ Self::G * 2 + Self::A }} }}")
    g.items.append(f"const fn cf(a: i64, b: i64) -> i64 {{ let mut i = 0; let mut r = a; while i < {g.n(1, 5)} {{ r = r * 2 + b; i += 1; }} r }}")
    for ty in tys:
        o = g.r.choice(IDS)
        ov = "".join(f"const {c}: {ct} = {e}; " for c, ct, e in [("A", "i64", str(g.n(-20, 20))), ("B", "i64", g.pick(f"Self::A - {g.n(1, 9)}", str(g.n(1, 50)))), ("N", "usize", str(g.n(0, 5)))] if g.p(0.45))
        g.items.append(f"impl {t} for {ty} {{ {ov}type O = {o}; const S: {o} = {g.n(0, 100)}; }}")
    g.items.append(f"impl<T: {t}, U: {t}> {t} for (T, U) {{ const A: i64 = T::A * 2 - U::A; {g.pick('', 'const N: usize = T::N + U::N; ')}type O = T::O; const S: T::O = T::S; }}\nimpl<T: {t}> {t} for Option<T> {{ {g.pick('', 'const B: i64 = <(T, T) as ' + t + '>::B + 1; ')}type O = u8; const S: u8 = T::N as u8; }}")
    g.items.append(f"struct Hc<T, const N: usize>(T); impl<T: {t}, const N: usize> Hc<T, N> {{ const Z: i64 = T::G + N as i64; const L: [i64; 3] = [Self::Z, T::A, N as i64]; const P: (i64, u8) = (T::B, N as u8); fn s() -> i64 {{ Self::Z * 2 + Self::L[1] + Self::P.0 + Self::P.1 as i64 }} }}\nfn gg<T: {t}>(i: usize) -> i64 {{ let a = [T::A, T::B, T::G]; a[i % 3] + T::S.oo() * 10 + T::N as i64 }}")

    def ty(d):
        c = g.n(0, 3)
        return g.r.choice(tys) if d <= 0 or c <= 1 else f"Option<{ty(d - 1)}>" if c == 2 else f"({ty(d - 1)}, {ty(d - 1)})"
    for _ in range(g.n(3, 6)):
        x = ty(g.n(0, 2))
        c = g.n(0, 6)
        q = f"<{x} as {t}>"
        out.append([f"p({q}::A); p({q}::B); p({q}::G);", f"p({q}::S.oo());", f"p(gg::<{x}>({g.n(0, 5)}));", f"p(Hc::<{x}, {g.n(0, 5)}>::s());", f"p(Hc::<{x}, {g.n(0, 5)}>::L[{g.n(0, 2)}]);",
                    f"p([7u8; {q}::N].len() as i64);", f"p(match bb({g.n(-9, 20)}i64) {{ {q}::A => 1, {g.n(21, 30)} => 2, _ => 3 }});"][c])
    out.append(f"p(({g.n(0, 9)} as {tys[0]}).w());")
    return out


def f_items(g):
    """Items a macro writes at the module's level, called for several names; defaulted type parameters written in part; line!() and column!() in
    macros; a trait shadowed in a block."""
    out, ms, me, mt, E, S, Al, T = [], *(g.fresh(x) for x in ("st", "en", "tr", "Df", "Ds", "Dl", "Tt"))
    a, b, c = g.n(2, 9), g.n(1, 9), g.n(1, 9)
    der = g.pick("", "#[derive(Clone, Copy)] ")
    g.items.append(f"macro_rules! {ms} {{ ($n:ident, $t:ty, $k:expr) => {{ {der}struct $n($t); impl $n {{ const K: i64 = $k; fn k(&self) -> i64 {{ self.0 as i64 * $k + Self::K }} fn mk(x: $t) -> Self {{ $n(x) }} }} }}; }}")
    g.items.append(f"macro_rules! {me} {{ ($n:ident {{ $($v:ident = $x:expr),* }}) => {{ {der}enum $n {{ $($v),*, Zz(i64) }} impl $n {{ fn v(&self) -> i64 {{ match self {{ $($n::$v => $x,)* $n::Zz(q) => *q }} }} }} }}; }}")
    g.items.append(f"trait {T} {{ fn t(&self) -> i64; const C: i64 = {g.n(1, 50)}; }} macro_rules! {mt} {{ ($($t:ty => $v:expr),* $(,)?) => {{ $(impl {T} for $t {{ fn t(&self) -> i64 {{ *self as i64 + $v }} {g.pick('', 'const C: i64 = $v * 2;')} }})* }}; }}")
    ns = [(g.fresh("Sa"), g.r.choice(IDS)) for _ in range(g.n(1, 3))]
    es = [g.fresh("Ea") for _ in range(g.n(1, 2))]
    ts = g.r.sample(IDS, g.n(2, 3))
    for n, t in ns:
        g.items.append(f"{ms}!({n}, {t}, {g.n(1, 9)});")
    for n in es:
        g.items.append(f"{me}!({n} {{ Va = {g.n(1, 50)}, Vb = {g.n(1, 50)} }});")
    g.items.append(f"{mt}!({', '.join(f'{t} => {g.n(1, 50)}' for t in ts)});")
    g.items.append(f"enum {E}<T, U = u32, V = {g.r.choice(IDS)}> {{ A(T), B(U), C {{ v: V }}, D }} struct {S}<T, U = {g.r.choice(IDS)}, const N: usize = {g.n(1, 6)}> {{ a: T, b: U, n: [u8; N] }} impl<T, U, const N: usize> {S}<T, U, N> {{ fn z(&self) -> i64 {{ sz(&self.a) * 100 + sz(&self.b) * 10 + N as i64 }} }} type {Al}<X, Y = u64> = {E}<Y, X>;")
    ln = g.fresh("ln")
    g.items.append(f"macro_rules! {ln} {{ () => {{ (line!() as i64, column!() as i64) }}; ($x:expr) => {{ {{ let (a, b) = {ln}!(); (a * 2 + $x, b) }} }}; }}")
    t = lambda: g.r.choice(IDS)
    for _ in range(g.n(3, 6)):
        n, ty = g.r.choice(ns)
        e, u = g.r.choice(es), g.r.choice(ts)
        s3 = (g.n(0, 9), g.n(0, 9))
        out.append(g.pick(
            f"p({n}({g.n(0, 99)}).k() + {n}::K);", f"{{ let x = {n}::mk({g.n(0, 99)}); p(x.0 as i64); p(sz(&x)); }}",
            f"{{ let x = {e}::{g.pick('Va', 'Vb', f'Zz({a})')}; p(x.v()); p(match x {{ {e}::Va => 1, {e}::Zz(k) => k, _ => 3 }}); }}",
            f"p(({g.n(0, 99)} as {u}).t()); p(<{u} as {T}>::C);",
            f"p(sz(&{E}::<{t()}>::{g.pick('A(1)', 'B(2)', 'D', 'C { v: 3 }')}));", f"p(sz(&{E}::<{t()}, {t()}>::{g.pick('A(1)', 'B(2)', 'D', 'C { v: 3 }')}));",
            f"if let {E}::<{t()}>::A(x) = {E}::A({b}) {{ p(sz(&x)); p(x as i64); }}", f"{{ let x = {Al}::<{t()}>::{g.pick('A(4)', 'B(5)')}; p(sz(&x)); if let {E}::B(y) = x {{ p(sz(&y)); }} }}",
            f"{{ let x = {S}::<{t()}> {{ a: {s3[0]}, b: {s3[1]}, n: Default::default() }}; p(x.z()); }}".replace("Default::default()", "[1; _]"),
            f"p({ln}!().0); p({ln}!({c}).0 + {ln}!({c}).1);",
            f"{{ trait {T} {{ fn t(&self) -> i64; }} impl {T} for {u} {{ fn t(&self) -> i64 {{ {g.n(1, 50)} }} }} p(<{u} as {T}>::t(&1)); p({T}::t(&(2 as {u}))); }} p(<{u} as {T}>::t(&1));"))
    return out


def f_arrays(g):
    """Arrays of values that say when they drop: elements moved out by patterns, assigned, on some paths."""
    out = []
    cnt = [0]

    def mk():
        cnt[0] += 1
        return f"B({cnt[0]})"

    def ty(d):
        c = g.n(0, 4)
        if d <= 0 or c <= 1:
            return ("b",)
        if c <= 3:
            return ("a", ty(d - 1), g.n(1, 4))
        return ("t", [ty(d - 1) for _ in range(g.n(2, 3))])

    def val(t):
        return mk() if t[0] == "b" else "[" + ", ".join(val(t[1]) for _ in range(t[2])) + "]" if t[0] == "a" else "(" + ", ".join(val(x) for x in t[1]) + ")"

    def pat(t, b):
        c = g.n(0, 5)
        if c == 0:
            return "_"
        if c == 1 or t[0] == "b":
            v = g.fresh()
            b.append((v, t))
            return v
        if t[0] == "t":
            return "(" + ", ".join(pat(x, b) for x in t[1]) + ")"
        n = t[2]
        i, j = sorted((g.n(0, n), g.n(0, n)))
        pre, suf = [pat(t[1], b) for _ in range(i)], [pat(t[1], b) for _ in range(n - j)]
        if i == j and g.p(0.5):
            mid = []
        elif g.p(0.5) and j > i:
            v = g.fresh()
            b.append((v, ("a", t[1], j - i)))
            mid = [f"{v} @ .."]
        else:
            mid = [".."]
        return "[" + ", ".join(pre + mid + suf) + "]"

    def look(v, t):
        return f"{v}.0" if t[0] == "b" else look(f"{v}[{g.n(0, t[2] - 1)}]", t[1]) if t[0] == "a" else "0"

    def use(b):
        return " ".join(f"p({look(v, t)});" for v, t in b if t[0] != "t" and g.p(0.7))
    for _ in range(g.n(2, 4)):
        t = ("a", ty(g.n(0, 2)), g.n(1, 5))
        a, b = g.fresh("a"), []
        s = [f"let mut {a} = {val(t)};"]
        for _ in range(g.n(0, 2)):
            s.append(f"{a}[{g.n(0, t[2] - 1)}] = {val(t[1])};" if g.p(0.6) else f"{a}[bb({g.n(0, t[2] - 1)}i64) as usize] = {val(t[1])};")
        pt = pat(t, b)
        mv = f"{{ let {pt} = {a}; {use(b)} }}"
        c = g.n(0, 4)
        if c <= 1:
            s.append(mv)
        elif c == 2:
            s.append(f"if bb({g.n(0, 1)}i64) == 1 {{ {mv} p({1000 + cnt[0]}); }}")
        elif c == 3:
            s.append(f"let mut i = 0; while i < 2 {{ if i == {g.n(0, 2)} {{ {mv} break; }} i += 1; }}")
        else:
            s.append(f"{mv} {a} = {val(t)};")
        s.append(f"p({2000 + cnt[0]});")
        out.append("{ " + " ".join(s) + " }")
    return out


def f_drops(g):
    """Structs, tuples and enums of values that say when they drop: parts moved, assigned, in scrutinees, tails and loops."""
    out, cnt = [], [0]
    sn, en = g.fresh("S"), g.fresh("E")
    dr = g.p(0.3)
    g.items.append(f"struct {sn} {{ a: B, b: (B, B), c: Option<B> }}\nenum {en} {{ X(B, B), Y {{ m: B, n: {sn} }}, Z }}\nfn mk(n: i64) -> B {{ p(n); B(n) }}\nfn eat(b: B) -> i64 {{ b.0 + 500 }}\nfn pass(b: B) -> B {{ p(700); b }}" + (f"\nstruct W{sn}(B, B); impl Drop for W{sn} {{ fn drop(&mut self) {{ p(900 + self.0.0); }} }}" if dr else ""))

    def b():
        cnt[0] += 1
        n = cnt[0]
        return g.pick(f"B({n})", f"mk({n})", f"pass(B({n}))", f"B({n})")

    def st():
        fs = [f"a: {b()}", f"b: ({b()}, {b()})", f"c: {g.pick('None', f'Some({b()})')}"]
        g.r.shuffle(fs)
        return f"{sn} {{ {', '.join(fs)} }}"

    def en_():
        return g.pick(f"{en}::X({b()}, {b()})", f"{en}::Y {{ m: {b()}, n: {st()} }}", f"{en}::Z")
    for _ in range(g.n(3, 6)):
        c = g.n(0, 12)
        x, y, z = g.fresh("x"), g.fresh("y"), g.fresh("z")
        cond = f"bb({g.n(0, 2)}i64) {g.pick('==', '!=')} 1"
        m = 3000 + cnt[0]
        if c == 0:
            s = f"let {x} = {st()}; let {y} = {x}.{g.pick('a', 'b', 'b.0', 'b.1', 'c')}; p({m});"
        elif c == 1:
            s = f"let mut {x} = {st()}; if {cond} {{ let _{y} = {x}.b.{g.n(0, 1)}; p({m}); }} {g.pick('', f'{x}.a = {b()};', f'{x}.c = Some({b()});')} p({m + 1});"
        elif c == 2:
            pt = g.pick(f"{sn} {{ a, .. }}", f"{sn} {{ b: (_, {y}), .. }}", f"{sn} {{ a: _, b: ({y}, {z}), c: _ }}", f"{sn} {{ c: Some({y}), .. }}", f"{sn} {{ a: ref {y}, ref b, .. }}")
            v = st()
            s = f"let {pt} = {g.pick(v, f'({{ let q = {v}; q }})')}{' else { p(1); return }' if 'Some' in pt else ''}; p({m});"
        elif c == 3:
            s = f"match ({en_()}) {{ {en}::X({y}, _) if {y}.0 % 2 == 0 => p({y}.0), {en}::X(_, {z}) => {{ p({z}.0); }} {en}::Y {{ n: {sn} {{ b: ({y}, _), .. }}, .. }} => p({y}.0), {en}::Z => p({m}) }} p({m + 1});"
        elif c == 4:
            s = f"let {x} = {en_()}; if let {en}::{g.pick(f'X({y}, ..)', f'Y {{ m: {y}, .. }}')} = {g.pick('', '&')}{x} {{ p({y}.0); }} p({m});"
        elif c == 5:
            s = f"p({g.pick(f'{b()}.0 + {b()}.0', f'eat({b()}) + {b()}.0', f'{{ let q = {b()}; q.0 }} * {b()}.0', f'match {b()}.0 {{ 1 => 2, k => k }}')}); p({m});"
        elif c == 6:
            s = f"let mut i = 0; loop {{ let {x} = {b()}; i += 1; if i == {g.n(1, 3)} {{ continue; }} if i > {g.n(2, 4)} {{ break; }} {g.pick(f'let _ = {x};', f'eat({x});', f'p({x}.0);')} }} p({m});"
        elif c == 7:
            s = f"let mut {x} = {b()}; {x} = {b()}; let {y} = core::mem::replace(&mut {x}, {b()}); p({y}.0); {g.pick(f'{x} = {y};', '')} p({m});"
        elif c == 8:
            s = f"let {x} = {b()}; let {y} = {b()}; let f = move || {{ {g.pick(f'let _q = {x}; p({y}.0);', f'p({x}.0 + {y}.0);', f'eat({y}); p({x}.0);')} }}; p({m}); f(); p({m + 1});"
        elif c == 9:
            f = g.fresh("fn")
            g.items.append(f"fn {f}(k: i64, q: B) -> i64 {{ let _a = {b()}; if k == 1 {{ return q.0; }} let {x} = ({b()}, {b()}); if k == 2 {{ let _m = {x}.1; return {b()}.0; }} {g.pick('q.0', f'{b()}.0', 'eat(q)', f'{{ let _z = q; {x}.0.0 }}')} }}")
            s = f"p({f}({g.n(0, 3)}, {b()})); p({m}); p({f}({g.n(0, 3)}, {b()}));"
        elif c == 10:
            s = f"let {x} = Some({b()}); if let Some({y}) = {x} && {y}.0 {g.pick('>', '==')} {g.n(0, 9)} && {b()}.0 > 1 {{ p({m}); }} else {{ p({m + 1}); }} p({m + 2});"
        elif c == 11 and dr:
            s = f"let {x} = W{sn}({b()}, {b()}); let {y}; {{ let q = W{sn}({b()}, {b()}); {y} = q; }} p({m});"
        else:
            s = f"let {x} = ({b()}, ({b()}, {b()})); let {y}; if {cond} {{ {y} = {x}.1.{g.n(0, 1)}; }} else {{ {y} = {x}.0; p({m}); }} p({y}.0);"
        s = "{ " + s + " }"
        out.append(s)
    return out


def f_macros(g):
    """Macros called several times: each call's items, closures and locals its own; the names of a body its place's."""
    out, m, h = [], g.fresh("m"), g.fresh("h")
    a, b = g.n(2, 9), g.n(1, 9)
    parts = [
        (f"const Q: i64 = $v + {a};", "Q"), ("fn z() -> i64 { $v * 2 }", "z()"), ("static S: i64 = $v - 1;", "S"), (f"let f = |x: i64| x * $v + {b};", f"f({a})"),
        ("let mut n = $v; let mut g = || { n += $v; n }; g();", "g()"), ("struct R(i64); impl R { fn m(&self) -> i64 { self.0 * $v } }", f"R({b}).m()"),
        ("enum E { A = $v, B }", "E::B as i64"), ("let x = $v; let y = $e;", "x - y"), ("static mut C: i64 = 0; unsafe { C += $v; }", "unsafe { C }"),
        ("trait U { fn u(&self) -> i64; } struct Y(i64); impl U for Y { fn u(&self) -> i64 { self.0 + $v } }", f"Y({a}).u()"), ("let t = [$v, $e, 3];", "t[1] + t[0]"),
        (f"fn w<T: Id>(_: T) -> i64 {{ T::I * $v }}", f"w({a}u8) + w({b}u32)"), ("let d = |k: i64| { fn i(k: i64) -> i64 { k - $v } i(k) };", "d($e)")]
    ps = g.r.sample(parts, g.n(2, 4))
    g.items.append(f"macro_rules! {m} {{ ($v:expr, $e:expr) => {{{{ {' '.join(p[0] for p in ps)} {' + '.join(f'({p[1]}) * {10 ** i}' for i, p in enumerate(ps))} }}}}; }}")
    g.items.append(f"macro_rules! {h} {{ () => {{ aa() + KK * {a} + Ty({b}).n() + sz(&Ty({b})) * 1000 }}; ($($x:expr),+) => {{ 0 $(+ {h}!(@ $x))+ }}; (@ $x:expr) => {{ {{ let k = |y: i64| y * 2 + $x; k(1) + $x }} }}; }}")
    tw, mf = g.fresh("tw"), g.fresh("mf")
    fs = [g.fresh("mk") for _ in range(g.n(2, 3))]
    g.items.append(f"macro_rules! {tw} {{ ($b:expr) => {{ $b + $b * {b} }}; }} fn on<F: FnOnce(i64) -> i64>(f: F, x: i64) -> i64 {{ f(x) }} macro_rules! {mf} {{ ($n:ident, $v:expr) => {{ fn $n(y: i64) -> i64 {{ {g.pick('', 'fn i() -> i64 { $v } ')}let c = {g.pick('', 'move ')}|x: i64| x * $v + y; {g.pick('c(y)', f'on(c, {a})', f'c({b}) * 100 + on(c, {a})')} }} }}; }} " + " ".join(f"{mf}!({f}, {g.n(1, 30)});" for f in fs))
    out.append(f"p({' + '.join(f'{f}({g.n(1, 9)})' for f in fs)});")
    out.append(f"{{ let mut n = {a}i64; let mut t = || {{ n += {b}; n }}; p({tw}!({g.pick('t()', '{ let mut c = |x: i64| x + t(); c(3) }', '{ fn z(k: i64) -> i64 { k * 3 } z(t()) }', 'match t() { x if x % 2 == 0 => x, x => { let y = x * 3; y } }', '{ struct W(i64); impl W { fn g(&self) -> i64 { self.0 * 2 } } W(t()).g() }', f'{tw}!({{ let c = |x: i64| x + t(); on(c, 2) }})')})); }}")
    ms = [g.fresh("n") for _ in range(g.n(1, 3))]
    for i, n in enumerate(ms):
        g.items.append(f"mod {n} {{ use super::*; pub fn aa() -> i64 {{ {g.n(1, 50)} }} pub const KK: i64 = {g.n(1, 50)}; pub struct Ty(pub {g.r.choice(IDS)}); impl Ty {{ fn n(&self) -> i64 {{ self.0 as i64 * {g.n(1, 9)} }} }} pub fn run(x: i64) -> i64 {{ {g.pick(f'{h}!()', f'{h}!() + {h}!(x, {g.n(1, 9)})', f'({{ fn aa() -> i64 {{ {g.n(1, 50)} }} {h}!() }}) + {h}!()', f'{m}!({g.n(1, 9)}, {g.n(1, 9)}) + {h}!()')} }} }}")
    for _ in range(g.n(2, 4)):
        out.append(f"p({m}!({g.n(1, 30)}, {g.n(1, 30)}));")
    if g.p(0.5):
        out.append(f"{{ let w = {m}!({g.n(1, 9)}, {m}!({g.n(1, 9)}, {g.n(1, 9)})); p(w); }}")
    for n in ms:
        out.append(f"p({n}::run({g.n(1, 9)}));")
    out.append(f"p({h}!({', '.join(str(g.n(1, 9)) for _ in range(g.n(1, 4)))}));")
    return out


def f_pats(g):
    """Patterns on integers, tuples, arrays, slices, references, generic enums (through their alias too), by constants, ranges and guards."""
    e, al, f, out = g.fresh("E"), g.fresh("Al"), g.fresh("f"), []
    t = g.pick("i8", "i32", "u8", "i64", "u16")
    k = lambda: str(g.n(-20 if t[0] == "i" else 0, 40))
    g.items.append(f"enum {e}<T: 'static> {{ A(T), B {{ x: T, y: i64 }}, C, D(T, [T; 3]), R(&'static {e}<T>) }} type {al}<X> = {e}<X>; trait Nn {{ fn nn(&self) -> i64; }} " + " ".join(f"impl Nn for {x} {{ fn nn(&self) -> i64 {{ *self as i64 }} }}" for x in sorted({t, "i64"})))
    c1, c2, lo = g.n(1, 9), g.n(10, 30), g.n(-9 if t[0] == "i" else 0, 5)
    g.items.append(f"const K1: {t} = {g.pick(str(lo), f'{lo} + 1')}; const LO: {t} = {lo}; const HI: {t} = LO + {g.n(1, 12)}; const CH: char = {g.pick(repr('x'), repr('q'), chr(39) + chr(92) + 'n' + chr(39))}; struct P2; impl P2 {{ const M: {t} = {c2}; }} trait Tp {{ const V: {t} = {c1}; }} impl Tp for u8 {{ const V: {t} = {g.n(1, 40)}; }} impl Tp for i8 {{}}")

    def ip(b, d=1):
        c = g.n(0, 11)
        if c == 0:
            return "_"
        if c <= 3:
            v = g.fresh("b")
            b.append(v)
            return g.pick(v, f"{v} @ ({k()}..)", f"{v} @ (LO..=HI | {k()})", f"{v} @ (K1 | P2::M)")
        if c == 4:
            return "LO..=HI"
        if c == 5:
            x, y = sorted([g.n(0, 40), g.n(0, 40)])
            return f"{x}..={y}" if x < y else str(x)
        return g.pick(k(), "K1", "P2::M", "<u8 as Tp>::V", "<i8 as Tp>::V", f"{k()} | {k()}", f"(..{g.n(1, 9)})", "(HI..)")

    def ep(b, d):
        en = g.pick(e, al, f"{al}::<{t}>", f"{e}::<{t}>")
        c = g.n(0, 6)
        if c == 0:
            return f"{en}::A({ip(b)})"
        if c == 1:
            v = g.fresh("b")
            b.append(v)
            return f"{en}::B {{ x: {ip(b)}, y: {v} }}" if g.p(0.5) else f"{en}::B {{ y: {v}, .. }}"
        if c == 2:
            return f"{en}::C"
        if c == 3:
            v = g.fresh("b")
            q, c = ip(b), g.n(0, 3)
            if c == 3:
                b.append(f"{v}[0]")
            s = f"[{ip(b)}, ..]" if c == 0 else f"[.., {ip(b)}]" if c == 1 else f"[{ip(b)}, _, {ip(b)}]" if c == 2 else f"[_, {v} @ ..]"
            return f"{en}::D({q}, {s})"
        if c == 4 and d > 0:
            return f"{en}::R({ep(b, d - 1)})"
        if c == 5:
            return f"{en}::A(..) | {en}::C"
        return f"{en}::D(..)"

    def ev(d=1):
        en = g.pick(e, al, f"{al}::<{t}>", f"{e}::<{t}>")
        c = g.n(0, 4 if d else 3)
        return [f"{en}::A({k()})", f"{en}::B {{ x: {k()}, y: {g.n(-9, 9)} }}", f"{en}::C", f"{en}::D({k()}, [{k()}, {k()}, {k()}])", "NEST"][c] if c < 4 else f"{en}::R(const {{ &{ev(0)} }})"
    show = lambda i, b: str(i * 1000) + "".join(f" + {v}.nn() * {n + 2}" for n, v in enumerate(b))
    arms = []
    for i in range(g.n(3, 8)):
        b = []
        q = ep(b, 1)
        gd = f" if {b[0]}.nn() % 2 == {g.n(0, 1)}" if b and g.p(0.25) else ""
        arms.append(f"{q}{gd} => {show(i + 1, b)},")
    # a match on a reference binds references: read through them by copy
    g.items.append(f"fn {f}(x: &{e}<{t}>) -> i64 {{ match *x {{ {' '.join(arms)} _ => -1 }} }}")
    for _ in range(g.n(3, 6)):
        out.append(f"p({f}(&{ev()}));")
    b1 = []
    out.append(f"for_each(&[{', '.join(k() for _ in range(g.n(0, 5)))}], |s| p(match s {{ [] => 0, [{ip(b1)}] => {show(1, b1)}, [a, .., b] => *a as i64 * 3 + *b as i64, _ => 9 }}));".replace("for_each(&[]", f"for_each(&[] as &[{t}]"))
    g.items.append(f"fn for_each(s: &[{t}], f: impl Fn(&[{t}])) {{ let mut i = 0; while i <= s.len() {{ f(&s[i..]); i += 1; }} }}")
    b2 = []
    q = f"({ip(b2)}, {g.pick('CH', chr(39) + 'a' + chr(39) + '..=' + chr(39) + 'q' + chr(39), '_')}, {g.pick('true', '_', 'false')})"
    out.append(f"p(match (bb({k()}{t}), bb({g.pick('CH', repr('x'), repr('b'))}), bb({g.pick('true', 'false')})) {{ {q} => {show(2, b2)}, (K1 | P2::M, _, _) => 5, _ => 6 }});")
    return out


def f_clos(g):
    """Closures by reference, by mutable reference and by move, called directly and through generic bounds and dyn references."""
    ap, am, ao, out = g.fresh("ap"), g.fresh("am"), g.fresh("ao"), []
    g.items.append(f"fn {ap}<F: Fn(i64) -> i64>(f: F, x: i64) -> i64 {{ f(x) * 2 + f(x + 1) }}\nfn {am}<F: FnMut(i64) -> i64>(mut f: F, x: i64) -> i64 {{ let a = f(x); f(a) + sz(&f) }}\nfn {ao}<F: FnOnce(i64) -> i64>(f: F, x: i64) -> i64 {{ f(x) }}\nstruct Q {{ a: i64, b: B, c: (u8, i64) }}\nfn mk(k: i64) -> impl Fn(i64) -> i64 {{ move |x| x * 3 - k }}")
    for _ in range(g.n(3, 6)):
        k, j = g.n(1, 9), g.n(1, 9)
        h = g.pick(ap, am, ao)
        out.append(g.pick(
            f"{{ let n = {k}i64; p({h}(|x| x + n, {j})); p({h}(move |x| x * n, {j})); p(n); }}",
            f"{{ let mut n = {k}i64; p({g.pick(am, ao)}(|x| {{ n += x; n * 2 }}, {j})); p(n); }}",
            f"{{ let mut n = {k}i64; let mut f = move |x: i64| {{ n += x; n }}; p(f(1)); p(f({j})); p(n); }}",
            f"{{ let b = B({k}); p({ao}(move |x| {{ let c = b; c.0 + x }}, {j})); p({j}); }}",
            f"{{ let b = B({k}); let f = |x: i64| b.0 + x; p(f(1)); p({ap}(f, 2)); p({j}); }}",  # not &f: <&F as Fn>::call is no body of the pack
            f"{{ let mut q = Q {{ a: {k}, b: B({j}), c: (3, 4) }}; let r = &q.a; let mut f = |x: i64| {{ q.c.1 += x; q.c.1 }}; f(1); p(f({j})); p(*r); p(q.c.1); let f = move || q.b.0 + q.c.0 as i64; p(f()); p({k}); }}",
            f"{{ let f = mk({k}); p(f({j})); p(sz(&f)); let d: &dyn Fn(i64) -> i64 = &f; p(d({k})); p(d(1)); }}",
            f"{{ let a = [{k}i64, {j}, 7]; let f = |i: usize| a[i % 3]; p(f(0) * 10 + f({g.n(1, 9)})); let g = |f: &dyn Fn(usize) -> i64| f(1) + f(2); p(g(&f)); p(g(&|i| i as i64 * {k})); }}",
            f"{{ let o = |x: i64| move |y: i64| x * 10 + y; p(o({k})({j})); let f = o({j}); p(f(1) + f(2)); }}",
            f"{{ let b = ({k}i64, {j}u8); let c = {g.pick('', 'move ')}|x: i64| x * b.0 + b.1 as i64; p({ao}(c, {k})); p({g.pick(ap, am, ao)}(c, {j})); }}",
            f"{{ let mut n = {k}i64; let c = |x: i64| {{ n += x; n * 2 }}; p({g.pick(am, ao)}(c, {j})); p(n); }}",
            f"{{ let b = B({k}); let c = |x: i64| b.0 * x; p({ao}(c, {j})); p({j}); p(b.0); }}",
            f"{{ let b = B({k}); let c = move |x: i64| b.0 * x; p({ao}(c, {j})); p({j}); }}",
            f"{{ let mut v = [0i64; 3]; let mut i = 0; let mut put = |x: i64| {{ v[i] = x; i += 1; }}; put({k}); put({j}); p(v[0] * 10 + v[1]); p(i as i64); }}",
            f"{{ let t: [fn(i64) -> i64; 2] = [|x| x + {k}, |x| x * {j}]; p(t[0](t[1]({k}))); p(t[bb(1)](2)); }}"))
    return out


def f_flow2(g):
    """Labelled breaks with values, let-else, let chains, loops with continue, early returns, blocks as values; the drops on each way out."""
    out = []
    for _ in range(g.n(2, 4)):
        f, a, b, c = g.fresh("fl"), g.n(2, 9), g.n(1, 9), g.n(1, 6)
        d = lambda: f"let _d{g.fresh('')} = B({g.n(10, 99)});" if g.p(0.4) else ""
        g.items.append(f"fn {f}(n: i64) -> i64 {{ " + g.pick(
            f"let mut i = 0; let r = 'o: loop {{ {d()} i += 1; let mut j = 0; loop {{ {d()} j += 1; if i * j > n {{ break 'o i * 100 + j; }} if j == {a} {{ continue 'o; }} if (i + j) % {b + 1} == 0 {{ continue; }} if i > 20 {{ break; }} }} }}; r + i",
            f"let r = 'b: {{ {d()} if n % {a} == 0 {{ break 'b n / {a}; }} {d()} if n < {b} {{ break 'b -n; }} n * 2 }}; r * 10 + {c}",
            f"let o = if n % {a} < {b} {{ Some(n + {c}) }} else {{ None }}; let Some(x) = o else {{ {d()} return -{a}; }}; {d()} x * 3",
            f"let o = Some((n, Some(n - {b}))); if let Some((x, Some(y))) = o && y > {c} && let z = x + y && z % {a} != 0 {{ {d()} z }} else if n > {a} {{ {b} }} else {{ {d()} {c} }}",
            f"let mut s = 0; let mut i = n; while let Some(x) = (if i > 0 {{ Some(i) }} else {{ None }}) {{ {d()} i -= {c}; if x % {a} == 1 {{ continue; }} s += x; if s > {a * 10} {{ return s; }} }} s - i",
            f"let mut t = 0; 'a: while t < 50 {{ {d()} t += {a}; let k = match t % {b + 2} {{ 0 => break 'a, 1 | 2 => continue 'a, x if x > n => {{ return x * 7; }} x => x }}; t += k; }} t",
            f"let x: i64 = {{ {d()} let y = n + {a}; ({{ {d()} y * {b} }}) - y }}; let z = loop {{ break if x > {c} {{ x }} else {{ return x }}; }}; z + (loop {{ {d()} break 1; }})",
        ) + " }")
        for _ in range(g.n(2, 3)):
            out.append(f"p({f}({g.n(-3, 25)}));")
    return out


def ints(g, lo, hi, a=1, b=7, t=""):
    return ", ".join(f"{g.n(lo, hi)}{t}" for _ in range(g.n(a, b)))


def f_coll(g):
    """VecDeque, BTreeMap, BTreeSet, HashMap and HashSet (sorted), BinaryHeap, Vec's own."""
    out = []
    for _ in range(g.n(2, 4)):
        c = g.n(0, 6)
        k = lambda: g.n(-2, 12)
        s = []
        if c == 0:
            s = [f"let mut d: std::collections::VecDeque<i32> = [{ints(g, -9, 9)}].into_iter().collect();"]
            for _ in range(g.n(2, 6)):
                s.append(g.pick(f"d.push_front({k()});", f"d.push_back({k()});", "println!(\"{:?}\", d.pop_front());", "println!(\"{:?}\", d.pop_back());", f"d.rotate_left({g.n(0, 1)});", f"d.truncate({g.n(1, 5)});", f"d.extend([{ints(g, 0, 9)}]);", f"println!(\"{{:?}} {{:?}}\", d.get({g.n(0, 5)}), d.iter().rev().take(2).collect::<Vec<_>>());", f"d.make_contiguous().sort();", f"d.retain(|x| x % {g.n(2, 3)} != 0);", f"println!(\"{{}}\", d[{g.n(0, 6)}]);", f"println!(\"{{:?}}\", d.iter().position(|x| *x == {k()}));"))
            s.append("println!(\"{d:?} {}\", d.len());")
        elif c == 1:
            s = [f"let mut m: std::collections::BTreeMap<i32, String> = [{ints(g, -5, 9)}].into_iter().map(|k| (k, format!(\"v{{k}}\"))).collect();"]
            for _ in range(g.n(2, 6)):
                s.append(g.pick(f"println!(\"{{:?}}\", m.insert({k()}, \"n\".to_string()));", f"println!(\"{{:?}}\", m.remove(&{k()}));", f"m.entry({k()}).or_default().push('e');", f"m.entry({k()}).and_modify(|s| s.push('!')).or_insert_with(|| \"new\".into());", f"println!(\"{{:?}}\", m.range({g.n(-5, 2)}..{g.n(2, 9)}).map(|(k, v)| (*k, v.len())).collect::<Vec<_>>());", f"let r = m.split_off(&{k()}); println!(\"{{r:?}}\");", "println!(\"{:?} {:?}\", m.first_key_value(), m.last_key_value());", "println!(\"{:?}\", m.pop_first());", f"m.retain(|k, _| k % 2 == {g.n(0, 1)});", f"if let Some(v) = m.get_mut(&{k()}) {{ v.clear(); }}", f"println!(\"{{}}\", m[&{k()}]);"))
            s.append(f"println!(\"{{m:{g.pick('?', '#?')}}} {{}}\", m.values().map(|s| s.len()).sum::<usize>());")
        elif c == 2:
            s = [f"let mut m: std::collections::HashMap<{g.pick('i32', 'u8', 'i64')}, i32> = Default::default(); for (i, k) in [{ints(g, 0, 6, 2, 9)}].into_iter().enumerate() {{ *m.entry(k).or_insert({g.n(0, 3)}) += i as i32; }}",
                 f"println!(\"{{:?}} {{:?}}\", m.get(&{g.n(0, 6)}), m.contains_key(&{g.n(0, 6)}));", f"println!(\"{{:?}}\", m.remove(&{g.n(0, 6)}));", "let mut v: Vec<_> = m.into_iter().collect(); v.sort(); println!(\"{v:?}\");"]
        elif c == 3:
            s = [f"let a: std::collections::BTreeSet<i32> = [{ints(g, 0, 9)}].into(); let b: std::collections::BTreeSet<i32> = [{ints(g, 0, 9)}].into();"]
            s += [f"println!(\"{{:?}}\", {g.pick('&a | &b', '&a & &b', '&a - &b', '&a ^ &b', 'a.is_subset(&b)', 'a.range(3..).next()', 'a.iter().rev().zip(&b).collect::<Vec<_>>()', 'a.cmp(&b)')});" for _ in range(3)]
        elif c == 4:
            s = [f"let a: std::collections::HashSet<String> = [{ints(g, 0, 9)}].iter().map(|x| x.to_string()).collect(); let b: std::collections::HashSet<String> = [{ints(g, 0, 9)}].iter().map(|x| x.to_string()).collect();",
                 f"let mut v: Vec<_> = a.{g.pick('union', 'intersection', 'difference', 'symmetric_difference')}(&b).cloned().collect(); v.sort_unstable(); println!(\"{{v:?}} {{}} {{}}\", a.len(), a.contains(\"{g.n(0, 9)}\"));"]
        elif c == 5:
            s = [f"let mut h: std::collections::BinaryHeap<{g.pick('i32', 'std::cmp::Reverse<i32>')}> = std::collections::BinaryHeap::new(); for x in [{ints(g, -9, 9, 2, 8)}] {{ h.push(x.into2()); }}", "print!(\"{:?} \", h.peek()); while let Some(x) = h.pop() { print!(\"{x:?} \"); } println!();"]
            g.items.append("trait Into2<T> { fn into2(self) -> T; } impl Into2<i32> for i32 { fn into2(self) -> i32 { self } } impl Into2<std::cmp::Reverse<i32>> for i32 { fn into2(self) -> std::cmp::Reverse<i32> { std::cmp::Reverse(self) } }" if not any("Into2" in i for i in g.items) else "")
        else:
            s = [f"let mut v: Vec<i32> = vec![{ints(g, -9, 20, 2, 9)}];"]
            for _ in range(g.n(2, 5)):
                s.append(g.pick(f"v.insert({g.n(0, 4)}, {k()});", f"println!(\"{{}}\", v.remove({g.n(0, 4)}));", f"println!(\"{{}}\", v.swap_remove({g.n(0, 3)}));", f"println!(\"{{:?}}\", v.drain({g.n(0, 1)}..{g.n(1, 3)}).collect::<Vec<_>>());", f"println!(\"{{:?}}\", v.splice({g.n(0, 1)}..{g.n(1, 2)}, [7, 8, 9]).collect::<Vec<_>>());", f"let t = v.split_off({g.n(0, 3)}); println!(\"{{t:?}}\");", f"v.dedup_by_key(|x| *x / {g.n(2, 6)});", f"v.resize({g.n(0, 9)}, {k()});", f"v.extend_from_within({g.n(0, 1)}..);", f"v.sort_by_key(|x| (x.rem_euclid({g.n(2, 5)}), std::cmp::Reverse(*x)));", f"v.retain_mut(|x| {{ *x += 1; *x % {g.n(2, 4)} != 0 }});", f"println!(\"{{:?}}\", v.iter().copied().reduce(|a, b| a * {g.n(2, 3)} - b));"))
            s.append("println!(\"{v:?}\");")
        out.append("q(|| { " + " ".join(s) + " });")
    return out


def f_rc(g):
    """Rc, Weak, RefCell, Cell, Box<dyn Trait>, Cow."""
    g.items.append("struct N { v: i32, kids: RefCell<Vec<Rc<N>>>, up: RefCell<Weak<N>> } impl Drop for N { fn drop(&mut self) { println!(\"~N{}\", self.v); } }\nuse std::{rc::{Rc, Weak}, cell::{Cell, RefCell}, borrow::Cow};")
    g.items.append("trait Sh { fn a(&self) -> i64; fn b(&mut self, k: i64) { println!(\"b{k}\"); } fn nm(&self) -> String { format!(\"d{}\", self.a()) } } struct Q(i64); struct R { w: i64, h: i64 } impl Sh for Q { fn a(&self) -> i64 { self.0 * self.0 } fn nm(&self) -> String { \"q\".into() } } impl Sh for R { fn a(&self) -> i64 { self.w * self.h } fn b(&mut self, k: i64) { self.w += k; } } impl Drop for Q { fn drop(&mut self) { println!(\"~Q{}\", self.0); } } fn cow(s: &str) -> Cow<'_, str> { if s.contains('a') { Cow::Owned(s.replace('a', \"b\")) } else { Cow::Borrowed(s) } }")
    out = []
    for _ in range(g.n(2, 4)):
        c = g.n(0, 5)
        if c == 0:
            s = [f"let p = Rc::new(N {{ v: {g.n(0, 9)}, kids: RefCell::new(vec![]), up: RefCell::new(Weak::new()) }});", f"for i in 0..{g.n(1, 3)} {{ let k = Rc::new(N {{ v: 10 + i, kids: RefCell::default(), up: RefCell::new(Rc::downgrade(&p)) }}); p.kids.borrow_mut().push(k{g.pick('.clone()', '')}); }}",
                 "println!(\"{} {} {:?}\", Rc::strong_count(&p), Rc::weak_count(&p), p.kids.borrow().iter().map(|k| k.v + k.up.borrow().upgrade().map_or(0, |u| u.v)).collect::<Vec<_>>());", g.pick("let w = Rc::downgrade(&p); drop(p); println!(\"{}\", w.upgrade().is_none());", "p.kids.borrow_mut().pop();", f"let k = p.kids.borrow().get({g.n(0, 2)}).cloned(); drop(p); if let Some(k) = k {{ println!(\"k{{}} {{}}\", k.v, k.up.borrow().upgrade().is_some()); }}")]
        elif c == 1:
            s = [f"let r = RefCell::new(vec![{ints(g, 0, 9)}]);", "let a = r.borrow();", g.pick("println!(\"{}\", r.try_borrow_mut().is_err());", "r.borrow_mut().push(1);", "drop(a); r.borrow_mut().push(5);", "let b = r.borrow(); println!(\"{}\", a.len() + b.len());"), "println!(\"{:?}\", r);"]
        elif c == 2:
            s = [f"let mut v: Vec<Box<dyn Sh>> = vec![{', '.join(g.pick(f'Box::new(Q({g.n(-5, 9)}))', f'Box::new(R {{ w: {g.n(1, 9)}, h: {g.n(1, 9)} }})') for _ in range(g.n(2, 4)))}];", f"for (i, x) in v.iter_mut().enumerate() {{ x.b(i as i64 * {g.n(1, 3)}); }}", g.pick("v.sort_by_key(|x| x.a());", "v.reverse();", "v.remove(0);", "v.retain(|x| x.a() % 2 == 0);"), "println!(\"{}\", v.iter().map(|x| x.nm()).collect::<Vec<_>>().join(\",\"));"]
        elif c == 3:
            s = [f"let c = Rc::new(Cell::new({g.n(0, 9)})); let d = c.clone(); let f = move |x: i32| {{ d.set(d.get() * 2 + x); d.get() }};", f"println!(\"{{}} {{}} {{}}\", f({g.n(0, 5)}), c.replace({g.n(0, 9)}), f(1)); println!(\"{{}} {{:?}}\", Rc::strong_count(&c), c.take());"]
        elif c == 4:
            s = [f"let mut a = Rc::new(vec![{ints(g, 0, 9)}]); let b = {g.pick('a.clone()', 'Rc::new(vec![1])')}; Rc::make_mut(&mut a).push({g.n(0, 9)}); println!(\"{{a:?}} {{b:?}} {{}}\", Rc::ptr_eq(&a, &b)); println!(\"{{:?}}\", Rc::try_unwrap(b).map(|v| v.len()));"]
        else:
            s = [f"for w in [{', '.join(g.r.choice(STRS) for _ in range(3))}] {{ let c = cow(w); println!(\"{{}} {{c}} {{}}\", matches!(c, Cow::Borrowed(_)), c.clone().into_owned() + \"!\"); }}"]
        out.append("q(|| { " + " ".join(s) + " });")
    return out


def f_text(g):
    """char and str: classification, case, numbers, splits, lines, bytes, escapes, comparisons."""
    S = ['"a1 b22  c"', '"Grüße, Jürgen"', '"x=1;y=;=z"', '"line\\nTwo\\r\\n\\nend"', '"ŉǅßİ"', '"  pad\\t"', '""', '"日本語text"', '"-42"', '"0x1F"', '"a\\u{301}e"', '"tEsT"']
    out = []
    for _ in range(g.n(3, 6)):
        s = g.r.choice(S)
        e = g.pick("s.split_whitespace().map(|w| w.len()).collect::<Vec<_>>()", "s.char_indices().filter(|(_, c)| !c.is_ascii()).collect::<Vec<_>>()", "s.lines().collect::<Vec<_>>()", f"s.split({g.pick(chr(39) + ';' + chr(39), chr(34) + '=' + chr(34), '[' + chr(39) + ' ' + chr(39) + ', ' + chr(39) + ',' + chr(39) + ']', '|c: char| c.is_ascii_digit()')}).collect::<Vec<_>>()", f"s.splitn({g.n(1, 3)}, ' ').collect::<Vec<_>>()", "s.rsplit(' ').collect::<Vec<_>>()", "s.rsplit_once('=')", "s.split_terminator(';').collect::<Vec<_>>()", "s.split_inclusive(' ').collect::<Vec<_>>()", "s.to_uppercase()", "s.to_lowercase()", "s.to_ascii_uppercase()", "s.chars().map(|c| c.len_utf8() * 10 + c.len_utf16()).collect::<Vec<_>>()", "s.trim()", "s.trim_end_matches(char::is_alphabetic)", "s.matches(char::is_alphanumeric).count()", "s.match_indices('e').collect::<Vec<_>>()", "s.rfind(char::is_whitespace)", "s.escape_debug().to_string()", "s.escape_unicode().take(12).collect::<String>()", "s.parse::<i32>()", "s.trim().parse::<f64>().map_err(|e| e.to_string())", "s.bytes().fold(0u32, |a, b| a.wrapping_mul(31).wrapping_add(b as u32))", "s.eq_ignore_ascii_case(\"TEST\")", "s.chars().filter_map(|c| c.to_digit(16)).sum::<u32>()", "s.chars().flat_map(char::to_uppercase).rev().collect::<String>()", "s.is_char_boundary(2)", "s.char_indices().map(|(i, _)| i).nth(3)", "String::from_utf8_lossy(&s.as_bytes()[..s.len().min(3)])", "std::str::from_utf8(&s.as_bytes()[..s.len().min(4)]).map_err(|e| e.valid_up_to())", "s.encode_utf16().count()", "s.chars().max()", "s.cmp(\"b\")", "s.chars().all(|c| c.is_ascii_graphic())")
        out.append(f"q(|| {{ let s = bb({s}); println!(\"{{:?}}\", {e}); }});")
    for _ in range(g.n(1, 3)):
        c = g.pick("'a'", "'Z'", "'ß'", "'9'", "'٣'", "'\\t'", "'\\u{1F600}'", "'_'", "'ǆ'")
        e = g.pick("c.is_alphanumeric()", "c.to_digit(10)", "c.to_digit(36)", "c.to_uppercase().collect::<String>()", "c.is_numeric()", "(c as u32, c as u8)", "char::from_u32(c as u32 ^ 0xD800)", f"char::from_digit({g.n(0, 20)}, {g.pick(10, 16, 36)})", "(c..='~').count()", "c.escape_default().to_string()", "c.is_lowercase()", "char::from(c as u8).is_ascii_punctuation()", "c.to_ascii_lowercase()", "u8::try_from(c)", "c.encode_utf8(&mut [0; 4]).len()")
        out.append(f"q(|| {{ let c = bb({c}); println!(\"{{:?}}\", {e}); }});")
    if g.p(0.5):
        out.append(f"{{ let mut s = String::with_capacity(9); for (i, w) in [{', '.join(g.r.choice(STRS) for _ in range(4))}].iter().enumerate() {{ if i > 0 {{ s += \", \"; }} s.push_str(w); }} s.retain(|c| c != '{g.pick('a', 'z', ' ')}'); println!(\"{{s}} {{}}\", s.len()); use std::fmt::Write; let _ = write!(s, \"{{:>{g.n(1, 7)}}}\", {g.n(0, 9999)}); println!(\"{{s:?}}\"); }}")
    return out


def f_opt(g):
    """Option's and Result's combinators and `?`."""
    g.items.append("#[derive(Debug, PartialEq)] enum Er { P(std::num::ParseIntError), Neg(i32), S(&'static str) } impl From<std::num::ParseIntError> for Er { fn from(e: std::num::ParseIntError) -> Er { println!(\"from\"); Er::P(e) } } impl From<&'static str> for Er { fn from(e: &'static str) -> Er { Er::S(e) } } struct Dd(&'static str); impl Drop for Dd { fn drop(&mut self) { println!(\"~{}\", self.0); } }\nimpl std::fmt::Display for Er { fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result { match self { Er::P(e) => write!(f, \"P:{e}\"), Er::Neg(n) => write!(f, \"neg {n:+}\"), Er::S(s) => f.pad(s) } } } impl std::error::Error for Er {}")
    g.items.append(f"fn pz(s: &str) -> Result<i32, Er> {{ let _a = Dd(\"a\"); let n: i32 = s.trim().parse()?; let _b = Dd(\"b\"); if n < {g.n(0, 3)} {{ return Err(Er::Neg(n)); }} let _ = Dd(\"tmp\"); if n == {g.n(3, 9)} {{ Err(\"magic\")? }} Ok(n * 2) }} fn op(v: &[i32]) -> Option<i32> {{ let _d = Dd(\"o\"); let a = v.first()?; let b = v.get(*a as usize)?; Some(a + b) }} fn bx(s: &str) -> Result<i32, Box<dyn std::error::Error>> {{ let v = pz(s)?; if v > {g.n(6, 14)} {{ Err(format!(\"big {{v}}\"))? }} Ok(v + s.parse::<i32>()?) }}")
    out = []
    o = lambda: g.pick("None::<i32>", f"Some({g.n(-3, 9)})", f"Some({g.n(-3, 9)})")
    rs = lambda: g.pick(f"Err(Er::Neg({g.n(-9, 0)}))", f"Ok({g.n(-3, 9)})", f"Ok({g.n(-3, 9)})")
    for _ in range(g.n(2, 4)):
        e = g.pick(".map(|x| x * 2)", ".and_then(|x| (x > 2).then_some(x))", ".filter(|x| x % 2 == 0)", f".or({o()})", f".or_else(|| {{ println!(\"else\"); {o()} }})", f".xor({o()})", f".zip({o()})", ".ok_or(Er::S(\"none\"))", f".unwrap_or({g.n(0, 9)})", ".unwrap_or_default()", ".map_or(-1, |x| x + 1)", ".is_some_and(|x| x > 3)", ".unwrap()", ".expect(\"wanted\")", ".into_iter().chain([1]).collect::<Vec<_>>()", ".map(|x| x as u8).and(Some('c'))", ".is_none_or(|x| x < 5)")
        out.append(f"q(|| {{ let a: Option<i32> = bb({o()}); println!(\"{{:?}}\", a{e}); }});")
    for _ in range(g.n(2, 4)):
        e = g.pick(".map(|x| x * 2)", ".map_err(|e| format!(\"<{e}>\"))", ".and_then(|x| if x > 3 { Ok(x) } else { Err(Er::S(\"small\")) })", ".ok()", ".err()", ".unwrap_or_else(|e| { println!(\"{e}\"); 0 })", ".unwrap()", ".unwrap_err()", ".is_ok_and(|x| x > 1)", ".iter().sum::<i32>()", ".or_else(|e| match e { Er::Neg(n) => Ok(-n), e => Err(e) })", ".expect(\"no\")", ".map_or_else(|e| e.to_string(), |x| x.to_string())")
        out.append(f"q(|| {{ let a: Result<i32, Er> = bb({rs()}); println!(\"{{:?}}\", a{e}); }});")
    ss = ", ".join('"' + g.pick(str(g.n(-3, 9)), str(g.n(-3, 9)), "x", " 7 ", "", "99999999999") + '"' for _ in range(3))
    out.append(f"for s in [{ss}] {{ println!(\"{{:?}}\", {g.pick('pz(s)', 'bx(s).map_err(|e| e.to_string())')}); }}")
    out.append(f"println!(\"{{:?}} {{:?}}\", op(&[{ints(g, 0, 4, 1, 4)}]), op(&[]));")
    out.append(f"println!(\"{{:?}} {{:?}}\", [{ss}].iter().map(|s| s.parse::<i32>()).collect::<Result<Vec<_>, _>>(), [{o()}, {o()}, None::<i32>, {o()}].into_iter().{g.pick('collect::<Option<Vec<_>>>()', 'flatten().collect::<Vec<_>>()', 'map(|x| x.ok_or(2)).sum::<Result<i32, i32>>()')});")
    out.append(f"{{ let mut a: Option<i32> = {o()}; {g.pick('println!(\"{:?}\", a.take());', 'println!(\"{:?}\", a.replace(4));', '*a.get_or_insert(3) += 1;', 'a.insert(8);', 'if let Some(x) = a.as_mut() { *x = -*x; }')} println!(\"{{a:?}} {{:?}}\", a.as_ref().map(|x| *x + 1).transpose2()); }}".replace(".transpose2()", ""))
    return out


def f_nums(g):
    """Integers' and floats' methods the family int leaves out: bytes, logs, roots, conversions, next_multiple_of, carrying pairs, rounding."""
    out = []
    for _ in range(g.n(4, 8)):
        t = g.r.choice(INTS)
        a, b = f"bb({g.lit(t)})", f"bb({g.lit(t)})"
        if g.p(0.65):
            t2 = g.r.choice(INTS)
            L = [f"{a}.to_{g.pick('be', 'le')}_bytes()", f"{t}::from_{g.pick('be', 'le')}_bytes({a}.to_be_bytes())", f"{a}.checked_ilog2()", f"{a}.checked_ilog10()", f"{a}.checked_ilog({b})", f"{t2}::try_from({a})", f"{t2}::try_from({a}).map_err(|e| e.to_string())", f"{a}.checked_neg()", f"{a}.overflowing_{g.pick('shl', 'shr')}({g.n(0, 200)})", f"{a}.checked_pow({g.n(0, 9)})", f"{a}.overflowing_pow({g.n(0, 9)})", f"{a}.isqrt()", f"{a}.ilog2()", f"{a}.clamp({', '.join(sorted_lits(g, t))})", f"{a}.cmp(&{b})", f"{a} as f64", f"{a} as f32", f"{t}::from_str_radix(\"{g.pick('7f', '-80', '101', 'zz', '')}\", {g.pick(2, 10, 16, 36)})", f"{a}.leading_zeros()", f"{a} as u8 as char", f"{a}.checked_div({b})", f"{a}.div_euclid({b})", f"{a}.unbounded_shl({g.n(0, 200)})"]
            if signed(t):
                L += [f"{a}.unsigned_abs()", f"{a}.checked_abs()", f"{a}.overflowing_abs()", f"{a}.is_negative()", f"{a}.checked_isqrt()", f"{a}.saturating_neg()", f"{a}.checked_add_unsigned(bb({g.lit('u' + t[1:])}))", f"{a}.cast_unsigned()"]
            else:
                L += [f"{a}.next_power_of_two()", f"{a}.checked_next_power_of_two()", f"{a}.next_multiple_of({b})", f"{a}.div_ceil({b})", f"{a}.checked_add_signed(bb({g.lit('i' + t[1:])}))", f"{a}.is_multiple_of({b})", f"{a}.checked_signed_diff({b})", f"{a}.cast_signed()"]
            e = g.r.choice(L)
        else:
            t = g.r.choice(FLOATS)
            a, b = f"bb({g.flit(t)})", f"bb({g.flit(t)})"
            e = g.pick(f"{a}.floor()", f"{a}.ceil()", f"{a}.round()", f"{a}.round_ties_even()", f"{a}.trunc()", f"{a}.fract()", f"{a}.abs()", f"{a}.signum()", f"{a}.copysign({b})", f"{a}.sqrt()", f"{a}.mul_add({b}, 1.5)", f"{a}.rem_euclid({b})", f"{a}.div_euclid({b})", f"{a} % {b}", f"{a}.max({b})", f"{a}.min({b})", f"{a}.total_cmp(&{b})", f"{a}.partial_cmp(&{b})", f"{a} as {'f32' if t == 'f64' else 'f64'}", f"{a}.to_bits() >> 3", f"{a}.to_be_bytes().len()", f"{a}.powi({g.n(0, 3)})", f"{a}.recip()", f"{a}.clamp(-1.0, 2.5)", f"{a}.is_sign_negative()", f"{a}.next_up()", f"{a}.midpoint({b})", f"{a}.to_degrees()")
            e = f"(|x| if format!(\"{{x:?}}\").contains(\"NaN\") {{ \"nan\".to_string() }} else {{ format!(\"{{x:?}}\") }})({e})"
        out.append(f"q(|| println!(\"{{:?}}\", {e}));")
    return out


def sorted_lits(g, t):
    a, b = sorted((g.value(t), g.value(t)))
    return [g.lit(t, a), g.lit(t, b)]


def f_order(g):
    """Drop order: temporaries, tuples, struct fields, arms, tail expressions, early exits, loops, replaced and moved values, unwinding."""
    g.items.append("struct L(&'static str, i32); impl Drop for L { fn drop(&mut self) { println!(\"~{}{}\", self.0, self.1); } } impl L { fn v(&self) -> i32 { self.1 } fn r(&self) -> &L { self } fn t(self) -> i32 { self.1 } } fn mk(s: &'static str, i: i32) -> L { println!(\"+{s}{i}\"); L(s, i) } struct P2 { b: L, a: L, c: Option<Box<L>> } impl std::ops::Add for L { type Output = L; fn add(self, o: L) -> L { mk(\"s\", self.1 + o.1) } }")
    out = []
    m = lambda s=None: f"mk(\"{s or g.pick('a', 'b', 'c', 'd')}\", {g.n(0, 9)})"
    for _ in range(g.n(3, 6)):
        s = g.pick(
            f"let x = {m()}; let _ = {m()}; let _y = {m()}; let x = {m()}; println!(\"{{}}\", x.v());",
            f"match {m()}.r().v() {{ {g.n(0, 4)} => println!(\"lo\"), n if {m()}.v() > n => println!(\"g\"), _ => println!(\"hi\") }}",
            f"let P2 {{ a, .. }} = (P2 {{ a: {m('a')}, b: {m('b')}, c: Some(Box::new({m('c')})) }}); println!(\"{{}}\", a.v());",
            f"let mut p = P2 {{ b: {m('b')}, a: {m('a')}, c: None }}; p.c = Some(Box::new({m('c')})); p.b = {m('n')}; drop(p.a); println!(\"end\");",
            f"let t = ({m()}, {m()}, {m()}); let (_, y, _) = t; println!(\"{{}}\", y.v());",
            f"let z = {{ let a = {m('a')}; {m('t')}.v() + a.v() }}; println!(\"{{z}}\");",
            f"for i in 0..{g.n(2, 4)} {{ let _g = mk(\"l\", i); if i == {g.n(0, 2)} {{ {g.pick('continue', 'break')}; }} println!(\"i{{i}}\"); }}",
            f"let mut v = vec![{m()}, {m()}, {m()}]; let o = std::mem::replace(&mut v[{g.n(0, 2)}], {m('r')}); v.{g.pick('truncate(1)', 'pop()', 'remove(0)', 'clear()', 'swap(0, 2)')}; println!(\"{{}} {{}}\", v.len(), o.v());",
            f"if let L(_, {g.n(0, 9)}..) = {m()} {{ println!(\"yes\"); }} else {{ println!(\"no\"); }}",
            f"let f = {{ let c = {m('c')}; move |k: i32| c.v() + k }}; println!(\"{{}}\", f(1)); let g = f; println!(\"{{}}\", g(2));",
            f"let c = {m('c')}; let f = move || c.t(); println!(\"{{}}\", f());",
            f"let x = {m()} + {m()} + {m()}; println!(\"{{}}\", x.v());",
            f"let a = [{m()}, {m()}]; let _z = {m('z')}; if a[0].v() > {g.n(0, 9)} {{ panic!(\"out\"); }} println!(\"in\");",
            f"let r; {{ let t = {m('t')}; r = if t.v() % 2 == 0 {{ Some(t) }} else {{ None }}; }} println!(\"{{}}\", r.is_some());",
            f"let _a = {m('a')}; let v: Vec<L> = (0..4).map(|i| if i == {g.n(1, 6)} {{ panic!(\"mid\") }} else {{ mk(\"m\", i) }}).collect(); println!(\"{{}}\", v.len());",
            f"let Some(x) = Some({m('x')}).filter(|l| l.v() > {g.n(0, 9)}) else {{ println!(\"else\"); return; }}; let _w = {m('w')}; println!(\"{{}}\", x.v());",
            f"let x = 'o: {{ let _i = {m('i')}; if bb({g.n(0, 1)}) == 0 {{ break 'o {m('k')}; }} {m('j')} }}; println!(\"{{}}\", x.v());",
            f"let b: Box<dyn Fn() -> i32> = {{ let l = {m('l')}; Box::new(move || l.v()) }}; println!(\"{{}}\", b()); drop(b); println!(\"after\");",
            f"let mut o = Some({m('o')}); while let Some(l) = o.take() {{ if l.v() > {g.n(1, 6)} {{ o = Some(mk(\"w\", l.v() - 3)); }} }} println!(\"done\");",
            f"let x; let y = {m('y')}; x = {m('x')}; let w = (&x, &y); println!(\"{{}}\", w.0.v() + w.1.v());",
            f"println!(\"{{}} {{}}\", {m()}.v(), {{ let t = {m()}; t.v() }}); let s: &L = &{m('e')}; println!(\"{{}}\", s.v());")
        out.append("q(|| { " + s + " });")
    return out


# ---- rust-front-diff-3-1223's families (by --families alone, so that the older seeds keep their programs)
def f_calls(g):
    """A call through any stack of references, boxes, counted pointers and types that deref."""
    g.items.append("use std::{ops::Deref, rc::Rc, sync::Arc, mem::ManuallyDrop}; struct Dr<T>(T); impl<T> Deref for Dr<T> { type Target = T; fn deref(&self) -> &T { &self.0 } }\n"
                   "fn g1(x: i32) -> i32 { x * 2 + 1 } fn g2(x: i32) -> i32 { x - 5 } unsafe fn g3(x: i32) -> i32 { x ^ 9 } extern \"C\" fn g4(x: i32) -> i32 { x + 40 } fn ge<T: Into<i64>>(x: T) -> i64 { x.into() * 3 }")
    out = []
    for _ in range(g.n(3, 6)):
        k = g.pick("ptr", "ptr", "unsafe", "c", "dyn", "dyn", "param", "closure", "item", "mut", "once")
        f, x = g.fresh("f"), g.n(-9, 99)
        cap = g.n(1, 9)
        clo = f"|x: i32| x * {cap} - 1"
        ty, v = {"ptr": ("fn(i32) -> i32", g.pick("g1", "g2", clo)), "unsafe": ("unsafe fn(i32) -> i32", g.pick("g3", "g1")), "c": ('extern "C" fn(i32) -> i32', "g4"),
                 "dyn": ("dyn Fn(i32) -> i32", None), "mut": ("dyn FnMut(i32) -> i32", None), "once": ("dyn FnOnce(i32) -> i32", None), "param": ("F", None), "closure": ("_", None), "item": ("_", None)}[k]
        call = f"{f}({x})"
        ws = ["&{}", "Box<{}>", "Rc<{}>", "Arc<{}>", "Dr<{}>", "ManuallyDrop<{}>"]
        mk = ["&{}", "Box::new({})", "Rc::new({})", "Arc::new({})", "Dr({})", "ManuallyDrop::new({})"]
        if k == "once":
            out.append(f"let {f}: Box<dyn FnOnce(i32) -> i32> = {g.pick('Box::new(g1)', f'{{ let s = String::from(chr({cap})); Box::new(move |x| x + s.len() as i32) }}').replace(f'chr({cap})', chr(34) + 'z' * cap + chr(34))}; println!(\"{{}}\", {call});")
            continue
        if k == "mut":
            w = "".join(g.pick("&mut ", "Box ") for _ in range(g.n(0, 2)))
            t1, e1 = "Box<dyn FnMut(i32) -> i32>", f"(Box::new(|x| {{ {f}n += x; {f}n }}) as Box<dyn FnMut(i32) -> i32>)"
            for a in w.split():
                t1, e1 = (f"&mut {t1}", f"&mut ({e1} as {t1})") if a == "&mut" else (f"Box<{t1}>", f"Box::new({e1} as {t1})")
            out.append(f"let mut {f}n = {cap}; match {e1} {{ mut {f} => {{ {call}; println!(\"{{}}\", {call}); }} }} println!(\"{{}}\", {f}n);")
            continue
        val = {"ptr": f"({v}) as fn(i32) -> i32", "unsafe": f"({v}) as unsafe fn(i32) -> i32", "c": 'g4 as extern "C" fn(i32) -> i32', "param": g.pick("g1", f"move |x: i32| x + {cap}"), "closure": f"move |x: i32| x + {f}k", "item": g.pick("g1", "ge::<i32>", "i32::wrapping_abs", "i64::from" )}.get(k)
        n = g.n(1, 4) if k != "param" else g.n(0, 3)
        for i in range(n):
            j = g.n(0, 5)
            if k == "dyn" and i == 0:
                j = g.n(0, 3)
                val = f"({mk[j].format(g.pick('g1', 'g2', clo))} as {ws[j].format(ty)})" if j else f"(&{g.pick('g1', 'g2')} as &dyn Fn(i32) -> i32)"
            else:
                val = mk[j].format(f"({val})" if i == 0 and j == 0 else val)
            ty = ws[j].format(ty)
        if k in ("closure", "item"):
            pre = f"let {f}k = {cap}; " if k == "closure" else ""
            out.append(f"{pre}match {val} {{ {f} => {{ println!(\"{{}}\", {call}); println!(\"{{}}\", {g.pick('', '(&', '(&&')}{f}{{}}({x}));".replace("(&&" + f + "{}", f"(&&{f})").replace("(&" + f + "{}", f"(&{f})").replace(f + "{}", f) + " } }")
        elif k == "param":
            h = g.fresh("h")
            g.items.append(f"fn {h}<F: Fn(i32) -> i32>({f}: {ty}) -> i32 {{ {call} + 1 }}")
            out.append(f"println!(\"{{}}\", {h}({val}));")
        else:
            h = g.fresh("h")
            b = f"(unsafe {{ {call} }})" if k == "unsafe" else call
            if g.p(0.5):
                g.items.append(f"fn {h}({f}: {ty}) -> i32 {{ {b} + {b} }}")
                out.append(f"println!(\"{{}}\", {h}({val}));")
            elif g.p(0.4):
                s = g.fresh("S")
                g.items.append(f"struct {s}{'<' + chr(39) + 'a>' if '&' in ty else ''} {{ f: {ty.replace('&', '&' + chr(39) + 'a ')} }}")
                out.append(f"match ({s} {{ f: {val} }}) {{ {f} => println!(\"{{}}\", {b.replace(f + '(', '(' + f + '.f)(')}) }}")
            else:
                out.append(f"match {val} {{ {f} => println!(\"{{}} {{}}\", {b}, {b}) }}")
    return out


BRK = {
    "&str": ['"a"', "s", "t", "&s[1..]", '"b c".trim()', "s.as_str()"],
    "&[i32]": ["&[1, 2]", "v", "&v[..1]", "&[]", "v.as_slice()", "&[7, 8, 9][1..]"],
    "&dyn Debug": ["&1", '&"x"', "s", "v", "&t", "&(1, 'c')"],
    "Option<&str>": ["None", 'Some("a")', "Some(s)", "Some(t)", "t.strip_prefix('h')"],
    "Box<dyn Fn(i32) -> i32>": ["Box::new(g1)", "Box::new(|x| x + 1)", "Box::new(move |x| x * c)", "Box::new(g2)"],
    "fn(i32) -> i32": ["g1", "g2", "|x| x * 2", "i32::wrapping_neg"],
    "u64": ["1", "2", "c as u64", "u64::MAX"],
    "Result<u8, String>": ["Ok(1)", "Err(s.clone())", 'Err("e".into())', 't.parse().map_err(|_| t.to_string())'],
    "&i32": ["&1", "&c", "&v[0]", "v.last().unwrap()"],
    "Vec<Box<dyn Debug>>": ["vec![]", "vec![Box::new(1), Box::new('x')]", "vec![Box::new(t.to_owned())]"],
    "[Option<u8>; 2]": ["[None, Some(1)]", "[None; 2]", "[Some(c as u8), None]"],
    "(Option<&str>, &[i32])": ["(None, &[])", "(Some(s), &v[1..])", '(Some("q"), v)'],
}


def brk(g, ty, d, lab, ret=None):
    """An expression of type ty: a value, or a loop, a labeled block, an if, a match that gives one."""
    c = g.n(0, 6) if d > 0 else 0
    ev = lambda: brk(g, ty, d - 1, lab, ret)
    cond = g.pick("c == 1", "c > 2", "c % 2 == 0", "t.len() > 3", "s.is_empty()", "v.len() == c as usize", "bb(true)")
    if c == 0:
        return g.r.choice(BRK[ty])
    par = lambda: f"({ev()})"   # (a break's value that begins with a label must be in parentheses)
    if c == 1:
        return f"if {cond} {{ {ev()} }} else {{ {ev()} }}"
    if c == 2:
        return f"match c {{ 0 => {ev()}, 1 | 2 => {{ {ev()} }} _ if {cond} => {ev()}, _ => {ev()} }}"
    if c == 3:
        return f"loop {{ if {cond} {{ break {par()}; }} break {par()}; }}"
    if c == 4:
        l = g.fresh("'l")
        return f"{l}: {{ if {cond} {{ break {l} {par()}; }} {ev()} }}"
    if c == 5:
        l = g.fresh("'l")
        return f"{l}: loop {{ loop {{ if {cond} {{ break {l} {par()}; }} break; }} break {par()}; }}"
    if ret:
        return f"{{ if {cond} {{ return {g.r.choice(BRK[ty])}; }} {ev()} }}"
    return f"{{ let z: {ty} = {ev()}; z }}"


def f_breaks(g):
    """What the values of breaks, arms, returns and tails coerce to."""
    g.items.append("fn g1(x: i32) -> i32 { x * 2 + 1 } fn g2(x: i32) -> i32 { x - 5 }")
    out = ['let (s, t, v) = (&String::from("hello"), bb("héé"), &vec![4, 5, 6]);']
    for _ in range(g.n(2, 4)):
        ty = g.r.choice(list(BRK))
        show = "r(3)" if "fn" in ty.lower() else "r"
        pv = '{:?}'
        if g.p(0.4) and "&" not in ty or ty in ("&str", "&[i32]") and g.p(0.4):
            f = g.fresh("f")
            a = "'a " if "&" in ty else ""
            rt = ty.replace("&", "&'a ") if a else ty
            sub = brk(g, ty, 3, None, True)
            if a:
                sub = sub.replace("&c", "&1")
            g.items.append(f"fn {f}<'a>(s: &{a}String, t: &{a}str, v: &{a}Vec<i32>, c: i32) -> {rt} {{ {sub} }}")
            out.append(f"for c in 0..4 {{ let r = {f}(s, t, v, c); println!(\"{pv}\", {show}); }}")
        elif g.p(0.3):
            out.append(f"for c in 0..4 {{ let f = || -> {ty.replace('&', '&') } {{ {brk(g, ty, 2, None, True)} }}; let r = f(); println!(\"{pv}\", {show}); }}")
        else:
            out.append(f"for c in 0..4 {{ let r: {ty} = {brk(g, ty, 3, None)}; println!(\"{pv}\", {show}); }}")
    return out


def cval(g, t):
    """A constant expression of a pattern type (pvalue's without the black box), some leaves arithmetic, a constant or std's."""
    k = t[0]
    if k == "i" and g.p(0.35):
        return g.pick(f"{t[1]}::MAX", f"{t[1]}::MIN", "2 * 3 + 1", "(1 << 3) - 2", f"{t[1]}::MAX - 1", f"{t[1]}::MAX / 2")
    if k in "ibcs":
        return pvalue(g, t)[3:-1]
    if k == "t":
        return "(" + ", ".join(cval(g, x) for x in t[1:]) + ")"
    if k == "o":
        return "None" if g.p(0.3) else f"Some({cval(g, t[1])})"
    if k == "a":
        return "[" + ", ".join(cval(g, t[1]) for _ in range(t[2])) + "]"
    a, b, c = g.r.choice(t[2])
    if b == "unit":
        return f"{t[1]}::{a}"
    if b == "tuple":
        return f"{t[1]}::{a}(" + ", ".join(cval(g, x) for x in c) + ")"
    return f"{t[1]}::{a} {{ " + ", ".join(f"f{i}: {cval(g, x)}" for i, x in enumerate(c)) + " }"


def flat(t):
    return t[0] in "ibcs" or t[0] == "e" and all(flat(x) for v in t[2] for x in v[2]) or t[0] in "to" and all(map(flat, t[1:])) or t[0] == "a" and flat(t[1])


def f_constpat(g):
    """Constants of any shape as patterns and as range ends, some named MIN and MAX."""
    t = ptype(g, g.n(0, 2), None)
    while not flat(t):
        t = ptype(g, g.n(0, 2), None)
    g.items = [i.replace("PartialEq)]", "PartialEq, Eq, Clone)]").replace("Clone, PartialEq, Eq, Clone", "Clone, PartialEq, Eq") for i in g.items]
    h, f = g.fresh("H"), g.fresh("f")
    ns = [(n, cval(g, t)) for n in g.r.sample(["MAX", "MIN", "A", "B", "NIL"], g.n(1, 4))]
    g.items.append(f"struct {h}; impl {h} {{ " + " ".join(f"const {n}: {tstr(t)} = {e};" for n, e in ns) + " }")
    arms = [f"{h}::{n} => {i}" for i, (n, _) in enumerate(ns)]
    loc = g.fresh("K")
    if g.p(0.6):
        g.items.append(f"const {loc}: {tstr(t)} = {cval(g, t)};")
        arms.insert(g.n(0, len(arms)), f"{loc} => 9")
    if g.p(0.4):
        g.items.append(f"const {loc}X: {tstr(t)} = {h}::{ns[0][0]};")
        arms.append(f"{loc}X => 10")
    g.r.shuffle(arms)
    w = g.p(0.4)
    g.items.append(f"fn {f}(x: {'(u8, ' + tstr(t) + ')' if w else tstr(t)}) -> i32 {{ match x {{ {', '.join((f'({g.pick(0, 1, chr(95))}, ' + a.replace(' =>', ') =>')) if w else a for a in arms)}, _ => -1 }} }}")
    out = []
    for e in [f"{h}::{n}" for n, _ in ns] + [pvalue(g, t) for _ in range(3)]:
        out.append(f"println!(\"{{}}\", {f}({f'(bb({g.n(0, 1)}), {e})' if w else e}));")
    it = g.pick("u8", "i8", "i32", "u16", "i64", "char")
    r = g.fresh("R")
    if it == "char":
        lo, hi = "'b'", "'x'"
        xs = ["'a'", "'b'", "'k'", "'x'", "'y'", "char::MAX"]
    else:
        a, b = sorted(g.r.sample(range(1, 100), 2))
        lo, hi = str(a), str(b)
        xs = [str(z) for z in (a, b, b + 1, max(a - 1, 0))] + [f"{it}::MAX", f"{it}::MIN"]
    g.items.append(f"struct {r}; trait T{r} {{ const TOP: {it}; }} impl T{r} for {r} {{ const TOP: {it} = {hi}; }} impl {r} {{ const MIN: {it} = {lo}; const MAX: {it} = {hi}; fn w(x: {it}) -> i32 {{ match x {{ Self::MAX => 0, {it}::MAX => 5, Self::MIN..=Self::MAX => 1, ..{r}::MIN => 2, {r}::MAX.. => 3 }} }} fn o(x: Option<{it}>) -> i32 {{ if let Some({r}::MIN..<{r} as T{r}>::TOP) = x {{ 1 }} else {{ 0 }} }} }}")
    out.append(f"for x in [{', '.join(xs)}] {{ println!(\"{{}} {{}}\", {r}::w(x), {r}::o(Some(x))); }}")
    return out


def f_statics(g):
    """Statics and constants whose values const fns give."""
    g.items.append("const fn sq(a: i32) -> i32 { a * a } const fn fib(n: u32) -> u64 { let (mut a, mut b, mut i) = (0, 1, 0); while i < n { let c = a + b; a = b; b = c; i += 1; } a }\n"
                   "const fn gcd(a: u32, b: u32) -> u32 { if b == 0 { a } else { gcd(b, a % b) } } #[derive(Debug, Clone, Copy, PartialEq)] struct Pt { x: i32, y: Option<u8>, n: &'static str }\n"
                   "impl Pt { const fn new(x: i32) -> Pt { Pt { x, y: if x > 5 { Some(x as u8) } else { None }, n: \"pt\" } } const fn moved(self, d: i32) -> Pt { Pt { x: self.x + d, ..self } } const O: Pt = Pt::new(9); }\n"
                   "#[derive(Debug)] enum Sh { Un, Ci(u32), Re { w: u8, h: i64 } } const fn sh(i: u32) -> Sh { match i { 0 => Sh::Un, 1..=9 => Sh::Ci(i * 2), _ => Sh::Re { w: i as u8, h: -(i as i64) } } }\n"
                   "const fn tab<const N: usize>(k: u16) -> [u16; N] { let mut t = [0; N]; let mut i = 0; while i < N { t[i] = i as u16 * k; i += 1; } t }")
    ex = {"i32": ["sq({a})", "sq({a}) - sq({b})", "Pt::new({a}).x", "Pt::O.moved({b}).x", "{{ const K: i32 = sq({a}); K + 1 }}"], "u64": ["fib({a})", "fib({b}) * 3 + 1", "gcd({a}, {b}) as u64"],
          "Pt": ["Pt::new({a})", "Pt::O", "Pt::new({b}).moved({a})", "Pt {{ x: sq({a}), ..Pt::O }}"], "Sh": ["sh({a})", "sh(0)", "sh({b})", "Sh::Ci(gcd({a}, {b}))"],
          "[u16; 4]": ["tab({a})", "tab::<4>({b})", "[1, sq({a}) as u16, 3, 4]"], "(i32, Option<Pt>)": ["(sq({a}), Some(Pt::new({b})))", "(1, None)"], "&'static [Pt]": ["&[Pt::O, Pt::new({a})]", "&[]"],
          "[Sh; 2]": ["[sh({a}), sh({b})]", "[Sh::Un, sh({a})]"], "fn(i32) -> i32": ["sq", "Pt_x"], "&'static str": ["Pt::O.n", '"s"'], "Option<&'static Pt>": ["Some(&Pt::O)", "None"], "bool": ["sq({a}) > {b}", "gcd({a}, {b}) == 1"]}
    g.items.append("const fn Pt_x(a: i32) -> i32 { Pt::new(a).moved(1).x }")
    out, prev = [], []
    for _ in range(g.n(4, 8)):
        ty = g.r.choice(list(ex))
        s = g.fresh("S")
        e = g.r.choice(ex[ty]).format(a=g.n(0, 12), b=g.n(1, 20))
        kind = g.pick("static", "static", "static", "const", "static mut")
        g.items.append(f"{kind} {s}: {ty} = {e};")
        v = f"unsafe {{ {s} }}" if kind == "static mut" and ty in ("i32", "u64", "bool", "Pt") else s
        if kind == "static mut" and v == s:
            v = f"unsafe {{ &*&raw const {s} }}"
        if ty.startswith("fn"):
            out.append(f"println!(\"{{}}\", {v if kind != 'static mut' else '(' + v + ')'}(bb(7)));")
        elif kind == "static mut" and ty == "i32":
            out.append(f"unsafe {{ {s} += 1; println!(\"{{}}\", {{ {s} }}); }}")
        else:
            out.append(f"println!(\"{{:?}}\", {v});")
        if kind == "static" and g.p(0.4):
            r = g.fresh("S")
            g.items.append(f"static {r}: &{ty} = &{s};")
            out.append(f"println!(\"{{}}\", std::ptr::eq({r}, &{s}));" if not ty.startswith(("fn", "&")) else f"let _ = {r};")
    return out


# ---- rust-front-diff-4-1224's
UNS = [("dyn Tr", ["S({k})", "{k}u8", "S({k} + 1)"], "{x}.n()"), ("dyn Debug", ["{k}", '"d{k}"', "S({k})", "({k}, 'c')", "Some({k}u8)", "2.5"], "format!(\"{{:?}}\", &{x})"),
       ("[i32]", ["[{k}, 2, 3]", "[{k}; 2]", "[{k}]"], "{x}.len()"), ("T3<dyn Tr>", ["T3 {{ k: {k}, t: S({k}) }}", "T3 {{ k: 1, t: {k}u8 }}"], "({x}.k as i32 + {x}.t.n())"),
       ("T3<[i32]>", ["T3 {{ k: {k}, t: [1, {k}] }}"], "({x}.k as usize + {x}.t.len())")]
PTR = [("&'static {}", "&{}", "{}"), ("Box<{}>", "Box::new({})", "{}"), ("Rc<{}>", "Rc::new({})", "{}"), ("Arc<{}>", "Arc::new({})", "{}"), ("Pin<Box<{}>>", "Box::pin({})", "{}"),
       ("Rc<RefCell<{}>>", "Rc::new(RefCell::new({}))", "{}.borrow()"), ("Arc<Mutex<{}>>", "Arc::new(Mutex::new({}))", "{}.lock().unwrap()"), ("Box<RwLock<{}>>", "Box::new(RwLock::new({}))", "{}.read().unwrap()"),
       ("*const {}", "&{}", "unsafe {{ &*{} }}")]


def f_unsz(g):
    """Every pointer to something unsized, from a value of a sized one, where a coercion is made."""
    g.items.append("use std::{rc::Rc, sync::{Arc, Mutex, RwLock}, cell::RefCell, pin::Pin}; trait Tr { fn n(&self) -> i32; } #[derive(Debug, Clone, Copy)] struct S(i32); impl Tr for S { fn n(&self) -> i32 { self.0 } } impl Tr for u8 { fn n(&self) -> i32 { *self as i32 + 100 } }\n"
                   "struct T3<T: ?Sized> { k: u8, t: T } struct Hl<T>(u8, T); fn gn<T>(x: T) -> T { x }")
    out = []
    for _ in range(g.n(3, 6)):
        dst, vals, use = g.pick(*UNS)
        pt, mk, acc = g.pick(*PTR)
        ty = pt.format(dst)
        ev = lambda: mk.format(g.pick(*vals).format(k=g.n(1, 90)))
        x = g.fresh("x")
        show = lambda e: use.format(x="(" + acc.format(e) + ")")
        k = g.pick("let", "local", "arg", "ret", "field", "tuple", "array", "vec", "if", "match", "assign", "closure", "some", "push", "break", "nested", "const")
        if k == "const" and not pt.startswith("&"):
            k = "local"
        if k == "local":
            out.append(f"let {x}l = {ev()}; let {x}: {ty} = {x}l;")
        elif k in ("arg", "ret"):
            h = g.fresh("h")
            g.items.append(f"fn {h}(a: {ty}) -> {ty} {{ a }}" if k == "arg" else f"fn {h}(c: i32) -> {ty} {{ if c == 1 {{ return {ev()}; }} let a = {ev()}; a }}")
            out.append(f"let {x} = {h}({ev() if k == 'arg' else 'bb(1)'});")
        elif k == "field":
            out.append(f"let {x} = Hl::<{ty}>(1, {ev()}).1;")
        elif k == "tuple":
            out.append(f"let ({x}, _): ({ty}, {ty}) = ({ev()}, {ev()});")
        elif k in ("array", "vec"):
            out.append(f"let {x}a: {'[' + ty + '; 2]' if k == 'array' else 'Vec<' + ty + '>'} = {'vec!' if k == 'vec' else ''}[{ev()}, {ev()}]; for {x} in {x}a.iter() {{ println!(\"{{}}\", {show('(*' + x + ')')}); }} let {x} = &{x}a[1];")
            out.append(f"println!(\"{{}}\", {show('(*' + x + ')')});")
            continue
        elif k == "if":
            out.append(f"let {x}: {ty} = if bb({g.pick('true', 'false')}) {{ {ev()} }} else {{ {ev()} }};")
        elif k == "match":
            out.append(f"let {x}: {ty} = match bb({g.n(0, 2)}) {{ 0 => {ev()}, 1 => {{ let a = {ev()}; a }} _ => {ev()} }};")
        elif k == "assign":
            out.append(f"let mut {x}: {ty} = {ev()}; if bb({g.pick('true', 'false')}) {{ {x} = {ev()}; }}")
        elif k == "closure":
            out.append(f"let {x}f = |c: i32| -> {ty} {{ if c == 1 {{ return {ev()}; }} {ev()} }}; let {x} = {x}f({g.n(1, 2)});")
        elif k == "some":
            out.append(f"let {x}o: Option<{ty}> = Some({ev()}); let {x} = {x}o.unwrap();")
        elif k == "push":
            out.append(f"let mut {x}v: Vec<{ty}> = Vec::new(); {x}v.push({ev()}); {x}v.push({ev()}); let {x} = {x}v.pop().unwrap();")
        elif k == "break":
            out.append(f"let {x}: {ty} = loop {{ if bb({g.pick('true', 'false')}) {{ break {ev()}; }} break {ev()}; }};")
        elif k == "nested":
            out.append(f"let {x}b: Box<{ty}> = Box::new({ev()}); let {x} = *{x}b;")
        elif k == "const":
            c = g.fresh("K")
            g.items.append(f"const {c}: {ty} = {ev()};")
            out.append(f"let {x} = {c};")
        else:
            out.append(f"let {x}: {ty} = {ev()};")
        out.append(f"println!(\"{{}}\", {show(x)});" if g.p(0.7) else f"let {x}g = gn::<{ty}>({x}); println!(\"{{}}\", {show(x + 'g')});")
    return out


def f_late(g):
    """A type known only later: closures' parameters by their calls, a variable by its use, reference patterns against an open type."""
    out = []
    for _ in range(g.n(5, 9)):
        ty = g.pick("i32", "u8", "i64", "u64", "i16", "usize")
        a, b, c = g.n(1, 9), g.n(1, 9), g.n(1, 5)
        x = g.fresh("x")
        t = g.pick(
            "let {x} = |&a| a; println!(\"{{:?}}\", {x}(&{a}{ty}));",
            "let {x} = |&(a, b)| a + b; println!(\"{{:?}}\", {x}(&({a}{ty}, {b})));",
            "let {x} = |(a, &b)| a * b; println!(\"{{:?}}\", {x}(({a}{ty}, &{b})));",
            "let {x} = |&mut a| a; println!(\"{{:?}}\", {x}(&mut {a}{ty}));",
            "let {x} = |&&a| a; println!(\"{{:?}}\", {x}(&&{a}{ty}));",
            "let {x} = |a, b| {{ let z: &{ty} = a; *z + b }}; println!(\"{{:?}}\", {x}(&{a}, {b}));",
            "let {x} = |&o| match o {{ Some(x) => x, None => 0{ty} }}; println!(\"{{:?}}\", {x}(&Some({a})));",
            "let {x} = Default::default(); let {x}b: Box<dyn Debug> = Box::new({x}); let {x}c: {ty} = {x}; println!(\"{{:?}} {{:?}}\", {x}b, {x}c);",
            "let mut {x} = Vec::new(); {x}.push({a}); {x}.push({b}); let {x}c: {ty} = {x}[1]; println!(\"{{:?}} {{:?}}\", {x}, {x}c);",
            "let mut {x} = None; if bb({c}) > 2 {{ {x} = Some({a}); }} let {x}c: Option<{ty}> = {x}; println!(\"{{:?}}\", {x}c);",
            "let {x} = \"{a}\".parse().unwrap(); let {x}c: {ty} = {x}; println!(\"{{:?}}\", {x}c);",
            "let mut {x} = 0; let mut {x}f = |a| {x} += a; {x}f({a}{ty}); {x}f({b}); println!(\"{{:?}}\", {x});",
            "let mut {x} = {a}; {x} += &{b}; let {x}c: {ty} = {x}; println!(\"{{:?}}\", {x}c);",
            "let {x} = {a}; let {x}b = {x} << {c}; let {x}c: {ty} = {x}b; println!(\"{{:?}} {{:?}}\", {x}, {x}c.pow(2) % 7);",
            "let {x}v = vec![{a}{ty}, {b}, {c}]; let {x} = {x}v.iter().filter(|&&a| a > 2).map(|a| a * 2).collect::<Vec<_>>(); println!(\"{{:?}}\", {x});",
            "let {x}v = [{a}{ty}, {b}, {c}]; let {x} = {x}v.iter().zip(&[{c}{ty}, {a}, 1]).map(|(a, &b)| *a * b).fold(0, |s, a| s + a); println!(\"{{:?}}\", {x});",
            "let {x}v = [{a}{ty}, {b}, {c}]; if let Some(&{x}) = {x}v.iter().max() {{ println!(\"{{:?}}\", {x} + 1); }}",
            "let {x}v = [(1, {a}{ty}), (2, {b})]; let {x} = {x}v.iter().max_by_key(|a| a.1).map(|&(i, _)| i); println!(\"{{:?}}\", {x});",
            "let {x}v = [{a}{ty}, {b}, {c}, 4]; let [{x}, .., {x}z] = &{x}v; println!(\"{{:?}} {{:?}}\", {x} + {x}z, {x} == {x}z);",
            "let ({x}, ref {x}r) = (bb({a}{ty}), String::from(\"r\")); println!(\"{{:?}} {{:?}}\", &{x} + &{b}, {x}r.len());",
            "let {x}v: (Vec<_>, Vec<_>) = (1..{a}{ty} + 3).partition(|a| a % 2 == 0); println!(\"{{:?}}\", {x}v);",
            "let {x} = |v: &Vec<_>| v.len(); println!(\"{{:?}}\", {x}(&vec![{a}{ty}; {c}]));",
            "let {x}o = &Some({a}{ty}); let {x} = match {x}o {{ Some(a @ 1..=5) => a + 1, Some(a) => *a, None => 0 }}; println!(\"{{:?}}\", {x});",
            "let {x} = {{ let k = {b}{ty}; move |a| a + k }}; let {x}c: {ty} = {x}({a}); println!(\"{{:?}}\", {x}c);",
            "let {x} = |a| move |b| a * b; println!(\"{{:?}}\", {x}({a}{ty})({b}));",
            "let {x} = std::iter::successors(Some({a}{ty}), |&a| if a < 60 {{ Some(a * 2) }} else {{ None }}).last(); println!(\"{{:?}}\", {x});",
            "let {x} = if bb({c}) > 2 {{ Ok({a}) }} else {{ Err(\"e\") }}; let {x}c: Result<{ty}, _> = {x}; println!(\"{{:?}}\", {x}c.map(|a| a + 1).unwrap_or(0));",
            "let {x}: Vec<({ty}, _)> = \"ab\".chars().enumerate().map(|(i, c)| (i as _, c)).collect(); println!(\"{{:?}}\", {x});",
            "let mut {x} = [{a}, {b}, {c}]; {x}.sort_by(|a, b| b.cmp(a)); let {x}c: [{ty}; 3] = {x}; println!(\"{{:?}}\", {x}c);",
            "let {x} = [{a}{ty}, {b}].iter().copied().reduce(|a, b| if a > b {{ a }} else {{ b }}); println!(\"{{:?}}\", {x}.as_ref().map(|a| a - 1));")
        out.append(t.format(x=x, a=a, b=b, c=c, ty=ty))
    return out


def f_impls(g):
    """A program's own impls of std's traits, and closures held by its own types: iterators, conversions, operators on references, bounds on structs."""
    out = []
    T = [
        "{{ struct It(TY, TY); impl Iterator for It {{ type Item = TY; fn next(&mut self) -> Option<TY> {{ if self.0 < self.1 {{ self.0 += 1; Some(self.0 - 1) }} else {{ None }} }} }} println!(\"{{:?}}\", It({a}, {a} + {c}).map(|x| x * 2).collect::<Vec<_>>()); let mut s = 0; for x in It(0, {b}) {{ if x == {c} {{ continue; }} s += x; }} println!(\"{{s}} {{:?}}\", It(1, {b}).zip(It({c}, 9)).max()); }}",
        "{{ struct Bag(Vec<TY>); impl IntoIterator for Bag {{ type Item = TY; type IntoIter = std::vec::IntoIter<TY>; fn into_iter(self) -> Self::IntoIter {{ self.0.into_iter() }} }} impl<'a> IntoIterator for &'a Bag {{ type Item = &'a TY; type IntoIter = std::slice::Iter<'a, TY>; fn into_iter(self) -> Self::IntoIter {{ self.0.iter() }} }} let v = Bag(vec![{a}, {b}]); for x in &v {{ println!(\"{{x}}\"); }} let mut n = 0; for x in v {{ n += x; }} println!(\"{{n}}\"); }}",
        "{{ #[derive(Debug, Default)] struct Bg {{ v: Vec<TY>, n: usize }} impl FromIterator<TY> for Bg {{ fn from_iter<I: IntoIterator<Item = TY>>(i: I) -> Self {{ let mut b = Bg::default(); b.extend(i); b }} }} impl Extend<TY> for Bg {{ fn extend<I: IntoIterator<Item = TY>>(&mut self, i: I) {{ for x in i {{ self.v.push(x); self.n += 1; }} }} }} let mut b: Bg = (0..{b}).collect(); b.extend([{a}, {c}]); println!(\"{{b:?}}\"); }}",
        "{{ #[derive(Debug, Clone, Copy, PartialEq)] struct V(TY, TY); impl std::ops::Add for V {{ type Output = V; fn add(self, o: V) -> V {{ V(self.0 + o.0, self.1 + o.1) }} }} impl<'a> std::ops::Add<&'a V> for &'a V {{ type Output = V; fn add(self, o: &V) -> V {{ V(self.0 + o.1, self.1 + o.0) }} }} impl std::ops::Mul<TY> for V {{ type Output = V; fn mul(self, k: TY) -> V {{ V(self.0 * k, self.1 * k) }} }} impl std::iter::Sum for V {{ fn sum<I: Iterator<Item = V>>(i: I) -> V {{ i.fold(V(0, 0), |a, b| a + b) }} }} let (p, r) = (V({a}, {b}), V({c}, 1)); println!(\"{{:?}} {{:?}} {{:?}} {{:?}}\", p + r * 2, &p + &r, [p, r].into_iter().sum::<V>(), p == r); }}",
        "{{ #[derive(Debug)] enum Er {{ P(std::num::ParseIntError), N(TY) }} impl From<std::num::ParseIntError> for Er {{ fn from(e: std::num::ParseIntError) -> Er {{ Er::P(e) }} }} impl std::fmt::Display for Er {{ fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {{ match self {{ Er::P(e) => write!(f, \"p {{e}}\"), Er::N(n) => write!(f, \"n {{n:>3}}\") }} }} }} impl std::error::Error for Er {{}} fn rd(s: &str) -> Result<TY, Er> {{ let n: TY = s.trim().parse()?; if n > {b} {{ return Err(Er::N(n)); }} Ok(n) }} fn dy(s: &str) -> Result<TY, Box<dyn std::error::Error>> {{ let n = rd(s)?; if n == {c} {{ Err(\"c\")?; }} Ok(n + 1) }} println!(\"{{:?}} {{:?}} {{}}\", rd(\" {a} \"), rd(\"x\").is_err(), dy(\"{c}\").map(|n| n.to_string()).unwrap_or_else(|e| e.to_string())); }}",
        "{{ struct Hd<F: Fn(TY) -> TY> {{ f: F, n: u8 }} impl<F: Fn(TY) -> TY> Hd<F> {{ fn run(&self, x: TY) -> TY {{ (0..self.n).fold(x, |a, _| (self.f)(a)) }} }} let k = {c}; let h = Hd {{ f: |x| x + k, n: {c} }}; println!(\"{{}} {{}}\", h.run({a}), (h.f)({b})); }}",
        "{{ struct Cb<'a> {{ fs: Vec<Box<dyn FnMut(TY) -> TY + 'a>> }} impl<'a> Cb<'a> {{ fn on(mut self, f: impl FnMut(TY) -> TY + 'a) -> Self {{ self.fs.push(Box::new(f)); self }} fn go(&mut self, x: TY) -> TY {{ self.fs.iter_mut().fold(x, |a, f| f(a)) }} }} let mut n = 0; let mut c = Cb {{ fs: vec![] }}.on(|x| {{ n += 1; x + 1 }}).on(|x| x * {c}); println!(\"{{}} {{}}\", c.go({a}), c.go({b})); drop(c); println!(\"{{n}}\"); }}",
        "{{ struct Gd<T> {{ v: Vec<T>, w: usize }} impl<T> std::ops::Index<(usize, usize)> for Gd<T> {{ type Output = T; fn index(&self, (i, j): (usize, usize)) -> &T {{ &self.v[i * self.w + j] }} }} impl<T> std::ops::IndexMut<(usize, usize)> for Gd<T> {{ fn index_mut(&mut self, (i, j): (usize, usize)) -> &mut T {{ &mut self.v[i * self.w + j] }} }} let mut m = Gd {{ v: vec![{a}TY; 4], w: 2 }}; m[(0, 1)] += {b}; m[(1, 0)] = m[(0, 1)] - 1; println!(\"{{:?}} {{}}\", m.v, m[(1, 0)]); }}",
        "{{ struct Lk<T> {{ v: T }} impl<T> std::ops::Deref for Lk<T> {{ type Target = T; fn deref(&self) -> &T {{ &self.v }} }} impl<T> std::ops::DerefMut for Lk<T> {{ fn deref_mut(&mut self) -> &mut T {{ &mut self.v }} }} let mut l = Lk {{ v: vec![{a}TY, {b}] }}; l.push({c}); l[0] += 1; let n: &[TY] = &l; println!(\"{{}} {{:?}} {{:?}}\", l.len(), n, l.iter().rev().next()); }}",
        "{{ use std::collections::{{BTreeMap, HashMap, BTreeSet}}; #[derive(Debug, PartialEq, Eq, Hash, PartialOrd, Ord, Clone)] enum K {{ A(TY), B {{ s: String }} }} let mut m: BTreeMap<K, Vec<TY>> = BTreeMap::new(); m.entry(K::A({a})).or_default().push({b}); m.entry(K::B {{ s: \"{c}\".into() }}).or_insert_with(Vec::new).extend([{c}, {a}]); *m.entry(K::A({a})).or_insert(vec![]) = vec![{c}]; for (k, v) in &m {{ println!(\"{{k:?}} {{}}\", v.len()); }} let h: HashMap<_, _> = m.into_iter().map(|(k, v)| (v.len(), k)).collect(); println!(\"{{:?}}\", h.keys().collect::<BTreeSet<_>>()); }}",
        "{{ struct Rv<'a, I: DoubleEndedIterator + 'a>(I, std::marker::PhantomData<&'a ()>); impl<'a, I: DoubleEndedIterator> Iterator for Rv<'a, I> {{ type Item = (I::Item, bool); fn next(&mut self) -> Option<Self::Item> {{ let x = self.0.next_back()?; Some((x, true)) }} fn size_hint(&self) -> (usize, Option<usize>) {{ self.0.size_hint() }} }} println!(\"{{:?}}\", Rv([{a}TY, {b}, {c}].iter(), std::marker::PhantomData).skip(1).map(|(x, _)| *x).collect::<Vec<TY>>()); }}",
        "{{ trait Sh {{ const N: usize; fn ar(&self) -> TY; fn nm(&self) -> String {{ format!(\"{{}}/{{}}\", Self::N, self.ar()) }} }} struct Sq(TY); struct Rc2(TY, TY); impl Sh for Sq {{ const N: usize = 1; fn ar(&self) -> TY {{ self.0 * self.0 }} }} impl Sh for Rc2 {{ const N: usize = {c}; fn ar(&self) -> TY {{ self.0 * self.1 }} fn nm(&self) -> String {{ \"r\".repeat(Self::N) }} }} fn tot<T: Sh + ?Sized>(a: &T, b: &impl Sh) -> TY {{ a.ar() + b.ar() }} println!(\"{{}} {{}} {{}}\", Sq({a}).nm(), Rc2({b}, 2).nm(), tot(&Sq({c}), &Rc2({a}, 1))); }}",
        "{{ #[derive(Debug, Clone, PartialEq, Eq, PartialOrd, Ord)] struct Vr {{ mj: TY, mn: TY }} impl std::str::FromStr for Vr {{ type Err = String; fn from_str(s: &str) -> Result<Self, String> {{ let (a, b) = s.split_once('.').ok_or_else(|| format!(\"no dot in {{s:?}}\"))?; Ok(Vr {{ mj: a.parse().map_err(|e| format!(\"{{e:?}}\"))?, mn: b.parse().map_err(|_| \"mn\".to_string())? }}) }} }} let mut v: Vec<Vr> = [\"{a}.{b}\", \"{c}.1\"].iter().filter_map(|s| s.parse().ok()).collect(); v.sort(); println!(\"{{v:?}} {{:?}} {{:?}}\", \"7\".parse::<Vr>(), \"1.x\".parse::<Vr>()); }}",
        "{{ struct Tr<T> {{ l: Option<Box<Tr<T>>>, r: Option<Box<Tr<T>>>, v: T }} impl<T: Ord + Copy + Debug> Tr<T> {{ fn new(v: T) -> Self {{ Tr {{ l: None, r: None, v }} }} fn put(&mut self, v: T) {{ let s = if v < self.v {{ &mut self.l }} else {{ &mut self.r }}; match s {{ Some(n) => n.put(v), None => *s = Some(Box::new(Tr::new(v))) }} }} fn walk(&self, o: &mut Vec<T>) {{ if let Some(n) = &self.l {{ n.walk(o); }} o.push(self.v); if let Some(ref n) = self.r {{ n.walk(o) }} }} }} let mut t = Tr::new({b}TY); for x in [{a}, {c}, 5, 2] {{ t.put(x); }} let mut o = vec![]; t.walk(&mut o); println!(\"{{o:?}}\"); }}",
        "{{ struct Ls {{ h: Option<Box<Nd2>>, n: usize }} struct Nd2 {{ v: TY, nx: Option<Box<Nd2>> }} impl Ls {{ fn push(&mut self, v: TY) {{ let nx = self.h.take(); self.h = Some(Box::new(Nd2 {{ v, nx }})); self.n += 1; }} fn pop(&mut self) -> Option<TY> {{ self.h.take().map(|b| {{ self.h = b.nx; self.n -= 1; b.v }}) }} fn rev(&mut self) {{ let mut p = None; let mut c = self.h.take(); while let Some(mut b) = c {{ c = b.nx.take(); b.nx = p; p = Some(b); }} self.h = p; }} }} let mut l = Ls {{ h: None, n: 0 }}; for x in [{a}, {b}, {c}] {{ l.push(x); }} l.rev(); println!(\"{{:?}} {{:?}} {{}}\", l.pop(), l.pop(), l.n); }}",
        "{{ fn cmp<A, B, C>(f: impl Fn(A) -> B, g: impl Fn(B) -> C) -> impl Fn(A) -> C {{ move |x| g(f(x)) }} fn tw<F>(f: F) -> impl Fn(TY) -> TY where F: Fn(TY) -> TY + Copy {{ move |x| f(f(x)) }} fn mk(n: TY) -> Box<dyn Fn(TY) -> TY> {{ if n > 4 {{ Box::new(move |x| x + n) }} else {{ Box::new(|x| x) }} }} println!(\"{{:?}} {{}} {{}}\", cmp(|x: TY| x + 1, |y| (y, y > {b}))({a}), tw(|x| x + {c})({a}), mk({b})(1)); }}",
        "{{ use std::borrow::{{Borrow, Cow}}; fn cw(s: &str) -> Cow<'_, str> {{ if s.len() > {c} {{ Cow::Owned(s.to_uppercase()) }} else {{ s.into() }} }} fn ln<S: AsRef<str>>(s: S) -> usize {{ s.as_ref().len() }} fn bw<Q: ?Sized, T: Borrow<Q>>(t: &T) -> &Q {{ t.borrow() }} let c = cw(\"abc\"); println!(\"{{c}} {{}} {{}} {{}} {{:?}}\", ln(\"a\"), ln(String::from(\"bc\")), bw::<str, String>(&\"x\".repeat({a})), matches!(c, Cow::Borrowed(_))); let mut d = Cow::Borrowed(&[{a}TY, {b}][..]); d.to_mut().push({c}); println!(\"{{:?}}\", d); }}",
        "{{ use std::cell::{{Cell, RefCell}}; use std::rc::{{Rc, Weak}}; struct Nn {{ v: Cell<TY>, up: RefCell<Weak<Nn>>, ks: RefCell<Vec<Rc<Nn>>> }} fn nn(v: TY) -> Rc<Nn> {{ Rc::new(Nn {{ v: Cell::new(v), up: RefCell::new(Weak::new()), ks: RefCell::default() }}) }} let r = nn({a}); let k = nn({b}); *k.up.borrow_mut() = Rc::downgrade(&r); r.ks.borrow_mut().push(Rc::clone(&k)); r.v.set(r.v.get() + 1); println!(\"{{:?}} {{}} {{}}\", k.up.borrow().upgrade().map(|p| p.v.get()), Rc::strong_count(&k), r.ks.borrow().iter().map(|n| n.v.get()).sum::<TY>()); }}",
        "{{ struct St<const N: usize, T = TY> {{ a: [Option<T>; N], n: usize }} impl<const N: usize, T: Copy> St<N, T> {{ const FULL: usize = N; fn new() -> Self {{ St {{ a: [None; N], n: 0 }} }} fn push(&mut self, t: T) -> Result<&mut Self, T> {{ if self.n == Self::FULL {{ Err(t) }} else {{ self.a[self.n] = Some(t); self.n += 1; Ok(self) }} }} }} let mut s: St<2> = St::new(); println!(\"{{:?}}\", s.push({a}).and_then(|s| s.push({b})).and_then(|s| s.push({c})).map(|s| s.n)); println!(\"{{:?}}\", s.a); }}",
        "{{ #[derive(Clone, Debug)] enum Ex {{ N(TY), Ad(Box<Ex>, Box<Ex>), Ml(Box<Ex>, Box<Ex>), Ng(Box<Ex>) }} use Ex::*; fn ev(e: &Ex) -> Option<TY> {{ Some(match e {{ N(n) => *n, Ad(a, b) => ev(a)?.checked_add(ev(b)?)?, Ml(a, b) => ev(a)?.checked_mul(ev(b)?)?, Ng(a) => ev(a)?.checked_sub(1)? }}) }} fn sm(e: Ex) -> Ex {{ match e {{ Ml(a, b) => match (sm(*a), sm(*b)) {{ (N(1), x) | (x, N(1)) => x, (x, y) => Ml(Box::new(x), Box::new(y)) }}, Ad(a, b) => Ad(Box::new(sm(*a)), Box::new(sm(*b))), e => e }} }} let e = Ad(Box::new(N({a})), Box::new(Ml(Box::new(N(1)), Box::new(Ng(Box::new(N({b}))))))); println!(\"{{:?}} {{:?}} {{:?}}\", ev(&e), sm(e.clone()), ev(&sm(e))); }}",
        "{{ struct Pk<I: Iterator> {{ i: std::iter::Peekable<I> }} impl<I: Iterator<Item = char>> Pk<I> {{ fn num(&mut self) -> Option<TY> {{ let mut n = None; while let Some(d) = self.i.peek().and_then(|c| c.to_digit(10)) {{ n = Some(n.unwrap_or(0) * 2 + d as TY); self.i.next(); }} n }} fn all(mut self) -> Vec<TY> {{ let mut o = vec![]; loop {{ match self.i.peek() {{ None => break o, Some('0'..='9') => o.extend(self.num()), Some(_) => {{ self.i.next(); }} }} }} }} }} println!(\"{{:?}}\", Pk {{ i: \"{a}1 {b}+{c}\".chars().peekable() }}.all()); }}"]
    for _ in range(g.n(3, 5)):
        t = T[g.n(0, len(T) - 1)]
        ty = g.pick("i32", "u8", "i64", "u64", "u16", "usize")
        out.append(t.format(a=g.n(1, 9), b=g.n(1, 9), c=g.n(1, 5)).replace("TY", ty))
    return out


BARE = [f_written, f_names, f_assoc, f_arrays, f_drops, f_macros, f_pats, f_clos, f_flow2, f_items]
FAMILIES = [f_int, f_float, f_pattern, f_closure, f_drop, f_generic, f_iter, f_slice, f_const, f_flow, f_fmt, f_ops, f_dyn, f_niche, f_coll, f_rc, f_text, f_opt, f_nums, f_order]
MORE = [f_calls, f_breaks, f_constpat, f_statics, f_unsz, f_late, f_impls]
NAMES = [f.__name__[2:] for f in FAMILIES + BARE + MORE]

HEAD = """#![allow(arithmetic_overflow, unconditional_panic, warnings)]
use std::fmt::Debug;
use std::hint::black_box as bb;
use std::panic::{AssertUnwindSafe, catch_unwind};
#[derive(Debug)]
pub struct D(pub u32);
impl D { fn get(&self) -> u32 { println!("get {}", self.0); self.0 } }
impl Drop for D { fn drop(&mut self) { println!("drop {}", self.0); } }
fn t<T>(n: u32, v: T) -> T { println!("t{n}"); v }
fn q<F: FnOnce()>(f: F) { let _ = catch_unwind(AssertUnwindSafe(f)); }
"""
HEAD_STD = "fn p(x: i64) { println!(\"{x}\"); }\n"

# what the bare families print by and are told apart by; the bare program's own beginning
BASE = """trait Id { const I: i64; } impl Id for u8 { const I: i64 = 1; } impl Id for i16 { const I: i64 = 2; } impl Id for u32 { const I: i64 = 3; } impl Id for i64 { const I: i64 = 4; } impl Id for i8 { const I: i64 = 5; } impl Id for u64 { const I: i64 = 6; } impl Id for i32 { const I: i64 = 7; }
trait Oo { fn oo(&self) -> i64; } impl Oo for u8 { fn oo(&self) -> i64 { u8::I * 1000 + *self as i64 } } impl Oo for i16 { fn oo(&self) -> i64 { i16::I * 1000 + *self as i64 } } impl Oo for u32 { fn oo(&self) -> i64 { u32::I * 1000 + *self as i64 } } impl Oo for i64 { fn oo(&self) -> i64 { i64::I * 1000 + *self as i64 } } impl Oo for i8 { fn oo(&self) -> i64 { i8::I * 1000 + *self as i64 } } impl Oo for u64 { fn oo(&self) -> i64 { u64::I * 1000 + *self as i64 } } impl Oo for i32 { fn oo(&self) -> i64 { i32::I * 1000 + *self as i64 } }
trait Nm { const K: i64; fn nm(&self) -> i64; } trait Nd { fn nd(&self) -> i64; } impl<T: Nm> Nd for T { fn nd(&self) -> i64 { self.nm() + T::K } }
fn id<T: Id>(_: &T) -> i64 { T::I } fn sz<T>(_: &T) -> i64 { size_of::<T>() as i64 }
struct B(i64); impl Drop for B { fn drop(&mut self) { p(-self.0); } }
"""
HEAD_BARE = """#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { unsafe { printf(c"panic\\n".as_ptr() as *const u8); exit(9) } }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; fn exit(c: i32) -> !; }
fn p(x: i64) { unsafe { printf(c"%lld\\n".as_ptr() as *const u8, x); } }
fn eq(n: i32, f: &core::ffi::CStr) { unsafe { printf(c"== %d %s\\n".as_ptr() as *const u8, n, f.as_ptr()); } }
#[inline(never)]
fn bb<T>(x: T) -> T { x }
""" + BASE


def case(seed, fam):
    g = G(seed, fam.__name__[2:])
    body = fam(g)
    return f"mod c{seed} {{ // {fam.__name__[2:]}\nuse super::*;\n" + "\n".join(g.items) + "\npub fn run() {\n    " + "\n    ".join(body) + "\n}\n}\n"


def main():
    a, o = sys.argv[1:], {}
    if a[:1] == ["--list"]:
        print("\n".join(NAMES))
        return
    bare = "--bare" in a
    a = [x for x in a if x != "--bare"]
    while a and a[0].startswith("--"):
        o[a[0][2:]] = a[1]
        a = a[2:]
    fams = [(FAMILIES + BARE + MORE)[NAMES.index(n)] for n in o["families"].split(",")] if o.get("families") else BARE if bare else FAMILIES
    lo, hi = map(int, a[0].split("-"))
    out = set(open(o["without"]).read().split()) if "without" in o else set()
    seeds = [s for s in range(lo, hi + 1) if str(s) not in out]
    if bare:
        if any(f not in BARE for f in fams):
            sys.exit("gen.py: --bare: the families " + ", ".join(f.__name__[2:] for f in BARE))
        txt = HEAD_BARE + "\n".join(case(s, fams[s % len(fams)]) for s in seeds) + "#[unsafe(no_mangle)]\npub extern \"C\" fn main() -> i32 {\n"
        txt += "".join(f"    eq({s}, c\"{fams[s % len(fams)].__name__[2:]}\"); c{s}::run();\n" for s in seeds) + "    unsafe { printf(c\"== end\\n\".as_ptr() as *const u8); }\n    0\n}\n"
        open(o["out"], "w").write(txt)
        return
    txt = HEAD + (HEAD_STD + BASE if any(f in BARE for f in fams) else "") + "\n".join(case(s, fams[s % len(fams)]) for s in seeds)
    txt += "fn main() {\n    std::panic::set_hook(Box::new(|i| { let m = i.payload_as_str().unwrap_or(\"?\"); let l = i.location().unwrap(); println!(\"panic {}:{} {m}\", l.line() * (l.file().ends_with(\".rs\") as u32), l.column()); }));\n    let from: u32 = std::env::args().nth(1).map_or(0, |s| s.parse().unwrap());\n"
    txt += f"    let cs: [(u32, &str, fn()); {len(seeds)}] = [" + ", ".join(f"({s}, \"{fams[s % len(fams)].__name__[2:]}\", c{s}::run)" for s in seeds) + "];\n    for (n, f, r) in cs { if n >= from { println!(\"== {n} {f}\"); q(r); } }\n    println!(\"== end\");\n}\n"
    open(o["out"], "w").write(txt)


if __name__ == "__main__":
    main()
