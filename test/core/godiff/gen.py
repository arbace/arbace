#!/usr/bin/env python3
"""Random Go programs of one right answer for the core's roads for Go (doc/core/SPEC.md, "Random Go programs over the roads").

Usage: python3 -I gen.py --out FILE [--drop N[,N...]] [--features FILE] [--avoid NAME,...] [--focus KIND,...] LO-HI[,LO-HI...]

One Go file (package main) holding a program a seed, its names under the prefix pSEED_, and a main that runs them in turn (past seed N alone, given N); a
program prints lines "SEED.POINT VALUE...", so the first line that differs is near its cause. The same seed and generator give
the same program. --features appends "SEED FEATURE COUNT" lines.

One answer by Go's specification, by construction: an expression never panics and writes nothing but the trace (tr), so its
operands may be evaluated in any order; what panics or writes is one statement alone, its panic recovered and printed (try);
a call that writes variables is a statement of its own whose target is a plain variable; a float is made an integer only
within the integer's range; a product of floats is converted before it is added (no fused operation); a slice's capacity after
a growing append is clipped before it is printed or appended to; a map's order never shows; goroutines join through channels.
"""
import random
import re
import sys
from fractions import Fraction

PRELUDE = '''package main

import (
	"errors"
	"fmt"
	"math"
	"os"
	"runtime"
	"sort"
	"strconv"
	"strings"
	"sync"
)

// run: program seed under try, unless the argument names it or a later one (the judge goes on past a program that ended the run)
func run(seed int, f func()) {
	if len(os.Args) > 1 {
		if from, _ := strconv.Atoi(os.Args[1]); seed <= from {
			return
		}
	}
	try(strconv.Itoa(seed), f)
}

var _ = errors.New
var _ = math.Pi
var _ runtime.Error
var _ = strings.Repeat
var _ = sort.Ints
var _ sync.Mutex

type integer interface {
	~int8 | ~int16 | ~int32 | ~int64 | ~int | ~uint8 | ~uint16 | ~uint32 | ~uint64 | ~uint | ~uintptr
}
type ordered interface {
	integer | ~float32 | ~float64 | ~string
}

func out(tag string, a ...any) {
	fmt.Print(tag)
	for _, x := range a {
		if s, ok := x.(string); ok {
			fmt.Printf(" %q", s)
		} else {
			fmt.Printf(" %v", x)
		}
	}
	fmt.Println()
}

func tr[T any](tag string, x T) T {
	out(tag, x)
	return x
}

func id[T any](x T) T { return x }

func at[S ~[]E, E any](s S, i uint) (e E) {
	if len(s) > 0 {
		e = s[i%uint(len(s))]
	}
	return
}

func f2i(x float64) int {
	if x > -100000 && x < 100000 {
		return int(x)
	}
	return -7
}

func clip[S ~[]E, E any](s S) S { return s[:len(s):len(s)] }

func cut(s string) string {
	if len(s) > 24 {
		return s[:24]
	}
	return s
}

func try(tag string, f func()) {
	defer func() {
		if r := recover(); r != nil {
			_, re := r.(runtime.Error)
			out(tag+" panic", re, fmt.Sprint(r))
		}
	}()
	f()
	out(tag + " done")
}

func seq(tag string, n int) func(func(int) bool) {
	return func(yield func(int) bool) {
		defer out(tag + " end")
		for i := 0; i < n; i++ {
			if !yield(i) {
				out(tag+" stop", i)
				return
			}
		}
	}
}

func seq2[T any](xs ...T) func(func(int, T) bool) {
	return func(yield func(int, T) bool) {
		for i, x := range xs {
			if !yield(i, x) {
				return
			}
		}
	}
}
'''

# ------------------------------------------------------------------------------------------------------------------ types


class Ty:
    def __init__(self, k, s, **kw):
        self.k, self.s = k, s
        self.methods = []
        self.__dict__.update(kw)

    def __str__(self):
        return self.s


def ity(s, w, sg):
    return Ty("int", s, w=w, sg=sg, lo=-(1 << (w - 1)) if sg else 0, hi=(1 << (w - (1 if sg else 0))) - 1)


INTS = [ity("int8", 8, True), ity("int16", 16, True), ity("int32", 32, True), ity("int64", 64, True), ity("int", 64, True),
        ity("uint8", 8, False), ity("uint16", 16, False), ity("uint32", 32, False), ity("uint64", 64, False),
        ity("uint", 64, False), ity("uintptr", 64, False)]
I8, I16, I32, I64, INT, U8, U16, U32, U64, UINT, UPTR = INTS
F32, F64 = Ty("float", "float32", w=32), Ty("float", "float64", w=64)
C64, C128 = Ty("complex", "complex64"), Ty("complex", "complex128")
STR, BOOL = Ty("string", "string"), Ty("bool", "bool")
ANY = Ty("any", "any")


def Arr(n, e):
    return Ty("array", "[%d]%s" % (n, e), n=n, e=e)


def Sl(e):
    return Ty("slice", "[]%s" % e, e=e)


def Mp(k, e):
    return Ty("map", "map[%s]%s" % (k, e), key=k, e=e)


def Pt(e):
    return Ty("ptr", "*%s" % e, e=e)


def Fn(ps, rs):
    r = "" if not rs else " " + str(rs[0]) if len(rs) == 1 else " (" + ", ".join(map(str, rs)) + ")"
    return Ty("func", "func(%s)%s" % (", ".join(map(str, ps)), r), ps=ps, rs=rs)


def plain(t):
    """no reference inside: a copy is a copy; comparable, printable"""
    if t.k == "array":
        return plain(t.e)
    if t.k == "struct":
        return all(plain(f[1]) for f in t.fields)
    return t.k in ("int", "float", "complex", "string", "bool")


def printable(t):
    if t.k in ("array", "slice"):
        return printable(t.e)
    if t.k == "map":
        return t.key.k in ("int", "string") and printable(t.e)
    if t.k == "struct":
        return all(printable(f[1]) for f in t.fields)
    return t.k in ("int", "float", "complex", "string", "bool", "any")


def comparable(t):
    if t.k == "array":
        return comparable(t.e)
    if t.k == "struct":
        return all(comparable(f[1]) for f in t.fields)
    return t.k in ("int", "float", "complex", "string", "bool", "any", "ptr")


class E:
    """an expression: text, precedence (6 unary, 7 primary), whether Go's checker sees a constant"""

    __slots__ = ("s", "p", "c")

    def __init__(self, s, p=7, c=False):
        self.s, self.p, self.c = s, p, c


PREC = {"*": 5, "/": 5, "%": 5, "<<": 5, ">>": 5, "&": 5, "&^": 5, "+": 4, "-": 4, "|": 4, "^": 4, "==": 3, "!=": 3, "<": 3,
        "<=": 3, ">": 3, ">=": 3, "&&": 2, "||": 1}


class Var:
    def __init__(self, name, t, mut=True):
        self.name, self.t, self.mut = name, t, mut


class Func:
    def __init__(self, name, ps, rs, cost, pure=False, variadic=False):
        self.name, self.ps, self.rs, self.cost, self.pure, self.variadic = name, ps, rs, cost, pure, variadic


class Loop:
    def __init__(self, label, kind):
        self.label, self.kind, self.used = label, kind, False


STMTS = ["decl", "assign", "opassign", "tuple", "if", "for", "while", "rangeint", "rangecoll", "rangestr", "rangefunc", "switch",
         "typeswitch", "closure", "callfn", "slices", "maps", "panics", "goto", "consts", "embed", "methods", "ifaces", "generic",
         "defers", "recovers", "chans", "gosel", "order", "strings", "loopvars", "arrays", "ptrs", "builtins", "nan", "shifts", "ctrl",
         "itermis", "chain", "variadic", "conv", "gtypes", "localtypes",
         "verbs", "errtypes", "sorter", "mapvals", "rangemod", "complexes", "conc", "genmeth", "ifembed", "initswitch", "funcfields", "arrays2",
         "goexit", "strs2"]


class G:
    def __init__(self, seed):
        self.seed = seed
        self.r = random.Random(seed * 1000003 + 17)
        self.pre = "p%d_" % seed
        self.top = []  # top-level declarations, texts
        self.feat = {}
        self.n = 0
        self.points = 0
        self.scopes = []
        self.funcs = []
        self.types = []  # named value types
        self.loops = []
        self.res = None  # the function's result types, for return
        self.cost, self.mult = 0, 1
        self.pure = False
        self.depth = 0
        self.nodefer = False
        # swarm: each program leaves out about a third of the statement kinds
        self.w = {s: self.r.choice([0, 1, 1, 2, 3]) for s in STMTS}
        for s in ("decl", "assign", "if"):
            self.w[s] = max(self.w[s], 1)
        for s in FOCUS:
            self.w[s] = 8

    # -------------------------------------------------------------------------------------------------- small helpers
    def f(self, name):
        self.feat[name] = self.feat.get(name, 0) + 1

    def fresh(self, b="v"):
        self.n += 1
        return "%s%d" % (b, self.n)

    def tname(self, b="T"):
        self.n += 1
        return "%s%s%d" % (self.pre, b, self.n)

    def tag(self):
        self.points += 1
        return '"%d.%d"' % (self.seed, self.points)

    def ch(self, p):
        return self.r.random() < p

    def vars(self, pred=lambda v: True):
        d = {}
        for s in self.scopes:
            for v in s:
                d[v.name] = v
        return [v for v in d.values() if v.t.k != "const" and pred(v)]

    def of(self, t, mut=False):
        return self.vars(lambda v: v.t.s == t.s and (v.mut or not mut))

    def bind(self, name, t, mut=True):
        v = Var(name, t, mut)
        self.scopes[-1].append(v)
        return v

    # --------------------------------------------------------------------------------------------------------- types
    def scalar(self):
        r = self.r
        return r.choice([r.choice(INTS), r.choice(INTS), r.choice(INTS), INT, r.choice([F32, F64]), STR, BOOL])

    def rplain(self, d=2):
        r = self.r
        x = r.random()
        if d == 0 or x < 0.55:
            return self.scalar()
        nt = [t for t in self.types if plain(t)]
        if nt and x < 0.85:
            return r.choice(nt)
        return Arr(r.randint(1, 4), self.rplain(d - 1))

    def rtype(self, d=2):
        r = self.r
        x = r.random()
        if x < 0.6:
            return self.rplain(d)
        if x < 0.75:
            return Sl(self.rplain(1))
        if x < 0.85:
            return Mp(r.choice([INT, STR, r.choice(INTS), BOOL, Arr(2, U8)]), self.rplain(1))
        if x < 0.92:
            return ANY
        if self.types:
            return r.choice(self.types)
        return self.scalar()

    def mktype(self):
        r = self.r
        n = self.tname()
        if self.ch(0.35):
            b = r.choice(INTS + [STR, F64, F32])
            t = Ty(b.k, n, **{k: v for k, v in b.__dict__.items() if k not in ("k", "s", "methods")})
            self.top.append("type %s %s" % (n, b))
        else:
            fs = []
            for i in range(r.randint(1, 4)):
                fs.append(("F%d" % i, self.rplain(1) if self.ch(0.75) else self.rtype(1)))
            t = Ty("struct", n, fields=fs)
            self.top.append("type %s struct {\n%s}" % (n, "".join("\t%s %s\n" % (a, b) for a, b in fs)))
        self.types.append(t)
        return t

    # --------------------------------------------------------------------------------------------------- expressions
    def par(self, e, p):
        return e.s if e.p >= p else "(" + e.s + ")"

    def bin(self, op, a, b):
        p = PREC[op]
        if self.ch(0.15):
            return E("(" + self.par(a, p) + " " + op + " " + self.par(b, p + 1) + ")")
        return E(self.par(a, p) + " " + op + " " + self.par(b, p + 1), p)

    def nc(self, t, e):
        """e not a constant"""
        return E("id[%s](%s)" % (t, e.s)) if e.c else e

    def lit(self, t):
        r = self.r
        if t.k == "int":
            if getattr(t, "tp", False):
                return E("%s(%d)" % (t, r.randint(0, 127)))
            v = r.choice([0, 1, 2, 3, t.hi, t.lo, t.hi - 1, r.randint(max(t.lo, -100), min(t.hi, 100)), r.randint(t.lo, t.hi)])
            s = str(v)
            if v >= 0 and self.ch(0.15):
                s = r.choice(["0x%x", "0b%s", "0o%o"])
                s = s % (bin(v)[2:] if s[1] == "b" else v)
            elif 33 <= v < 127 and self.ch(0.3):
                s = "'\\''" if v == 39 else "'\\\\'" if v == 92 else "'%c'" % v
            return E("%s(%s)" % (t, s), 7, True)
        if t.k == "float":
            v = r.choice(["0", "1", "0.5", "-2.25", "3", "1e10", "0.1", "-7.75", "1e-3", "16777217", "0x1.8p1", "1.0000001", "-1e30"])
            return E("%s(%s)" % (t, v), 7, True)
        if t.k == "complex":
            return E("%s(complex(%d, %d))" % (t, r.randint(-9, 9), r.randint(-9, 9)), 7, True)
        if t.k == "string":
            return E("%s(%s)" % (t, self.strlit()) if t.s != "string" else self.strlit(), 7, True)
        if t.k == "bool":
            return E(r.choice(["true", "false"]), 7, True)
        raise Exception(t.k)

    def strlit(self):
        r = self.r
        parts = ["a", "bc", "xyz", "\\n", "\\t", "\\\"", "é", "世", "\\xff", "\\xc3", "\\xe4\\xb8", "\\U0001F600", "\\x00", "0", "\\u00e9", "\\xed\\xa0\\x80", " "]
        return '"' + "".join(r.choice(parts) for _ in range(r.randint(0, 4))) + '"'

    def paths(self, t, mut=False):
        """the places of type t in reach: texts (reads never panic)"""
        res = []
        for v in self.vars(lambda v: v.mut or not mut):
            self.path1(v.name, v.t, t, res, 2)
        return res

    def path1(self, s, vt, t, res, d):
        if vt.s == t.s:
            res.append(s)
        if d == 0:
            return
        if vt.k == "struct":
            for n, ft in vt.fields:
                self.path1(s + "." + n, ft, t, res, d - 1)
        elif vt.k == "array" and vt.n:
            i = self.r.randrange(vt.n)
            self.path1("%s[%s]" % (s, i if self.ch(0.5) else self.idx(vt.n)), vt.e, t, res, d - 1)
        elif vt.k == "ptr":
            if vt.e.k == "struct":
                for n, ft in vt.e.fields:
                    self.path1(s + "." + n, ft, t, res, d - 1)
            self.path1("(*%s)" % s, vt.e, t, res, d - 1)

    def idx(self, n):
        vs = [v for v in self.vars(lambda v: v.t.k == "int" and not getattr(v.t, "tp", False))]
        if not vs:
            return str(self.r.randrange(n))
        v = self.r.choice(vs)
        if v.t.sg:
            return "uint(%s)%%%d" % (v.name, n)
        return "%s%%%d" % (v.name, n)

    def ex(self, t, d=3):
        r = self.r
        if d <= 0 or self.ch(0.12):
            ps = self.paths(t)
            if ps and self.ch(0.8):
                return E(r.choice(ps))
            return self.leaf(t)
        if self.ch(0.25):
            ps = self.paths(t)
            if ps:
                return E(r.choice(ps))
        # what any type has
        x = r.random()
        if x < 0.06:
            fs = [f for f in self.funcs if f.pure and len(f.rs) == 1 and f.rs[0].s == t.s and f.cost * self.mult < 600]
            if fs:
                return self.callpure(r.choice(fs), d)
        elif x < 0.09 and not self.pure:
            if printable(t):
                self.f("traced-call")
                return E("tr(%s, %s)" % (self.tag(), self.nc(t, self.ex(t, d - 1)).s if t.k != "any" else self.ex(t, d - 1).s if False else "id[%s](%s)" % (t, self.ex(t, d - 1).s)))
        elif x < 0.11:
            self.f("func-lit-call")
            c = self.ex(BOOL, d - 1)
            return E("func() %s { if %s { return %s }; return %s }()" % (t, c.s, self.ex(t, d - 1).s, self.ex(t, d - 1).s))
        elif x < 0.13 and t.k != "any" and not getattr(t, "tp", False):
            self.f("assert-ok")
            return E("any(%s).(%s)" % (self.conv(t, self.ex(t, d - 1)), t))
        elif x < 0.15 and t.k != "any":
            n = r.randint(2, 3)
            self.f("array-lit-index")
            return E("[...]%s{%s}[%s]" % (t, ", ".join(self.ex(t, d - 1).s for _ in range(n)), self.idx(n)))
        elif x < 0.18:
            vs = self.vars(lambda v: v.t.k == "slice" and v.t.e.s == t.s)
            if vs:
                self.f("slice-read")
                return E("at(%s, %s)" % (r.choice(vs).name, self.nc(UINT, self.ex(UINT, 1)).s))
        elif x < 0.21:
            vs = self.vars(lambda v: v.t.k == "map" and v.t.e.s == t.s)
            if vs:
                v = r.choice(vs)
                self.f("map-read")
                return E("%s[%s]" % (v.name, self.ex(v.t.key, 1).s))
        return getattr(self, "ex_" + t.k)(t, d)

    def conv(self, t, e):
        return "%s(%s)" % (t if t.s[0] not in "*[<f" or t.s.startswith("float") else "(%s)" % t, e.s)

    def leaf(self, t):
        if t.k in ("int", "float", "complex", "string", "bool"):
            return self.lit(t)
        return getattr(self, "ex_" + t.k)(t, 0)

    def callpure(self, f, d):
        self.cost += f.cost * self.mult
        self.f("pure-call")
        return E("%s(%s)" % (f.name, ", ".join(self.ex(p, d - 1).s for p in f.ps)))

    def two(self, t, d):
        a, b = self.ex(t, d - 1), self.ex(t, d - 1)
        if a.c and b.c:
            a = self.nc(t, a)
        return a, b

    def ex_int(self, t, d):
        r = self.r
        k = r.random()
        tp = getattr(t, "tp", False)
        if k < 0.4:
            a, b = self.two(t, d)
            op = r.choice(["+", "-", "*", "&", "|", "^", "&^"])
            self.f("int " + op)
            return self.bin(op, a, b)
        if k < 0.5:
            a, b = self.two(t, d)
            self.f("int-div")
            op = r.choice(["/", "%"])
            if tp or self.ch(0.5):
                return self.bin(op, self.nc(t, a), E("(%s | 1)" % self.par(self.nc(t, b), 4)))
            v = r.choice([1, 2, 3, 7, 10, 16, 100, t.hi, -1 if t.sg else 5, t.lo if t.lo else 9])
            return self.bin(op, self.nc(t, a), E(str(v) if v >= 0 else "(%d)" % v, 7, True))
        if k < 0.64:
            self.f("shift")
            a = self.nc(t, self.ex(t, d - 1))
            op = r.choice(["<<", ">>"])
            z = r.random()
            if z < 0.3:
                c = E(str(r.choice([0, 1, 3, 7, 8, 15, 31, 32, 63, 64, 65, 200])))
            elif z < 0.65:
                ct = r.choice([U8, U16, U32, U64, UINT])
                c = self.nc(ct, self.ex(ct, d - 1))
                if self.ch(0.6):
                    c = E("(%s & 71)" % self.par(c, 5))
            else:
                ct = r.choice([I8, I16, I32, I64, INT])
                c = E("(%s & %d)" % (self.par(self.nc(ct, self.ex(ct, d - 1)), 5), r.choice([7, 63, 127])))
            return self.bin(op, a, c)
        if k < 0.7:
            self.f("int-unary")
            return E(r.choice(["-", "^", "+"]) + self.par(self.nc(t, self.ex(t, d - 1)), 7), 6)
        if k < 0.84:
            o = r.choice(INTS + [x for x in self.types if x.k == "int"])
            self.f("int-conv")
            return E("%s(%s)" % (t, self.nc(o, self.ex(o, d - 1)).s))
        if k < 0.88:
            self.f("len")
            return E("%s(len(%s))" % (t, self.nc(STR, self.ex(STR, d - 1)).s))
        if k < 0.91 and (t.k == "int" and not tp and t.sg):
            self.f("float-to-int")
            return E("%s(f2i(%s))" % (t, self.ex(F64, d - 1).s))
        if k < 0.95:
            self.f("min-max")
            a, b = self.two(t, d)
            return E("%s(%s)" % (r.choice(["min", "max"]), ", ".join(x.s for x in [self.nc(t, a), b] + ([self.ex(t, 1)] if self.ch(0.3) else []))))
        if not tp:
            self.f("untyped-shift")
            return E("%s(1<<(%s&%d))" % (t, self.par(self.nc(UINT, self.ex(UINT, d - 1)), 5), r.choice([7, 63])))
        return self.lit(t)

    def ex_float(self, t, d):
        r = self.r
        k = r.random()
        if k < 0.6:
            a, b = self.two(t, d)
            op = r.choice("+-*/")
            self.f(t.s[:7] + " " + op if t.s.startswith("float") else "named-float")
            if op == "/":
                b = self.nc(t, b)
            e = self.bin(op, a, b)
            return E("%s(%s)" % (t, e.s))
        if k < 0.75:
            o = r.choice(INTS)
            self.f("int-to-float")
            return E("%s(%s)" % (t, self.nc(o, self.ex(o, d - 1)).s))
        if k < 0.85:
            o = r.choice([F32, F64])
            self.f("float-conv")
            return E("%s(%s)" % (t, self.nc(o, self.ex(o, d - 1)).s))
        if k < 0.92:
            return E("-" + self.par(self.nc(t, self.ex(t, d - 1)), 7), 6)
        a, b = self.two(t, d)
        self.f("min-max")
        return E("%s(%s, %s)" % (r.choice(["min", "max"]), self.nc(t, a).s, b.s))

    def ex_complex(self, t, d):
        a, b = self.two(t, d)
        self.f("complex")
        return self.bin(self.r.choice("+-"), self.nc(t, a), b)

    def ex_string(self, t, d):
        r = self.r
        k = r.random()
        if k < 0.35:
            a, b = self.two(t, d)
            self.f("concat")
            return E("%s(cut(string(%s)))" % (t, self.bin("+", a, b).s))
        if k < 0.5:
            self.f("string-of-rune")
            return E("%s(rune(%s))" % (t, self.nc(I32, self.ex(I32, d - 1)).s) if self.ch(0.5) else "%s(rune(%d))" % (t, r.choice([65, 0x4e16, 0xd800, -1, 0x110000, 0x1f600])))
        if k < 0.65:
            self.f("string-bytes-runes")
            return E("%s([]%s(%s))" % (t, r.choice(["byte", "rune"]), self.nc(STR, self.ex(STR, d - 1)).s))
        if k < 0.75:
            v = self.fresh("s")
            self.f("string-slice")
            return E("%s(func(%s string, n uint) string { return %s[n%%uint(len(%s)+1):] }(%s, %s))" % (t, v, v, v, self.ex(STR, d - 1).s, self.nc(UINT, self.ex(UINT, d - 1)).s))
        if k < 0.85:
            self.f("sprint")
            u = self.scalar()
            return E("%s(cut(fmt.Sprint(%s)))" % (t, self.ex(u, d - 1).s))
        return self.lit(t)

    def ex_bool(self, t, d):
        r = self.r
        k = r.random()
        if k < 0.6:
            u = self.rplain(1) if self.ch(0.7) else r.choice([ANY, self.scalar()])
            a, b = self.ex(u, d - 1), self.ex(u, d - 1)
            if u.k in ("int", "float", "string"):
                self.f("compare")
                if a.c and b.c:
                    a = self.nc(u, a)
                return self.bin(r.choice(["==", "!=", "<", "<=", ">", ">="]), a, b)
            self.f("compare-" + u.k)
            if u.k in ("array", "struct", "any"):  # (a literal in a header must be parenthesized)
                return self.bin(r.choice(["==", "!="]), E("(%s)" % a.s), E("(%s)" % b.s))
            return E("(%s %s %s)" % (self.par(a, 4), r.choice(["==", "!="]), self.par(b, 4)))
        if k < 0.85:
            self.f("and-or")
            a, b = self.ex(BOOL, d - 1), self.ex(BOOL, d - 1)
            return self.bin(r.choice(["&&", "||"]), a, b)
        self.f("not")
        return E("!" + self.par(self.ex(BOOL, d - 1), 7), 6)

    def ex_array(self, t, d):
        r = self.r
        if self.ch(0.2) and t.n > 1:
            i = r.randrange(t.n)
            self.f("keyed-array-lit")
            return E("(%s{%d: %s})" % (t, i, self.ex(t.e, d - 1).s))
        n = r.randint(0, t.n)
        self.f("array-lit")
        return E("(%s{%s})" % (t, ", ".join(self.ex(t.e, d - 1).s for _ in range(n))))

    def ex_struct(self, t, d):
        self.f("struct-lit")
        if self.ch(0.5):
            return E("(%s{%s})" % (t, ", ".join(self.ex(ft, d - 1).s for _, ft in t.fields)))
        fs = [f for f in t.fields if self.ch(0.7)]
        self.r.shuffle(fs)
        return E("(%s{%s})" % (t, ", ".join("%s: %s" % (n, self.ex(ft, d - 1).s) for n, ft in fs)))

    def ex_slice(self, t, d):
        self.f("slice-lit")
        if self.ch(0.15):
            return E("(%s)(nil)" % t)
        return E("(%s{%s})" % (t, ", ".join(self.ex(t.e, d - 1).s for _ in range(self.r.randint(0, 4)))))

    def keys(self, t, n):
        """n distinct keys (constants or literals) of type t"""
        r, res = self.r, []
        if t.k == "int":
            for v in r.sample(range(0, 60), n):
                res.append(str(v))
        elif t.k == "string":
            res = ['"%s"' % s for s in r.sample(["", "a", "b", "ab", "é", "zz", "k1", "\\xff"], n)]
        elif t.k == "bool":
            res = ["true", "false"][:n]
        elif t.k == "array":
            res = ["%s{%d, %d}" % (t, i, r.randint(0, 5)) for i in range(n)]
        return res

    def ex_map(self, t, d):
        self.f("map-lit")
        ks = self.keys(t.key, self.r.randint(0, 3))
        return E("(%s{%s})" % (t, ", ".join("%s: %s" % (k, self.ex(t.e, d - 1).s) for k in ks)))

    def ex_any(self, t, d):
        r = self.r
        self.f("box")
        if self.ch(0.1):
            return E("any(nil)")
        u = self.rplain(1)
        return E("any(%s)" % self.conv(u, self.ex(u, d - 1)))

    def ex_ptr(self, t, d):
        vs = self.of(t.e, True)
        if vs and self.ch(0.7):
            self.f("address-of")
            return E("&" + self.r.choice(vs).name, 6)
        if t.e.k in ("struct", "array"):
            return E("&" + self.ex(t.e, 0).s if False else "ptrto(%s)" % self.ex(t.e, d - 1).s)
        return E("ptrto(%s)" % self.conv(t.e, self.ex(t.e, d - 1)))

    # ---------------------------------------------------------------------------------------------------- statements
    def block(self, n, extra=()):
        """n statements in a scope of their own"""
        self.scopes.append([Var(*x) for x in extra])
        self.depth += 1
        res = []
        for _ in range(n):
            res += self.stmt()
        self.depth -= 1
        self.scopes.pop()
        return res

    def stmt(self):
        self.cost += self.mult
        if self.cost > 2500:
            return self.s_assign()
        deep = self.depth >= 3
        ks, ws = [], []
        for k, w in self.w.items():
            if not w:
                continue
            if self.pure and k not in ("decl", "assign", "opassign", "tuple", "if", "for", "while", "rangeint", "rangecoll", "rangestr", "switch", "ctrl", "goto"):
                continue
            if deep and k not in ("decl", "assign", "opassign", "tuple", "ctrl", "callfn", "panics", "slices", "maps"):
                continue
            if self.mult > 20 and k not in ("decl", "assign", "opassign", "tuple", "ctrl", "if", "switch"):
                continue
            base = {"decl": 3, "assign": 4, "opassign": 3, "if": 2, "ctrl": 2, "callfn": 2, "closure": 2}.get(k, 1)
            ks.append(k)
            ws.append(w * base)
        k = self.r.choices(ks, ws)[0]
        return getattr(self, "s_" + k)()

    def show(self, *vs):
        if self.pure:
            return []
        return ["out(%s, %s)" % (self.tag(), ", ".join(vs))] if vs else []

    def showvars(self, n=3):
        vs = self.vars(lambda v: printable(v.t))
        self.r.shuffle(vs)
        return self.show(*[v.name for v in vs[:n]])

    def s_decl(self):
        r = self.r
        t = self.rplain() if self.pure else self.rtype()
        if not self.pure and self.ch(0.12):
            t = Pt(self.rplain(1))
        e = self.ex(t)
        outer = [v.name for s in self.scopes[:-1] for v in s if v.name[0] == "v"]
        here = {v.name for v in self.scopes[-1]}
        n = self.fresh()
        if outer and self.ch(0.2):
            c = r.choice(outer)
            if c not in here:
                n = c
                self.f("shadow")
        k = r.random()
        if k < 0.5:
            s = "%s := %s" % (n, self.conv(t, e) if t.k in ("int", "float", "string", "any", "complex") else e.s)
        elif k < 0.85:
            s = "var %s %s = %s" % (n, t, e.s)
        elif t.k not in ("ptr",):
            s = "var %s %s" % (n, t)
        else:
            s = "var %s %s = %s" % (n, t, e.s)
        self.bind(n, t)
        return [s, "_ = " + n]

    def lval(self, t=None):
        """(text, type) of a place that takes a write without a panic, or None"""
        for _ in range(4):
            vs = self.vars(lambda v: v.mut and v.t.k not in ("ptr", "func"))
            if not vs and not t:
                return None
            tt = t or self.r.choice(self.subtypes(self.r.choice(vs).t))
            ps = [p for p in self.paths(tt, True)]
            if ps:
                return self.r.choice(ps), tt
        return None

    def subtypes(self, t):
        res = [t]
        if t.k == "struct":
            for _, f in t.fields:
                res += self.subtypes(f)
        elif t.k == "array":
            res += self.subtypes(t.e)
        return res

    def s_assign(self):
        l = self.lval()
        if not l:
            return []
        return ["%s = %s" % (l[0], self.ex(l[1]).s)]

    def s_opassign(self):
        ts = [v.t for v in self.vars(lambda v: v.mut)]
        ts = [u for t in ts for u in self.subtypes(t) if u.k in ("int", "float", "string")]
        if not ts:
            return []
        t = self.r.choice(ts)
        l = self.lval(t)
        if not l:
            return []
        self.f("op-assign")
        if t.k == "int":
            if self.ch(0.3):
                return [l[0] + self.r.choice(["++", "--"])]
            if self.ch(0.2):
                return ["%s %s= %s" % (l[0], self.r.choice(["<<", ">>"]), self.nc(U8, self.ex(U8, 2)).s)]
            if self.ch(0.2):
                return ["%s %s= %s | 1" % (l[0], self.r.choice("/%"), self.par(self.nc(t, self.ex(t, 2)), 4))]
            return ["%s %s= %s" % (l[0], self.r.choice(["+", "-", "*", "&", "|", "^", "&^"]), self.ex(t, 2).s)]
        if t.k == "string":
            return ["%s += %s" % (l[0], self.ex(t, 1).s), "%s = %s(cut(string(%s)))" % (l[0], t, l[0])]
        return ["%s %s= %s" % (l[0], self.r.choice("+-*"), self.ex(t, 2).s)]

    def s_tuple(self):
        a, b = self.lval(), None
        if not a:
            return []
        b = self.lval(a[1]) if self.ch(0.5) else self.lval()
        if not b:
            return []
        self.f("tuple-assign")
        if a[1].s == b[1].s and self.ch(0.6):
            return ["%s, %s = %s, %s" % (a[0], b[0], b[0], a[0])]
        return ["%s, %s = %s, %s" % (a[0], b[0], self.ex(a[1], 2).s, self.ex(b[1], 2).s)]

    def s_if(self):
        self.f("if")
        init = ""
        extra = []
        if self.ch(0.25):
            n, t = self.fresh(), self.scalar()
            init = "%s := %s; " % (n, self.conv(t, self.ex(t, 2)))
            extra = [(n, t)]
        self.scopes.append([Var(*x) for x in extra])
        c = self.ex(BOOL, 2)
        s = ["if %s%s {" % (init, ("%s == %s && (%s)" % (extra[0][0], extra[0][0], c.s)) if extra else "(%s)" % c.s if "{" in c.s else c.s)] + self.block(self.r.randint(1, 3))
        while self.ch(0.25):
            s += ["} else if (%s) {" % self.ex(BOOL, 2).s] + self.block(self.r.randint(1, 2))
        if self.ch(0.5):
            s += ["} else {"] + self.block(self.r.randint(1, 3))
        self.scopes.pop()
        return s + ["}"]

    def loop(self, head, n, body, extra=(), kind="for", pre=(), post=()):
        lab = self.fresh("L")
        lp = Loop(lab, kind)
        self.loops.append(lp)
        self.mult *= max(n, 1)
        b = self.block(body, extra)
        self.mult //= max(n, 1)
        self.loops.pop()
        s = [head + " {"] + list(pre) + b + list(post) + ["}"]
        return ([lab + ":"] if lp.used else []) + s

    def s_ctrl(self):
        """break, continue (labelled or not) or return, under a condition"""
        c = self.ex(BOOL, 2).s
        ks = []
        if self.loops:
            ks += ["brk", "cont", "lbrk", "lcont"]
        if self.res is not None and self.depth:
            ks += ["ret"]
        if not ks:
            return []
        k = self.r.choice(ks)
        if k == "ret":
            self.f("return-in-" + (self.loops[-1].kind if self.loops else "block"))
            a = "return " + ", ".join(self.ex(t, 2).s for t in self.res)
        elif k in ("brk", "cont"):
            if k == "brk" and self.loops[-1].kind == "switch":
                a = "break"
                self.f("break-switch")
            else:
                lp = [x for x in self.loops if x.kind != "switch"]
                if not lp:
                    return []
                a = {"brk": "break", "cont": "continue"}[k]
                self.f(a + "-in-" + lp[-1].kind)
        else:
            lp = [x for x in self.loops if x.kind != "switch"]
            if not lp:
                return []
            lp = self.r.choice(lp)
            lp.used = True
            a = {"lbrk": "break ", "lcont": "continue "}[k] + lp.label
            self.f("labelled-" + a.split()[0] + "-" + lp.kind)
        return ["if (%s) {" % c, a.rstrip(), "}"]

    def s_for(self):
        self.f("for")
        n, k = self.fresh(), self.r.randint(1, 5)
        t = self.r.choice([INT, INT, U8, I64])
        if self.ch(0.2):
            m = self.fresh()
            return self.loop("for %s, %s := %s(0), %s(%d); %s < %s; %s, %s = %s+1, %s-1" % (n, m, t, t, k * 2, n, m, n, m, n, m), k,
                             self.r.randint(1, 3), [(n, t, False), (m, t, False)])
        return self.loop("for %s := %s(0); %s < %d; %s++" % (n, t, n, k, n), k, self.r.randint(1, 3), [(n, t, False)])

    def s_while(self):
        self.f("while")
        n, k = self.fresh("w"), self.r.randint(1, 5)
        if self.ch(0.5):
            return ["%s := 0" % n] + self.loop("for %s < %d" % (n, k), k, self.r.randint(1, 3), pre=["%s++" % n], extra=[(n, INT, False)])
        return ["%s := 0" % n] + self.loop("for", k, self.r.randint(1, 3), pre=["%s++" % n, "if %s > %d {" % (n, k), "break", "}"], extra=[(n, INT, False)])

    def s_rangeint(self):
        k = self.r.randint(0, 5)
        self.f("range-int")
        t = self.r.choice([INT, U8, I32, I64])
        n = self.fresh()
        x = self.r.random()
        if x < 0.15:
            return self.loop("for range %d" % k, k, self.r.randint(1, 2))
        if x < 0.5:
            return self.loop("for %s := range %s(%d)" % (n, t, k), k, self.r.randint(1, 3), [(n, t)], pre=["_ = " + n])
        vs = self.vars(lambda v: v.t.k == "int" and v.t.sg and v.mut and not getattr(v.t, "tp", False))
        if vs and x < 0.75:
            v = self.r.choice(vs)
            self.f("range-int-var")
            return self.loop("for %s := range %s & 3" % (n, v.name), 3, self.r.randint(1, 3), [(n, v.t)], pre=["_ = " + n])
        if vs:
            v = self.r.choice(vs)
            self.f("range-int-assigned")
            return self.loop("for %s = range %s(%d)" % (v.name, v.t, k), k, self.r.randint(1, 2))
        return self.loop("for %s := range %d" % (n, k), k, self.r.randint(1, 3), [(n, INT)], pre=["_ = " + n])

    def s_rangecoll(self):
        vs = self.vars(lambda v: v.t.k in ("array", "slice") or (v.t.k == "ptr" and v.t.e.k == "array"))
        if self.pure:
            vs = [v for v in vs if v.t.k == "array"]
        if not vs:
            return []
        v = self.r.choice(vs)
        at = v.t.e if v.t.k == "ptr" else v.t
        k = at.n if at.k == "array" else 4
        i, x = self.fresh(), self.fresh()
        self.f("range-" + v.t.k)
        z = self.r.random()
        if z < 0.2:
            return self.loop("for %s := range %s" % (i, v.name), k, self.r.randint(1, 3), [(i, INT)], pre=["_ = " + i])
        if z < 0.7:
            return self.loop("for %s, %s := range %s" % (i, x, v.name), k, self.r.randint(1, 3), [(i, INT), (x, at.e)], pre=["_, _ = %s, %s" % (i, x)])
        return self.loop("for _, %s := range %s" % (x, v.name), k, self.r.randint(1, 3), [(x, at.e)], pre=["_ = " + x])

    def s_rangestr(self):
        self.f("range-string")
        i, x = self.fresh(), self.fresh()
        return self.loop("for %s, %s := range %s" % (i, x, self.ex(STR, 2).s), 6, self.r.randint(1, 2), [(i, INT), (x, I32)],
                         pre=(["_, _ = %s, %s" % (i, x)] if self.pure else ["out(%s, %s, %s)" % (self.tag(), i, x)]))

    def s_rangefunc(self):
        i, x = self.fresh(), self.fresh()
        k = self.r.randint(0, 4)
        z = self.r.random()
        d = []
        if self.ch(0.3) and not self.nodefer:
            self.f("defer-in-range-func")
            d = ["defer out(%s, %s)" % (self.tag(), i)]
        if z < 0.5:
            self.f("range-func")
            return self.loop("for %s := range seq(%s, %d)" % (i, self.tag(), k), k, self.r.randint(1, 3), [(i, INT)], "rangefunc", pre=["_ = " + i] + d)
        if z < 0.85:
            t = self.rplain(1)
            self.f("range-func2")
            return self.loop("for %s, %s := range seq2[%s](%s)" % (i, x, t, ", ".join(self.ex(t, 1).s for _ in range(k))), k, self.r.randint(1, 3),
                             [(i, INT), (x, t)], "rangefunc", pre=["_, _ = %s, %s" % (i, x)] + d)
        self.f("range-func0")
        c = self.fresh("n")
        return self.loop("for range func(yield func() bool) { for %s := 0; %s < %d && yield(); %s++ { } }" % (c, c, k, c), k, self.r.randint(1, 2), [], "rangefunc")

    def s_switch(self):
        r = self.r
        lp = Loop("", "switch")
        self.loops.append(lp)
        z = r.random()
        n = r.randint(1, 4)
        s, res = [], []
        if z < 0.6:
            t = r.choice([STR, r.choice(INTS), INT])
            self.f("switch-tag")
            e = self.nc(t, self.ex(t, 2))
            if t.k == "int" and self.ch(0.7):
                e = E("(%s & 3)" % self.par(e, 5))
                ks = [str(i) for i in range(4)]
            elif t.k == "int":
                ks = self.keys(t, 5)
            else:
                ks = self.keys(t, 6)
            r.shuffle(ks)
            init = ""
            if self.ch(0.2):
                init = "_ = %s; " % self.nc(INT, self.ex(INT, 1)).s
            res = ["switch %s%s {" % (init, "(%s)" % e.s)]
            for i in range(n):
                if not ks:
                    break
                c = [ks.pop()] + ([ks.pop()] if ks and self.ch(0.3) else [])
                if self.ch(0.15):
                    c.append(self.nc(t, self.ex(t, 1)).s)
                res += ["case %s:" % ", ".join(c)] + self.block(r.randint(0, 2))
                s.append(len(res))
        else:
            self.f("switch-true")
            res = ["switch {"]
            for i in range(n):
                res += ["case %s:" % self.nc(BOOL, self.ex(BOOL, 2)).s] + self.block(r.randint(0, 2))
                s.append(len(res))
        if self.ch(0.6):
            res += ["default:"] + self.block(r.randint(1, 2))
            s.append(len(res))
        # fallthrough at the end of a clause that is not the last
        for p in reversed(s[:-1]):
            if self.ch(0.2):
                self.f("fallthrough")
                res.insert(p, "fallthrough")
        self.loops.pop()
        return res + ["}"]

    def s_typeswitch(self):
        r = self.r
        self.f("type-switch")
        ts, seen = [], set()
        for _ in range(r.randint(1, 4)):
            t = self.rtype(1)
            if t.k != "any" and t.s not in seen:
                seen.add(t.s)
                ts.append(t)
        x = self.fresh("x")
        res = ["switch %s := %s.(type) {" % (x, self.ex(ANY, 2).s if self.ch(0.6) or not ts else "any(%s)" % self.conv(ts[-1], self.ex(ts[-1], 1)))]
        lp = Loop("", "switch")
        self.loops.append(lp)
        while ts:
            t = ts.pop()
            if ts and self.ch(0.25):
                u = ts.pop()
                res += ["case %s, %s:" % (t, u), "out(%s, %s)" % (self.tag(), x)] + self.block(1)
            else:
                res += ["case %s:" % t, "_ = " + x] + (["out(%s, %s)" % (self.tag(), x)] if printable(t) else []) + self.block(r.randint(0, 1), [(x, t)])
        if self.ch(0.5):
            res += ["case nil:", "out(%s, %s)" % (self.tag(), x)]
        res += ["default:", 'out(%s, fmt.Sprintf("%%T", %s))' % (self.tag(), x)]
        self.loops.pop()
        return res + ["}"]

    def body(self, ps, rs, n, named=None, pure=False, extra=(), keep=True):
        """a function's body: its own scope (keep: the outer variables stay in reach, captured)"""
        save = self.scopes, self.loops, self.res, self.depth, self.pure
        if not keep:
            self.scopes = []
        self.scopes = self.scopes + [[Var(a, b) for a, b in ps] + [Var(*x) for x in extra] + ([Var(a, b) for a, b in named] if named else [])]
        self.loops, self.res, self.depth, self.pure = [], rs, self.depth + 1 if keep else 0, pure or self.pure
        res = []
        for _ in range(n):
            res += self.stmt()
        if rs:
            if named and self.ch(0.5):
                res += ["return"]
            else:
                res += ["return " + ", ".join(self.ex(t, 2).s for t in rs)]
        self.scopes, self.loops, self.res, self.depth, self.pure = save
        return res

    def s_closure(self):
        r = self.r
        t = self.rplain(1)
        ps = [(self.fresh("a"), self.rplain(1)) for _ in range(r.randint(0, 2))]
        n = self.fresh("f")
        c0, m0 = self.cost, self.mult
        self.f("closure")
        b = self.body(ps, [t], r.randint(1, 3))
        cost = (self.cost - c0) // m0 + 1
        s = ["%s := func(%s) %s {" % (n, ", ".join("%s %s" % p for p in ps), t)] + b + ["}"]
        for _ in range(r.randint(1, 2)):
            self.cost += cost * self.mult
            v = self.fresh()
            s += ["%s := %s(%s)" % (v, n, ", ".join(self.ex(p[1], 2).s for p in ps)), "_ = " + v]
            self.bind(v, t)
            s += self.show(v)
        return s

    def s_callfn(self):
        fs = [f for f in self.funcs if not f.pure and f.cost * self.mult < 800]
        if not fs:
            return []
        f = self.r.choice(fs)
        self.cost += f.cost * self.mult
        self.f("call")
        vs = [self.fresh() for _ in f.rs]
        c = "%s(%s)" % (f.name, ", ".join(self.ex(p, 2).s for p in f.ps))
        if not vs:
            return [c]
        s = ["%s := %s" % (", ".join(vs), c), "%s = %s" % (", ".join("_" for _ in vs), ", ".join(vs))]
        for v, t in zip(vs, f.rs):
            self.bind(v, t)
        return s + self.show(*[v for v, t in zip(vs, f.rs) if printable(t)])

    # ----------------------------------------------------------------------------------------------- the feature snippets
    def s_slices(self):
        r = self.r
        t = self.rplain(1)
        a, b, c = self.fresh("s"), self.fresh("s"), self.fresh("s")
        n = r.randint(3, 6)
        s = ["%s := []%s{%s}" % (a, t, ", ".join(self.ex(t, 1).s for _ in range(n)))]
        i = r.randint(0, n)
        j = r.randint(i, n)
        if self.ch(0.5):
            k = r.randint(j, n)
            self.f("three-index-slice")
            s += ["%s := %s[%d:%d:%d]" % (b, a, i, j, k)]
        else:
            self.f("slice-shares")
            s += ["%s := %s[%s:%s]" % (b, a, i if i or self.ch(0.5) else "", j)]
        s += self.show(b, "len(%s)" % b, "cap(%s)" % b)
        for _ in range(r.randint(1, 3)):
            z = r.random()
            if z < 0.35:
                self.f("append")
                m = r.randint(1, 3)
                s += ["%s := cap(%s)" % (self.fresh("c"), b)]
                cv = "c%d" % self.n
                s += ["%s = append(%s, %s)" % (b, b, ", ".join(self.ex(t, 1).s for _ in range(m))), "if len(%s) > %s {" % (b, cv), "%s = clip(%s)" % (b, b), "}"]
            elif z < 0.55:
                self.f("copy-overlap")
                x, y = sorted([r.randint(0, n), r.randint(0, n)])
                if self.ch(0.5):
                    x, y = y, x
                s += self.show("copy(%s[%d:], %s[%d:])" % (a, x, a, y))
            elif z < 0.7:
                self.f("append-spread")
                s += ["%s = clip(append(%s, %s...))" % (b, "clip(%s)" % b, a)]
            elif z < 0.85:
                self.f("slice-to-array")
                k = r.randint(0, 3)
                s += ["%s[%d] = %s" % (a, r.randrange(n), self.ex(t, 1).s)] + self.show("[%d]%s(%s[:%d])" % (k, t, a, k), "*(*[%d]%s)(%s)" % (k, t, a))
            else:
                self.f("clear")
                s += ["clear(%s[%d:])" % (a, r.randint(0, n))]
        s += self.show(a, b, "len(%s)" % b, "cap(%s)" % b)
        s += ["%s := append([]%s(nil), %s...)" % (c, t, b), "_ = " + c]
        self.bind(a, Sl(t), False)
        if self.ch(0.4):
            x = self.fresh("s")
            s += ["%s := make([][]%s, %d)" % (x, t, r.randint(1, 3)), "for i := range %s {" % x, "%s[i] = append(%s[i], %s...)" % (x, x, a), "%s[i][i] = %s" % (x, self.ex(t, 1).s), "}"] + self.show(x)
            self.f("slice-of-slices")
        return s

    def s_maps(self):
        r = self.r
        vt = self.rplain(1)
        kt = r.choice([INT, STR, r.choice(INTS), Arr(2, U8)])
        m = self.fresh("m")
        self.f("map-ops")
        ks = self.keys(kt, 4)
        s = ["%s := map[%s]%s{%s}" % (m, kt, vt, ", ".join("%s: %s" % (k, self.ex(vt, 1).s) for k in ks[:2]))]
        for _ in range(r.randint(1, 4)):
            z = r.random()
            if z < 0.4:
                s += ["%s[%s] = %s" % (m, r.choice(ks), self.ex(vt, 2).s)]
            elif z < 0.6:
                s += ["delete(%s, %s)" % (m, r.choice(ks))]
            elif z < 0.85:
                x, o = self.fresh(), self.fresh()
                s += ["%s, %s := %s[%s]" % (x, o, m, r.choice(ks))] + self.show(x, o)
                self.bind(x, vt)
                self.bind(o, BOOL)
            elif vt.k == "int":
                s += ["%s[%s] %s= %s" % (m, r.choice(ks), r.choice("+-*^"), self.ex(vt, 1).s), "%s[%s]++" % (m, r.choice(ks))]
                self.f("map-op-assign")
        x = self.fresh("n")
        s += self.show("len(%s)" % m) + (self.show(m) if kt.k in ("int", "string") else [])
        s += ["%s := 0" % x, "for k, v := range %s {" % m, "_, _ = k, v", "%s += len(fmt.Sprint(k, v))" % x] + (["delete(%s, k)" % m] if self.ch(0.4) else []) + ["}"] + self.show(x, "len(%s)" % m)
        if self.ch(0.2):
            s += ["clear(%s)" % m] + self.show("len(%s)" % m)
            self.f("clear")
        return s

    def s_nan(self):
        m, n = self.fresh("m"), self.fresh("n")
        ft = self.r.choice([F64, F32])
        self.f("map-nan")
        s = ["%s := map[%s]int{}" % (m, ft), "%s := %s(math.NaN())" % (n, ft), "%s[%s] = 1" % (m, n), "%s[%s] = 2" % (m, n), "%s[0] = %s" % (m, self.ex(INT, 1).s),
             "%s[%s(math.Copysign(0, -1))]++" % (m, ft), "delete(%s, %s)" % (m, n)]
        x = self.fresh("n")
        s += ["%s := 0" % x, "for k, v := range %s {" % m, "if k != k {", "%s += v" % x, "}", "}"]
        o = self.fresh("o")
        s += ["_, %s := %s[%s]" % (o, m, n)] + self.show("len(%s)" % m, x, o, "%s[0]" % m)
        if self.ch(0.5):
            s += ["clear(%s)" % m] + self.show("len(%s)" % m)
        a = self.fresh("a")
        s += ["%s := [2]%s{%s, 1}" % (a, ft, n)] + self.show("%s == %s" % (a, a), "any(%s) == any(%s)" % (a, a), "min(%s, 1)" % n, "max(1, %s)" % n)
        return s

    def panicky(self):
        """statements of one panic at most, for a function literal of its own"""
        r = self.r
        k = r.randrange(24)
        v = self.nc(INT, self.ex(INT, 2)).s
        t = r.choice(INTS)
        if k == 0:
            return "panic-index", ["x := []int{1, 2, 3}", "i := (%s) %% 5" % v] + self.show("x[i]")
        if k == 1:
            return "panic-div", ["y := %s & 1" % self.par(self.nc(t, self.ex(t, 2)), 5)] + self.show("%s %s y" % (self.par(self.nc(t, self.ex(t, 1)), 5), r.choice("/%")))
        if k == 2:
            return "panic-shift", ["n := %s" % r.choice(["int8", "int", "int64"]) + "((%s) %% 9)" % v] + self.show("%s %s n" % (self.par(self.nc(t, self.ex(t, 1)), 5), r.choice(["<<", ">>"])))
        if k == 3:
            return "panic-assert", ["var x any = %s" % self.ex(ANY, 2).s] + self.show("x.(%s)" % self.rplain(1))
        if k == 4:
            a = r.choice(["[]int{1}", "map[int]int{}", "func() {}", "[1][]int{}", "struct{ a any }{[]int{}}"])
            return "panic-iface-compare", ["var x, y any = %s, %s" % (a, r.choice([a, "1", "nil"]))] + self.show("x == y")
        if k == 5:
            return "panic-map-nil", ["var m map[string]int"] + self.show('m["a"]', "len(m)") + ['m["a"] = %s' % v]
        if k == 6:
            return "panic-nil-deref", ["var p *struct{ a, b int }", "if %s %% 2 == 0 {" % self.par(E(v, 4), 5), "p = &struct{ a, b int }{1, 2}", "}"] + self.show("p.b")
        if k == 7:
            i, j = r.randint(0, 5), r.randint(0, 5)
            w = r.choice(["x[i:j]", "x[i:]", "x[:j]", "x[i:j:j]", "x[:i:j]"])
            return "panic-slice", ["x := make([]int, 3, 4)", "i, j := %d, %d" % (i, j), "_, _ = i, j", "y := " + w] + self.show("y", "cap(y)")
        if k == 8:
            return "panic-string-index", ["x := %s" % self.nc(STR, self.ex(STR, 1)).s, "i := (%s) & 3" % v] + self.show("x[i]")
        if k == 9:
            return "panic-string-slice", ["x := %s" % self.nc(STR, self.ex(STR, 1)).s, "i := (%s) & 3" % v] + self.show("x[i:]", "x[:i]")
        if k == 10:
            return "panic-to-array", ["x := []int{1, 2}[:(%s)&1+1]" % v] + self.show("[2]int(x)")
        if k == 11:
            return "panic-close", ["c := make(chan int, 1)", "close(c)", r.choice(["close(c)", "c <- 1"])]
        if k == 12:
            return "panic-make", ["n := (%s) %% 3" % v] + self.show("len(make(%s, n))" % r.choice(["[]int", "[]string"]))
        if k == 13:
            return "panic-nil-func", ["var f func(int) int", "f(%s)" % ("3" if "nil-call" in AVOID else v)]
        if k == 14:
            return "panic-value", ["panic(%s)" % r.choice(["fmt.Sprint(%s)" % v, 'fmt.Errorf("e%%d", %s)' % v, v, "error(nil)", "nil", 'errors.New("x")'])]
        if k == 15:
            self.f("assign-phases")
            return "panic-tuple", ["x := []int{1, 2, 3}", "y := %s" % v, "defer func() { out(%s, x, y) }()" % self.tag(), "i := (%s) & 3" % v, "y, x[i], x[0] = 7, 8, 9"]
        if k == 16:
            return "panic-map-key", ["m := map[any]int{1: 2}", "k := any(%s)" % r.choice(["[]int{1}", "1", "map[int]int{}", "[1]any{[]int{}}"])] + self.show("m[k]")
        if k == 17:
            return "panic-iface-assert", ["var x any = %s" % self.ex(ANY, 1).s, "_ = x.(fmt.Stringer)"]
        if k == 18:
            return "panic-nil-iface", ["var e error", "_ = e.Error()"]
        if k == 19:
            return "panic-array-index", ["x := [4]int{1, 2, 3, 4}", "p := &x", "i := (%s) %% 6" % v] + self.show(r.choice(["x[i]", "p[i]"]))
        if k == 20:
            return "panic-in-defer", ["defer func() { panic(fmt.Sprint(%s, recover())) }()" % v, "panic(1)"]
        if k == 21:
            return "panic-op-assign", ["x := %s" % self.nc(t, self.ex(t, 1)).s, "defer func() { out(%s, x) }()" % self.tag(), "y := %s & 1" % self.par(self.nc(t, self.ex(t, 2)), 5), "x %s= y" % r.choice("/%")]
        if k == 22:
            return "panic-minint", ["x, y := %s(math.MinInt%s), %s(-1)" % (("int64", "64", "int64") if self.ch(0.5) else ("int8", "8", "int8"))] + self.show("x / y", "x % y", "-x", "x * y")
        return "panic-nil-array-ptr", ["var p *[3]int"] + self.show("len(p)") + ["for i := range p { _ = i }", "for _, v := range p { _ = v }"]

    def s_panics(self):
        n, b = self.panicky()
        self.f(n)
        return ["try(%s, func() {" % self.tag()] + b + ["})"]

    def s_goto(self):
        n, l = self.fresh("g"), self.fresh("L")
        self.f("goto")
        k = self.r.randint(1, 4)
        if self.ch(0.6):
            self.mult *= k
            save, self.loops = self.loops, []
            b = self.block(self.r.randint(1, 3))
            self.loops = save
            self.mult //= k
            return ["%s := 0" % n, l + ":", "%s++" % n, "{"] + b + ["}", "if %s < %d {" % (n, k), "goto " + l, "}"]
        save, self.loops = self.loops, []
        b1, b2 = self.block(1), self.block(2)
        self.loops = save
        return ["{", "if %s {" % ("(%s)" % self.ex(BOOL, 2).s)] + b1 + ["goto " + l, "}", "{"] + b2 + ["}", l + ":", ";" if self.pure else "out(%s)" % self.tag(), "}"]

    # constants: evaluated here exactly, so that every conversion printed is one the compiler accepts
    def cx(self, d):
        """(text, value (Fraction), kind int/float) of an untyped constant expression"""
        r = self.r
        if d == 0 or self.ch(0.15):
            z = r.random()
            if z < 0.5:
                v = r.choice([0, 1, 2, 3, 7, 10, 255, 1000, 65537, (1 << 31) - 1, 1 << 62, r.randint(0, 1 << 40)])
                return str(v), Fraction(v), "int"
            if z < 0.65:
                c = r.choice("az09~")
                return "'%s'" % c, Fraction(ord(c)), "rune"
            if z < 0.75:
                s = r.choice(["", "ab", "xyz"])
                return 'len("%s")' % s, Fraction(len(s)), "tint"
            v = r.choice(["0.5", "0.1", "1e10", "3.25", "1e-5", "2.0", "0x1p-3", "123456789.125", "1.1"])
            f = {"0x1p-3": Fraction(1, 8)}.get(v) or Fraction(v)
            return v, f, "float"
        op = r.choice(["+", "-", "*", "/", "%", "<<", ">>", "&", "|", "^", "&^", "neg", "not", "+", "*"])
        a, av, ak = self.cx(d - 1)
        if op == "neg":
            if ak == "tint" and False:
                return a, av, ak
            return "(-%s)" % a, -av, ak
        if op == "not":
            if ak == "float":
                return a, av, ak
            return "(^%s)" % a, Fraction(~int(av)), ak
        if op in ("<<", ">>"):
            if av.denominator != 1 or ak == "tint":
                return a, av, ak
            n = r.randint(0, 90)
            v = int(av) << n if op == "<<" else int(av) >> n
            if abs(v) >> 300:
                return a, av, ak
            return "(%s %s %d)" % (a, op, n), Fraction(v), "int" if ak == "float" else ak
        b, bv, bk = self.cx(d - 1)
        rank = {"int": 0, "rune": 1, "float": 2, "tint": 3}
        k = ak if rank[ak] >= rank[bk] else bk
        if k == "tint":  # typed int beside an untyped: that must fit an int
            for v, kk in ((av, ak), (bv, bk)):
                if v.denominator != 1 or abs(v) >= 1 << 63:
                    return a, av, ak
        if k == "float":
            if op not in "+-*/" or (op == "/" and bv == 0):
                return a, av, ak
            v = av + bv if op == "+" else av - bv if op == "-" else av * bv if op == "*" else av / bv
            if v and not (Fraction(1, 1 << 120) < abs(v) < 1 << 120) or v.denominator.bit_length() > 400 or v.numerator.bit_length() > 400:
                return a, av, ak
            return "(%s %s %s)" % (a, op, b), v, "float"
        x, y = int(av), int(bv)
        if op in "/%" and y == 0:
            return a, av, ak
        if op == "/" or op == "%":
            q = abs(x) // abs(y) * (1 if (x < 0) == (y < 0) else -1)
            v = q if op == "/" else x - q * y
        else:
            v = {"+": x + y, "-": x - y, "*": x * y, "&": x & y, "|": x | y, "^": x ^ y, "&^": x & ~y}[op]
        if abs(v) >> (62 if k == "tint" else 300):
            return a, av, ak
        return "(%s %s %s)" % (a, op, b), Fraction(v), k

    def s_consts(self):
        r = self.r
        self.f("const-expr")
        c = self.fresh("k")
        s = []
        t, v, k = self.cx(r.randint(1, 4))
        s += ["const %s = %s" % (c, t)]
        sh = []
        if v.denominator == 1:
            for it in r.sample(INTS, 4):
                if it.lo <= v <= it.hi:
                    sh.append("%s(%s)" % (it, c))
                    if k != "tint" and self.ch(0.3):
                        sh.append("%s(%s)" % (it, t))
        for ft in (F32, F64):
            if k != "tint" and (v == 0 or Fraction(1, 1 << 120) < abs(v) < 1 << 120):
                self.f("const-to-" + ft.s)
                sh.append("%s(%s)" % (ft, c))
        if k != "tint" and (v == 0 or Fraction(1, 1 << 120) < abs(v) < 1 << 120):
            self.f("const-complex")
            sh.append("%s(complex(%s, 1))" % (r.choice([C64, C128]), c))
            sh.append("%s(%s + 2i)" % (r.choice([C64, C128]), c))
        if not sh:
            sh = ["%s == %s" % (c, c)]
        t2, v2, k2 = self.cx(2)
        if k != "tint" and k2 != "tint":
            sh.append("%s %s %s" % (c, r.choice(["<", "==", ">="]), t2))
        s += self.show(*sh)
        if self.ch(0.35):
            self.f("iota")
            a, b, d = self.fresh("K"), self.fresh("K"), self.fresh("K")
            e = r.choice(["1 << (iota * %d)" % r.randint(1, 9), "iota*iota + %d" % r.randint(0, 9), "%d - iota" % r.randint(0, 9), "'a' + iota", "float32(iota) / 3"])
            s += ["const (", "%s = %s" % (a, e), "_", "%s" % b, "%s" % d, ")"] + self.show(a, b, d, 'fmt.Sprintf("%%T", %s)' % b)
        if self.ch(0.3):
            x = self.fresh()
            t = r.choice(INTS)
            m = r.randint(0, min(t.hi, 1 << 40))
            s += ["const %s %s = %d" % (x, t, m), "_ = " + x]
            self.f("const-typed")
            self.scopes[-1].append(Var(x, Ty("const", "-")))  # (a name no expression reads: it stays a constant)
            s += self.show("%s / 3" % x, "%s %% 7" % x, "%s >> 2" % x, "%s &^ 5" % x)
        return s

    def s_embed(self):
        """struct embedding: promoted fields and methods, shadowing, an interface through them, bound method values"""
        r = self.r
        self.f("embedding")
        A, B, C, I = self.tname("A"), self.tname("B"), self.tname("C"), self.tname("I")
        t, u = r.choice(INTS), self.rplain(0)
        bp, cp = r.choice(["", "*"]), r.choice(["", "*"])
        fx = [("x", t), ("a.X", t), ("a.Y", u)]
        save = self.scopes, self.pure, self.loops
        self.scopes, self.pure, self.loops = [[Var(n, q, False) for n, q in fx]], True, []
        e1, e2, e3 = self.ex(t, 2).s, self.ex(u, 2).s, self.ex(t, 2).s
        self.scopes, self.pure, self.loops = save
        self.top += ["type %s struct {\n\tX %s\n\tY %s\n}" % (A, t, u), "func (a %s) Get(x %s) %s {\n\treturn %s\n}" % (A, t, t, e1),
                     "func (a *%s) Set(x %s) {\n\ta.X, a.Y = %s, %s\n}" % (A, t, e3, e2), "func (a %s) Name() string { return fmt.Sprint(\"A\", a.X) }" % A,
                     "type %s struct {\n\t%s%s\n\tZ int\n}" % (B, bp, A),
                     "type %s struct {\n\tN string\n\t%s%s\n\tX int8\n}" % (C, cp, B), "type %s interface {\n\tGet(%s) %s\n\tName() string\n}" % (I, t, t)]
        if self.ch(0.5):
            self.top.append("func (b %s%s) Name() string { return fmt.Sprint(\"B\", b.Z, b.%s.Name()) }" % (r.choice(["", "*"]) if cp else "", B, A))
            self.f("method-shadowed")
        ab, bb = "&" if bp else "", "&" if cp else ""
        c = self.fresh("c")
        s = ["%s := %s{\"n\", %s%s{%s%s{%s, %s}, 5}, 3}" % (c, C, bb, B, ab, A, self.ex(t, 1).s, self.ex(u, 1).s)]
        g, h, i = self.fresh("g"), self.fresh("h"), self.fresh("i")
        s += ["%s := %s.Get" % (g, c), "%s := %s.Set" % (h, c)]
        self.f("method-value")
        s += ["%s.Set(%s)" % (c, self.ex(t, 1).s)] + self.show("%s.%s.X" % (c, B if self.ch(0.3) else A), c + ".X", c + ".Y", c + ".Z", c + ".Name()")
        s += self.show("%s(%s)" % (g, self.ex(t, 1).s)) + ["%s(%s)" % (h, self.ex(t, 1).s)] + self.show("%s.%s.X" % (c, A), "%s.Get(1)" % c)
        addr = "" if (bp or cp) and False else "&"
        s += ["var %s %s = %s%s" % (i, I, addr, c), "%s := %s.Get" % (g + "i", i), "%s.Set(%s)" % (c, self.ex(t, 1).s)] + self.show("%s.Name()" % i, "%s.Get(2)" % i, "%si(2)" % g)
        self.f("iface-method-value")
        d = self.fresh("d")
        s += ["%s := %s" % (d, c), "%s.Y = %s" % (d, self.ex(u, 1).s), "%s.Z++" % d] + self.show(c + ".Y", d + ".Y", c + ".Z", d + ".Z")
        self.f("method-expr")
        s += self.show("%s.Get(%s{%s, %s}, 3)" % (A, A, self.ex(t, 1).s, self.ex(u, 1).s), "(*%s).Name(&%s.%s)" % (A, c, A) if not bp else "(*%s).Name(%s.%s)" % (A, c, A), "%s.Name(%s)" % (C, c) if self.can_name(C) else '""')
        return s

    def can_name(self, c):
        return not any(x.startswith("func (b *") and ") Name()" in x and x.split()[2].rstrip(")")[1:] in "".join(self.top) and self.pre in x for x in self.top)

    def s_methods(self):
        """a named type's methods on values and pointers, bound early, through an interface that copies"""
        r = self.r
        self.f("named-methods")
        T = self.tname("M")
        t = r.choice(INTS)
        save = self.scopes, self.pure, self.loops
        self.scopes, self.pure, self.loops = [[Var("x", t, False), Var("%s(m)" % t, t, False)]], True, []
        e1, e2 = self.ex(t, 2).s, self.ex(t, 2).s
        self.scopes, self.pure, self.loops = save
        self.top += ["type %s %s" % (T, t), "func (m %s) Val(x %s) %s { return %s(%s) }" % (T, t, T, T, e1), "func (m *%s) Inc() *%s {\n\t*m += 3\n\treturn m\n}" % (T, T),
                     "func (m *%s) Do(x %s) { v := *m; { m := v; _ = m; *(&v) = %s(%s) }; *m = v }" % (T, t, T, e2)]
        if self.ch(0.5):
            self.top.append("func (m %s) String() string { return fmt.Sprintf(\"<%%d>\", %s(m)) }" % (T, t))
            self.f("stringer")
        v, g, h, i = self.fresh("m"), self.fresh("g"), self.fresh("h"), self.fresh("i")
        s = ["%s := %s(%s)" % (v, T, self.nc(t, self.ex(t, 1)).s), "%s, %s := %s.Val, %s.Inc" % (g, h, v, v), "var %s any = %s" % (i, v), "%s.Inc().Inc()" % v,
             "%s()" % h, "%s.Do(%s)" % (v, self.ex(t, 1).s)]
        s += self.show(v, "%s(2)" % g, i, "%s == any(%s)" % (i, v), "%s.(%s).Val(1)" % (i, T))
        s += self.show("(*%s).Inc(&%s) == &%s" % (T, v, v)) + self.show(v)
        s += ["for _, f := range []func(%s) %s{%s.Val, %s.Val} {" % (t, T, v, self.ch(0.5) and i + ".(" + T + ")" or v), "%s++" % v] + self.show("f(1)") + ["}"]
        d = self.fresh("d")
        s += ["{", "defer func(f func(%s) %s) { out(%s, f(1)) }(%s.Val)" % (t, T, self.tag(), v), "%s--" % v, "}"] if not self.nodefer else []
        return s

    def s_ifaces(self):
        r = self.r
        self.f("iface-dispatch")
        I, A, B, F = self.tname("I"), self.tname("A"), self.tname("B"), self.tname("F")
        self.top += ["type %s interface{ Area(int) int }" % I, "type %s struct{ w, h int }" % A, "func (a %s) Area(k int) int { return a.w*a.h + k }" % A,
                     "type %s struct{ r []int }" % B, "func (b *%s) Area(k int) int { if b == nil { return -k }; b.r = append(b.r, k); return len(b.r) }" % B,
                     "type %s func(int) int" % F, "func (f %s) Area(k int) int { return f(k) * 2 }" % F]
        xs, x = self.fresh("x"), self.fresh("x")
        s = ["%s := []%s{%s{%d, %d}, &%s{}, (*%s)(nil), %s(func(k int) int { return k + %d }), nil}" % (xs, I, A, r.randint(0, 9), r.randint(0, 9), B, B, F, r.randint(0, 9))]
        lp = self.tag()
        s += ["for i, %s := range %s {" % (x, xs), "switch y := %s.(type) {" % x, "case nil:", "out(%s, i, y == nil)" % lp, "case %s:" % A, "y.w++", "out(%s, i, y.w, y.Area(1), %s.Area(1), %s == %s(%s{1, 2}))" % (self.tag(), x, x, I, A),
              "case *%s:" % B, "out(%s, i, y == nil, %s == nil, y.Area(2), %s.Area(3), %s == %s)" % (self.tag(), x, x, x, x), "default:", "out(%s, i, %s.Area(4))" % (self.tag(), x), "}", "}"]
        s += ["try(%s, func() { out(%s, %s[%d] == %s[%d]) })" % (self.tag(), self.tag(), xs, r.randrange(5), xs, r.randrange(5))]
        o = self.fresh("o")
        s += ["_, %s := any(%s{}).(interface{ Area(int) int })" % (o, r.choice([A, B, "struct"])[:99] if False else r.choice([A, B])) if False else "_, %s := any(%s{}).(%s)" % (o, r.choice([A, B]), I)] + self.show(o)
        return s

    def s_localtypes(self):
        r = self.r
        self.f("local-type")
        T = self.fresh("T")
        t, u = self.rplain(0), self.rplain(1)
        v, w = self.fresh("l"), self.fresh("l")
        s = ["type %s struct {" % T, "A %s" % t, "B %s" % u, "C struct{ D, E int8 }", "}"]
        s += ["%s := %s{A: %s, B: %s}" % (v, T, self.ex(t, 1).s, self.ex(u, 1).s), "%s := %s" % (w, v), "%s.C.D, %s.C.E = 5, %s.C.D" % (w, w, w)]
        s += self.show("%s == %s" % (v, w), v, w, 'fmt.Sprintf("%%T %%+v", %s, %s)' % (v, w))
        s += ["%s := struct{ A %s; B []%s }{%s, []%s{%s}}" % (v + "n", t, u, self.ex(t, 1).s, u, self.ex(u, 1).s)] + self.show(v + "n")
        s += ["%s := [...]*%s{&%s, {}, nil}" % (w + "p", T, v), "%sp[0].C.E = 9" % w] + self.show("%s.C" % v, "*%sp[1] == %s{}" % (w, T), "%sp[2] == nil" % w)
        self.f("elided-literals")
        s += ["%s := map[string][]struct{ X, Y int }{\"a\": {{1, 2}, {Y: 3}}, \"b\": nil}" % (w + "m")] + self.show(w + "m")
        return s

    def s_generic(self):
        r = self.r
        f = self.tname("g")
        z = r.random()
        if z < 0.45:
            # a random body over an integer type parameter
            self.f("generic-int-body")
            T = Ty("int", "T", tp=True, w=8, sg=False, lo=0, hi=127)
            save = self.scopes, self.pure, self.loops, self.cost, self.mult, self.res
            self.scopes, self.pure, self.loops, self.cost, self.mult = [[Var("x", T), Var("y", T), Var("n", INT)]], True, [], 0, 1
            self.res = [T]
            b = []
            for _ in range(r.randint(1, 4)):
                b += self.stmt()
            b += ["return " + self.ex(T, 3).s]
            cost = self.cost
            self.scopes, self.pure, self.loops, self.cost, self.mult, self.res = save
            self.cost += cost * 3 * self.mult
            self.top.append("func %s[T integer](x, y T, n int) T {\n%s\n}" % (f, "\n".join(b)))
            s = []
            for t in r.sample(INTS + [t for t in self.types if t.k == "int"], 3):
                a, c = self.nc(t, self.ex(t, 1)).s, self.ex(t, 1).s
                s += self.show("%s%s(%s, %s, %s)" % (f, r.choice(["", "[%s]" % t]), a, c, self.ex(INT, 1).s))
            return s
        if z < 0.7:
            self.f("generic-map-filter")
            t, u = self.rplain(0), self.rplain(0)
            self.top.append("func %s[S ~[]E, E, R any](s S, f func(int, E) R, keep func(R) bool) (r []R, n int) {\n\tfor i, e := range s {\n\t\tif x := f(i, e); keep == nil || keep(x) {\n\t\t\tr = append(r, x)\n\t\t} else {\n\t\t\tn++\n\t\t}\n\t}\n\treturn\n}" % f)
            self.scopes.append([Var("i", INT), Var("e", t)])
            e1 = self.ex(u, 2).s
            self.scopes[-1] = [Var("q", u)]
            e2 = self.ex(BOOL, 2).s
            self.scopes.pop()
            a, b = self.fresh("r"), self.fresh("n")
            return ["%s, %s := %s([]%s{%s}, func(i int, e %s) %s { return %s }, %s)" % (a, b, f, t, ", ".join(self.ex(t, 1).s for _ in range(3)), t, u, e1, r.choice(["nil", "func(q %s) bool { return %s }" % (u, e2)]))] + self.show(a, b, "len(%s)" % a)
        self.f("generic-ordered")
        self.top.append("func %s[T ordered](a, b T, rest ...T) (lo, hi, sum T) {\n\tlo, hi = min(a, b), max(a, b)\n\tfor _, x := range rest {\n\t\tif x < lo {\n\t\t\tlo = x\n\t\t} else if hi < x {\n\t\t\thi = x\n\t\t}\n\t\tsum += x\n\t}\n\tswitch any(sum).(type) {\n\tcase string:\n\t\tsum += a\n\tcase int8, uint8:\n\t\tsum -= T(b)\n\t}\n\treturn\n}" % f)
        self.top[-1] = self.top[-1].replace("\tcase int8, uint8:\n\t\tsum -= T(b)\n", "\tcase int8, uint8:\n\t\tsum += b + b\n")
        s = []
        for t in r.sample([I8, U8, INT, F32, F64, STR, U64] + [t for t in self.types if t.k in ("int", "string", "float")], 2):
            a, b, c = self.fresh("r"), self.fresh("r"), self.fresh("r")
            s += ["%s, %s, %s := %s(%s)" % (a, b, c, f, ", ".join([self.nc(t, self.ex(t, 1)).s] + [self.ex(t, 1).s for _ in range(r.randint(1, 4))]))] + self.show(a, b, c)
        return s

    def s_gtypes(self):
        """generic types: a list, a pair with methods, an embedded type parameter's field, nested instances"""
        r = self.r
        self.f("generic-type")
        P, L = self.tname("P"), self.tname("L")
        self.top += ["type %s[K comparable, V any] struct {\n\tk K\n\tv V\n\tn int\n}" % P,
                     "func (p *%s[K, V]) Put(k K, v V) bool {\n\tif p.k == k {\n\t\tp.v = v\n\t\treturn false\n\t}\n\tp.k, p.v = k, v\n\tp.n++\n\treturn true\n}" % P,
                     "func (p %s[K, V]) Swap(f func(V) K, g func(K) V) %s[K, V] { return %s[K, V]{f(p.v), g(p.k), p.n + 1} }" % (P, P, P),
                     "func (p %s[_, V]) Val() V { return p.v }" % P,
                     "type %s[T any] struct {\n\tnext *%s[T]\n\tval  T\n}" % (L, L),
                     "func (l *%s[T]) Push(x T) *%s[T] { return &%s[T]{l, x} }" % (L, L, L),
                     "func (l *%s[T]) All() func(func(int, T) bool) {\n\treturn func(yield func(int, T) bool) {\n\t\ti := 0\n\t\tfor p := l; p != nil; p = p.next {\n\t\t\tif !yield(i, p.val) {\n\t\t\t\treturn\n\t\t\t}\n\t\t\ti++\n\t\t}\n\t}\n}" % L]
        k, v = self.rplain(1), self.rplain(1)
        p, l = self.fresh("p"), self.fresh("l")
        s = ["var %s %s[%s, %s]" % (p, P, k, v)] + self.show("%s.Put(%s, %s)" % (p, self.ex(k, 1).s, self.ex(v, 1).s), "%s.Put(%s, %s)" % (p, self.ex(k, 1).s, self.ex(v, 1).s)) + self.show(p, "%s.Val()" % p, 'strings.Contains(fmt.Sprintf("%%T", %s), "[")' % p)
        self.scopes.append([Var("a", v)])
        e1 = self.ex(k, 2).s
        self.scopes[-1] = [Var("a", k)]
        e2 = self.ex(v, 2).s
        self.scopes.pop()
        s += self.show("%s.Swap(func(a %s) %s { return %s }, func(a %s) %s { return %s })" % (p, v, k, e1, k, v, e2))
        s += ["var %s *%s[%s]" % (l, L, v)] + ["%s = %s.Push(%s)" % (l, l, self.ex(v, 1).s) for _ in range(r.randint(1, 3))]
        x, y = self.fresh(), self.fresh()
        s += self.loop("for %s, %s := range %s.All()" % (x, y, l), 3, 1, [(x, INT), (y, v)], "rangefunc", pre=["out(%s, %s, %s)" % (self.tag(), x, y)])
        s += ["%s := %s[%s, %s[int, string]]{}" % (p + "q", P, k, P), "%sq.v.Put(4, %s)" % (p, self.ex(STR, 1).s)] + self.show(p + "q.v.v", p + "q.v.n", p + "q")
        return s

    def s_defers(self):
        """a function with named results changed by its defers, called at once"""
        r = self.r
        self.f("defer-results")
        t = self.rplain(0)
        a, b = self.fresh("r"), self.fresh("e")
        f = self.fresh("f")
        self.scopes.append([Var(a, t)])
        s = ["%s := func() (%s %s, %s error) {" % (f, a, t, b)]
        for _ in range(r.randint(1, 3)):
            z = r.random()
            if z < 0.3:
                self.f("defer-args-early")
                s += ["defer out(%s, %s)" % (self.tag(), a), "%s = %s" % (a, self.ex(t, 2).s)]
            elif z < 0.6:
                s += ["defer func() { %s = %s }()" % (a, self.ex(t, 2).s)]
            elif z < 0.8:
                self.f("defer-in-loop")
                i = self.fresh()
                s += ["for %s := range 3 {" % i, "defer func() { out(%s, %s, %s) }()" % (self.tag(), i, a), "}"]
            else:
                s += ["defer func() { if x := recover(); x != nil { %s = fmt.Errorf(\"r %%v\", x) } }()" % b]
                self.f("defer-recover")
        if self.ch(0.35) and any("recover" in x for x in s):
            s += ["if (%s) { panic(%s) }" % (self.ex(BOOL, 2).s, self.conv(t, self.ex(t, 1)))]
        s += ["return %s, nil" % self.ex(t, 2).s, "}"]
        self.scopes.pop()
        x, y = self.fresh(), self.fresh()
        s += ["%s, %s := %s()" % (x, y, f)] + self.show(x, y)
        return s

    def s_recovers(self):
        r = self.r
        k = r.randrange(9)
        self.f("recover-rules-%d" % k)
        T, U = self.tag, self.ex(INT, 1).s
        if k == 0:  # recover not called by the deferred function itself
            b = ["defer func() { out(%s, recover()) }()" % T(), "defer func() { func() { out(%s, recover()) }() }()" % T(), "panic(%s)" % U]
        elif k == 1:  # a panic replaced in a defer
            b = ["defer func() { out(%s, recover()); out(%s, recover()) }()" % (T(), T()), "defer func() { panic(fmt.Sprint(\"two \", %s)) }()" % U, "panic(\"one\")"]
        elif k == 2:  # recovered in the middle, the frame's other defers run
            b = ["defer out(%s)" % T(), "defer func() { recover() }()", "defer out(%s, recover())" % T(), "panic(%s)" % U]
        elif k == 3:  # deferred builtin
            b = ["defer func() { out(%s, recover()) }()" % T(), "defer recover()", "defer panic(%s)" % U]
        elif k == 4:  # a recovered panic, then another
            b = ["defer func() { out(%s, recover()) }()" % T(), "func() {", "defer func() { x := recover(); out(%s, x); panic(fmt.Sprint(x, \"!\")) }()" % T(), "panic(%s)" % U, "}()"]
        elif k == 5:  # a nested panic recovered inside the defer; the first goes on
            b = ["defer func() { out(%s, recover()) }()" % T(), "defer func() {", "defer func() { out(%s, recover()) }()" % T(), "panic(\"inner\")", "}()", "panic(%s)" % U]
        elif k == 6:  # Goexit runs the defers, recover sees nothing
            b = ["c := make(chan int)", "go func() {", "defer close(c)", "defer func() { out(%s, recover()) }()" % T(), "runtime.Goexit()", "out(%s)" % T(), "}()", "<-c"]
        elif k == 7:  # panic(nil), errors.As
            b = ["defer func() {", "r := recover()", "_, a := r.(*runtime.PanicNilError)", "e, b := r.(error)", "var re runtime.Error", "out(%s, a, b, b && errors.As(e, &re))" % T(), "}()", "panic(nil)"]
        else:  # a method value deferred; a nil function deferred panics at the end
            b = ["var f func()", "defer func() { out(%s, recover() != nil) }()" % T(), "defer f()", "out(%s, f == nil)" % T()]
        return ["func() {"] + b + ["}()"]

    def s_chans(self):
        r = self.r
        k = r.randrange(6)
        self.f("chan-%d" % k)
        c, d = self.fresh("c"), self.fresh("d")
        t = self.rplain(1)
        n = r.randint(1, 4)
        if k == 0:  # a producer, ranged over
            x = self.fresh()
            return ["%s := make(chan %s%s)" % (c, t, r.choice(["", ", 1", ", 3"])), "go func() {", "defer close(%s)" % c] + ["%s <- %s(%s)" % (c, "id[%s]" % t, self.snap(t)) for _ in range(n)] + ["}()", "for %s := range %s {" % (x, c)] + self.show(x) + ["}", "%s, ok%s := <-%s" % (d, d, c)] + self.show(d, "ok" + d, "len(%s)" % c, "cap(%s)" % c)
        if k == 1:  # a pipeline
            return ["%s, %s := make(chan int), make(chan int)" % (c, d), "go func() { for i := range %d { %s <- i }; close(%s) }()" % (n, c, c),
                    "go func() { for x := range %s { %s <- x*x + %d }; close(%s) }()" % (c, d, r.randint(0, 9), d), "for x := range %s {" % d] + self.show("x") + ["}"]
        if k == 2:  # workers joined, each its own cell
            w, a = self.fresh("wg"), self.fresh("a")
            return ["var %s sync.WaitGroup" % w, "%s := make([]int, %d)" % (a, n), "for i := range %s {" % a, "%s.Add(1)" % w, "go func() { defer %s.Done(); %s[i] = i * %d }()" % (w, a, r.randint(1, 9)), "}", "%s.Wait()" % w] + self.show(a)
        if k == 3:  # a mutex
            w, a, m = self.fresh("wg"), self.fresh("a"), self.fresh("mu")
            return ["var %s sync.WaitGroup" % w, "var %s sync.Mutex" % m, "%s := 0" % a, "for i := range %d {" % (n + 1), "%s.Go(func() { %s.Lock(); defer %s.Unlock(); %s += i })" % (w, m, m, a), "}", "%s.Wait()" % w] + self.show(a)
        if k == 4:  # a panic in a goroutine recovered there, its value sent
            return ["%s := make(chan any)" % c, "go func() { defer func() { %s <- recover() }(); var x []int; _ = x[%d] }()" % (c, n)] + self.show("fmt.Sprint(<-%s)" % c)
        return ["%s := make(chan %s, 2)" % (c, t), "%s <- %s" % (c, self.ex(t, 1).s), "%s <- %s" % (c, self.ex(t, 1).s)] + self.show("len(%s)" % c, "<-%s" % c, "<-%s" % c) + ["var %s <-chan %s = %s" % (d, t, c), "close(%s)" % c, "_, ok%s := <-%s" % (d, d)] + self.show("ok" + d)

    def snap(self, t):
        """an expression of no variable (a goroutine's)"""
        save, self.scopes, sp = self.scopes, [[]], self.pure
        self.pure = True
        fs, self.funcs = self.funcs, []
        e = self.ex(t, 2).s
        self.scopes, self.pure, self.funcs = save, sp, fs
        return e

    def s_gosel(self):
        r = self.r
        self.f("select")
        a, b, n = self.fresh("c"), self.fresh("c"), self.fresh("n")
        z = r.randrange(5)
        s = ["%s, %s := make(chan int, 1), make(chan string, 1)" % (a, b), "var %s chan int" % n, "_ = " + n]
        if z == 0:
            s += ["%s <- %s" % (a, self.ex(INT, 1).s), "select {", "case x, ok := <-%s:" % a] + self.show("x", "ok") + ["case y := <-%s:" % b] + self.show("y") + ["case %s <- 1:" % n, "}"]
        elif z == 1:
            s += ["select {", "case %s <- 1:" % n, "case x := <-%s:" % a] + self.show("x") + ["default:"] + self.show('"none"') + ["}"]
        elif z == 2:
            s += ["%s <- 1" % a, "select {", "case %s <- tr(%s, 2):" % (a, self.tag()), "out(%s)" % self.tag(), "case %s <- tr(%s, \"s\"):" % (b, self.tag())] + self.show("len(%s)" % a, "<-%s" % b) + ["}"]
            self.f("select-evaluates")
        elif z == 3:
            i, l = self.fresh("i"), self.fresh("L")
            s += ["close(%s)" % a, "%s <- \"q\"" % b, l + ":", "for %s := 0; ; %s++ {" % (i, i), "select {", "case <-%s:" % a, "%s = nil" % a, "case x := <-%s:" % b,
                  "_ = x", "default:", "break " + l, "}", "if %s > 5 { break }" % i, "}"]
            s += self.show("len(%s)" % b)
            self.f("select-loop")
        else:
            m, x = self.fresh("m"), self.fresh("x")
            s += ["%s := map[string]int{}" % m, "%s := []int{0, 0}" % x, "%s <- 5" % a, "select {", "case %s[tr(%s, \"k\")] = <-%s:" % (m, self.tag(), a), "}", "%s <- 6" % a, "select {", "case %s[1] = <-%s:" % (x, a), "}"] + self.show(m, x)
            self.f("select-assign")
        return s

    def s_order(self):
        """calls, receives and logical operators in lexical order (each traced)"""
        r = self.r
        T = self.tag
        k = r.randrange(8)
        self.f("order-%d" % k)
        i = lambda: "tr(%s, %d)" % (T(), r.randint(0, 2))
        b = lambda: "tr(%s, %s)" % (T(), r.choice(["true", "false"]))
        if k == 0:
            return self.show("%s + %s*%s" % (i(), i(), i()), "%s - (%s - %s)" % (i(), i(), i()))
        if k == 1:
            return self.show("%s && %s || %s" % (b(), b(), b()), "%s || (%s && !%s)" % (b(), b(), b()))
        if k == 2:
            a = self.fresh("a")
            return ["%s := [3]int{%s, 2: %s, 1: %s}" % (a, i(), i(), i()), "%s[%s], %s[%s] = %s, %s" % (a, i(), a, i(), i(), i())] + self.show(a)
        if k == 3:
            m = self.fresh("m")
            return ["%s := map[int]int{}" % m, "%s[%s] = %s" % (m, i(), i()), "%s[%s] += %s" % (m, i(), i())] + self.show(m)
        if k == 4:
            f = self.fresh("f")
            return ["%s := func(n int) func(a, b int) int { out(%s, n); return func(a, b int) int { return n + a*b } }" % (f, T())] + self.show("%s(%s)(%s, %s(%s)(1, %s))" % (f, i(), i(), f, i(), i()))
        if k == 5:
            c = self.fresh("c")
            return ["%s := make(chan int, 3)" % c, "%s <- 1; %s <- 2; %s <- 3" % (c, c, c)] + self.show("<-%s*100 + <-%s*10 + <-%s" % (c, c, c))
        if k == 6:
            s = self.fresh("s")
            return ["%s := []int{5, 6, 7, 8}" % s] + self.show("%s[%s:%s+1]" % (s, i(), "2"), "append(%s[:%s:%s+1], %s)" % (s, "1", "1", i()))
        x = self.fresh("x")
        return ["%s := []int{1, 2, 3}" % x, "i%s := 0" % x, "i%s, %s[i%s] = 1, 9" % (x, x, x), "%s[0], %s[1], %s[2] = %s[2], %s[0], %s[1]" % ((x,) * 6)] + self.show(x, "i" + x)

    def s_strings(self):
        r = self.r
        self.f("string-ops")
        s, b = self.fresh("s"), self.fresh("b")
        res = ["%s := %s" % (s, self.nc(STR, self.ex(STR, 2)).s), "%s := []byte(%s)" % (b, s), "for i := range %s { %s[i] ^= %d }" % (b, b, r.randint(1, 255))]
        res += self.show(s, "string(%s)" % b, "len([]rune(string(%s)))" % b, "[]rune(%s)" % s, "string(%s) < %s" % (b, s))
        res += ["for i, c := range string(%s) {" % b] + self.show("i", "c", "string(c)", "string(%s)[i]" % b) + ["}"]
        if self.ch(0.4):
            res += ["%s = append(%s, %s...)" % (b, b, s)] + self.show(b, 'copy(%s, "zz")' % b, "string(%s[:min(len(%s), 3)])" % (b, b))
            self.f("append-string")
        x = self.fresh("sb")
        if self.ch(0.3):
            res += ["var %s strings.Builder" % x, "for i := 3; i > 0; i-- { fmt.Fprintf(&%s, \"%%d,\", i) }" % x] + self.show("%s.String()" % x)
        return res

    def s_loopvars(self):
        """one variable an iteration (Go 1.22), captured, changed in the body and by the post statement"""
        r = self.r
        self.f("loopvar-capture")
        fs, i = self.fresh("fs"), self.fresh("i")
        k = r.randrange(5)
        s = ["var %s []func() int" % fs]
        add = lambda x: "%s = append(%s, func() int { %s += %d; return %s })" % (fs, fs, x, r.randint(0, 9), x)
        if k == 0:
            s += ["for %s := 0; %s < 4; %s++ {" % (i, i, i), add(i), "if %s == 1 { %s++; continue }" % (i, i), "}"]
        elif k == 1:
            s += ["for %s := range 3 {" % i, add(i), "%s *= 2" % i, "}"]
        elif k == 2:
            s += ["for _, %s := range []int{%s} {" % (i, ", ".join(self.ex(INT, 1).s for _ in range(3))), add(i), "}"]
        elif k == 3:
            j = self.fresh("j")
            s += ["for %s, %s := 0, 10; %s < %s; %s, %s = %s+2, %s-1 {" % (i, j, i, j, i, j, i, j), "p := &%s" % i, add(i), add(j), "*p++", "}"]
            self.f("loopvar-addressed")
        else:
            s += ["for %s := range seq(%s, 3) {" % (i, self.tag()), add(i), "}"]
        return s + ["for n, f := range %s {" % fs] + self.show("n", "f()", "f()") + ["}"]

    def s_arrays(self):
        r = self.r
        self.f("array-copies")
        t = self.rplain(0)
        n = r.randint(2, 4)
        a, b, p = self.fresh("a"), self.fresh("a"), self.fresh("p")
        s = ["%s := [%d]%s{%s}" % (a, n, t, ", ".join(self.ex(t, 1).s for _ in range(n))), "%s, %s := %s, &%s" % (b, p, a, a)]
        s += ["for i, x := range %s {" % a, "%s[(i+1)%%%d] = x" % (a, n), "}"] + self.show(a, b, "%s == %s" % (a, b), "*%s == %s" % (p, a))
        s += ["for i, x := range %s {" % p, "%s[(i+1)%%%d] = x" % (p, n), "}"] + self.show(a, "len(%s)" % p)
        s += ["func(x [%d]%s) { x[0] = %s; out(%s, x) }(%s)" % (n, t, self.ex(t, 1).s, self.tag(), a)] + self.show(a)
        g = self.fresh("g")
        s += ["%s := [2][%d]%s{%s, *%s}" % (g, n, t, b, p), "%s[1][%d], %s[0] = %s[0][1], %s[1]" % (g, r.randrange(n), g, g, g)] + self.show(g)
        self.bind(a, Arr(n, t))
        return s

    def s_ptrs(self):
        self.f("pointers")
        t = self.rplain(1)
        v, p, q = self.fresh(), self.fresh("p"), self.fresh("p")
        s = ["%s := %s" % (v, self.conv(t, self.ex(t, 2))), "%s := &%s" % (p, v), "%s := &%s" % (q, p)]
        self.bind(v, t)
        s += ["**%s = %s" % (q, self.ex(t, 1).s)] + self.show(v, "*%s" % p) + ["*%s = new(%s)" % (q, t)] + self.show("%s == &%s" % (p, v), "*%s" % p, "*%s == %s" % (p, v))
        s += ["*%s, *%s = %s, &%s" % (p, q, self.ex(t, 1).s, v)] + self.show("*%s" % p, "%s == *%s" % (p, q))
        if t.k == "struct":
            n, ft = self.r.choice(t.fields)
            s += ["%s := &%s.%s" % (q + "f", p, n), "*%sf = %s" % (q, self.ex(ft, 1).s)] + (self.show(v) if printable(t) else [])
            self.f("field-address")
        if t.k == "array":
            s += ["%s := &%s[0]" % (q + "f", p), "*%sf = %s" % (q, self.ex(t.e, 1).s)] + self.show(v)
            self.f("element-address")
        return s

    def s_builtins(self):
        self.f("builtins")
        t = self.r.choice([F32, F64, STR, self.r.choice(INTS)])
        a = [self.nc(t, self.ex(t, 1)).s] + [self.ex(t, 1).s for _ in range(self.r.randint(0, 3))]
        s = self.show("min(%s)" % ", ".join(a), "max(%s)" % ", ".join(a))
        c = self.fresh("z")
        k = self.r.choice([C64, C128])
        f = "float32" if k is C64 else "float64"
        s += ["%s := complex(%s(%d), %s(%d))" % (c, f, self.r.randint(-9, 9), f, self.r.randint(-9, 9)), "%s = %s*%s + %d - 3i" % (c, c, c, self.r.randint(0, 9))] + self.show(c, "real(%s)" % c, "imag(%s)" % c, "%s == %s" % (c, c), "-%s" % c)
        self.f("complex")
        return s

    def s_shifts(self):
        r = self.r
        self.f("shift-table")
        t = r.choice(INTS)
        x, ct = self.fresh("x"), r.choice([U8, UINT, INT, I8, U64, I32])
        s = ["%s := %s" % (x, self.conv(t, self.nc(t, self.ex(t, 1)))), "for _, n := range []%s{0, 1, 7, 8, 31, 32, 63, 64, %s} {" % (ct, r.choice(["127", "65", "100"]))] + self.show("%s<<n" % x, "%s>>n" % x, "%s(1)<<n - 1" % t, "^%s>>n" % x) + ["}"]
        return s

    def s_itermis(self):
        """an iterator that breaks the protocol, and one that recovers"""
        k = self.r.randrange(4)
        self.f("iter-misuse-%d" % k)
        T = self.tag
        if k == 0:
            b = ["for i := range func(y func(int) bool) { y(1); y(2) } {", "out(%s, i)" % T(), "break", "}"]
        elif k == 1:
            b = ["var k func(int) bool", "for i := range func(y func(int) bool) { k = y; y(1) } {", "out(%s, i)" % T(), "}", "k(3)"]
        elif k == 2:
            b = ["for i := range func(y func(int) bool) { defer func() { out(%s, fmt.Sprint(recover())) }(); y(1); y(2) } {" % T(), "if i == %d { panic(\"body\") }" % (9 if "iter-recover" in AVOID else 2), "out(%s, i)" % T(), "}"]
        else:
            b = ["for i := range seq(%s, 3) {" % T(), "for j := range seq(%s, 3) {" % T(), "if j == 1 { panic(fmt.Sprint(i, j)) }", "}", "}"]
        return ["try(%s, func() {" % T()] + b + ["})"]

    def s_chain(self):
        """mutually recursive and self-referring closures, functions as values in maps and structs"""
        self.f("func-values")
        r = self.r
        f, g, m = self.fresh("f"), self.fresh("g"), self.fresh("m")
        s = ["var %s, %s func(int) int" % (f, g), "%s = func(n int) int { if n <= 0 { return %d }; return %s(n-1) + n }" % (f, r.randint(0, 9), g), "%s = func(n int) int { if n <= 0 { return %d }; return %s(n-1) * 2 }" % (g, r.randint(0, 9), f)]
        s += ["%s := map[string]func(...int) int{\"sum\": func(a ...int) (s int) { for _, x := range a { s += x }; return }, \"n\": func(a ...int) int { return len(a) }}" % m]
        s += self.show("%s(%d)" % (f, r.randint(0, 6)), '%s["sum"](1, 2, %s)' % (m, self.ex(INT, 1).s), '%s["n"]()' % m, '%s["n"]([]int{1, 2}...)' % m, '%s["x"] == nil' % m)
        return s

    def s_variadic(self):
        f = self.tname("va")
        t = self.rplain(1)
        self.f("variadic")
        self.top.append("func %s(k int, xs ...%s) (int, bool, []%s) {\n\tif len(xs) > 0 && k > 0 {\n\t\txs[0] = xs[len(xs)-1]\n\t}\n\treturn len(xs), xs == nil, xs\n}" % (f, t, t))
        s, a, b, c = self.fresh("s"), self.fresh("a"), self.fresh("b"), self.fresh("c")
        res = ["%s := []%s{%s, %s}" % (s, t, self.ex(t, 1).s, self.ex(t, 1).s), "%s, %s, %s := %s(1, %s...)" % (a, b, c, f, s)] + self.show(a, b, c, s)
        res += ["%s, %s, _ = %s(1)" % (a, b, f)] + self.show(a, b) + ["%s, %s, %s = %s(0, %s)" % (a, b, c, f, self.ex(t, 1).s)] + self.show(a, b, c) + ["out(%s(1, nil...))" % f if False else "out(fmt.Sprint(%s(1, nil...)))" % f]
        self.f("call-spread-results")
        return res

    def s_conv(self):
        r = self.r
        self.f("conversion-chain")
        x = self.fresh("x")
        ts = r.sample(INTS, 4)
        s = ["%s := %s" % (x, self.conv(ts[0], self.nc(ts[0], self.ex(ts[0], 2))))]
        sh, e = [x], x
        for t in ts[1:]:
            e = "%s(%s)" % (t, e)
            sh.append(e)
        s += self.show(*sh) + self.show("float32(%s)" % x, "float64(%s)" % x, "float32(float64(%s))" % x)
        f = self.fresh("x")
        s += ["%s := %s(%s) / 3" % (f, r.choice(["float32", "float64"]), x)] + self.show(f, "float32(%s)" % f, "float64(%s)" % f, "int64(%s(f2i(float64(%s))))" % (r.choice(["int8", "int16", "int32"]), f), "uint8(f2i(float64(%s)))" % f)
        return s

    # -------------------------------------------------------------------------------------------------------- programs
    # ------------------------------------------------------------ the standard library over the program's types, and more statements
    def s_verbs(self):
        """fmt's verbs over the program's own types: names, fields, nested values, a String method through each verb"""
        r = self.r
        self.f("fmt-verbs")
        N, S, I = self.tname("N"), self.tname("S"), self.tname("I")
        t, u = r.choice(INTS), self.rplain(1)
        self.top += ["type %s %s" % (N, t), "type %s struct {\n\tA %s\n\tb %s\n\tC []%s\n\tD map[string]%s\n\tE any\n\tF *int\n}" % (S, N, u, N, N),
                     "type %s struct{ x int }" % I, "func (i %s) String() string { return fmt.Sprintf(\"<%%d>\", i.x) }" % I]
        v = self.fresh("v")
        e = r.choice(["nil", "%s{4}" % I, "&%s{5}" % I, "%s(7)" % N, "[]any{1, \"a\", %s{6}}" % I, "error(nil)", "struct{ P, Q int }{1, 2}"])
        if e.startswith("&"):
            e = e[1:]  # (a pointer in a field prints its address)
        s = ["%s := %s{%s, %s, []%s{1, 2}, map[string]%s{\"k\": 3}, %s, nil}" % (v, S, "%s(%s)" % (N, self.nc(t, self.ex(t, 1)).s), self.ex(u, 1).s, N, N, e)]
        for f in r.sample(["%v", "%+v", "%#v", "%T"], 2):
            s.append('fmt.Printf("%%s %s\\n", %s, %s)' % (f, self.tag(), v))
        s.append('fmt.Printf("%%s %%T %%T %%T %%T\\n", %s, %s.A, %s.C, %s.D, %s.E)' % (self.tag(), v, v, v, v))
        for _ in range(r.randint(1, 3)):
            f, x = r.choice([("%x", v + ".A"), ("%08b", v + ".A"), ("%#o", v + ".A"), ("%+d", v + ".A"), ("%q", self.strlit()), ("%x", self.strlit()), ("%-6v|", v + ".A"), ("%6.2f", "1.255"),
                             ("%v", "&%s{1, 2}" % ("struct{ X, Y int }")), ("%s", "%s{8}" % I), ("%v", "[]%s{{1}, {2}}" % I), ("%d", "%s{3}" % I), ("%d", v + ".C"), ("%!", "1"), ("%d", '"s"'), ("%v", "[2]error{}"), ("%U", "'\\u4e16'"), ("%g", "1e21"), ("%e", "123456.789")])
            s.append('fmt.Printf("%%s %s\\n", %s, %s)' % (f, self.tag(), x))
        return s

    def s_errtypes(self):
        """errors of the program's own types through errors.Is, errors.As, Unwrap, %w; a panic of one recovered"""
        r = self.r
        self.f("error-types")
        E1, E2 = self.tname("E"), self.tname("E")
        self.top += ["type %s struct{ code int }" % E1, "func (e *%s) Error() string { return fmt.Sprint(\"e\", e.code) }" % E1,
                     "type %s struct {\n\tw error\n\tn string\n}" % E2, "func (e %s) Error() string { return e.n + \": \" + e.w.Error() }" % E2, "func (e %s) Unwrap() error { return e.w }" % E2]
        a, b, c, p, q = (self.fresh("e") for _ in range(5))
        s = ["%s := error(&%s{%d})" % (a, E1, r.randint(0, 9)), "%s := error(%s{%s, \"w\"})" % (b, E2, a), '%s := fmt.Errorf("f %%w", %s)' % (c, r.choice([a, b]))]
        s += ["var %s *%s" % (p, E1), "var %s %s" % (q, E2)]
        s += self.show("errors.Is(%s, %s)" % (c, a), "errors.Is(%s, %s)" % (a, c), "%s == %s" % (a, a), "errors.Is(%s, &%s{1})" % (c, E1))
        x, y = self.fresh("ok"), self.fresh("ok")
        s += ["%s := errors.As(%s, &%s)" % (x, c, p), "%s := errors.As(%s, &%s)" % (y, c, q)] + self.show(x, y, "%s.code" % p, "%s.n" % q, "%s.Error()" % c, "errors.Unwrap(%s) == %s" % (b, a))
        s += ["try(%s, func() { panic(%s) })" % (self.tag(), r.choice([a, b, c])), "try(%s, func() { var e *%s; var x error = e; out(%s, x == nil, e == nil); _ = x.Error() })" % (self.tag(), E1, self.tag())]
        return s

    def s_sorter(self):
        """sort over the program's own Less, Swap and comparison closures (total orders: one answer)"""
        r = self.r
        self.f("sort")
        k = r.choice([STR, INT, U8, F32])
        T = "by" + {"string": "String", "int": "Int", "uint8": "Uint8", "float32": "Float32"}[k.s]
        a = self.fresh("a")
        n = r.randint(2, 7)
        s = ["%s := %s{%s}" % (a, T, ", ".join("{%s, %d}" % (self.ex(k, 1).s, i) for i in range(n)))]
        s += [r.choice(["sort.Sort(%s)" % a, "sort.Sort(sort.Reverse(%s))" % a, "sort.Stable(%s)" % a,
                        "sort.SliceStable(%s, func(i, j int) bool { return %s[i].k > %s[j].k })" % (a, a, a)])] + self.show(a)
        s += self.show("sort.Search(%d, func(i int) bool { return i*i >= %d })" % (r.randint(1, 30), r.randint(0, 200)))
        return s

    def s_mapvals(self):
        """maps of arrays, structs, maps and slices; keys of arrays, structs and interfaces; deletes while ranging"""
        r = self.r
        self.f("map-values")
        S = self.tname("S")
        t = r.choice(INTS)
        self.top.append("type %s struct {\n\tX %s\n\tY [2]int8\n}" % (S, t))
        m, n, o, i = self.fresh("m"), self.fresh("m"), self.fresh("m"), self.fresh("i")
        s = ["%s := map[%s][]int{}" % (m, S), "%s := map[string]%s{\"a\": {%s, [2]int8{1, 2}}}" % (n, S, self.ex(t, 1).s), "%s := map[any]map[int]%s{}" % (o, t)]
        s += ["for %s := range %d {" % (i, r.randint(1, 5)), "%s[%s{%s(%s %% 2), [2]int8{int8(%s), 1}}] = append(%s[%s{%s(%s %% 2), [2]int8{int8(%s), 1}}], %s)" % (m, S, t, i, i, m, S, t, i, i, i), "}"]
        s += self.show("len(%s)" % m, m + "[%s{0, [2]int8{0, 1}}]" % S, m + "[%s{}] == nil" % S, n + '["a"].Y[%s]' % self.idx(2), n + '["b"].X', "len(%s[\"b\"].Y)" % n)
        ks = ["1", '"s"', "int8(1)", "%s{}" % S, "nil", "[1]string{\"x\"}", "1.5", "true", "'a'"]
        k1, k2 = r.choice(ks), r.choice(ks)
        s += ["%s[%s] = map[int]%s{1: 2}" % (o, k1, t), "%s[%s][1] += 3" % (o, k1), "%s[%s][2]--" % (o, k1)] + self.show("%s[%s]" % (o, k1), "%s[%s][1]" % (o, k2), "len(%s)" % o)
        c, k = self.fresh("c"), self.fresh("k")
        s += ["%s := map[int]bool{}" % c, "for %s := range 9 { %s[%s] = %s%%3 == 0 }" % (k, c, k, k), "for %s, v := range %s { if v { delete(%s, %s) } }" % (k, c, c, k)] + self.show("len(%s)" % c, c)
        return s

    def s_rangemod(self):
        """a range's operand evaluated once: a slice appended to, cut or stored into in its loop, an array's copy, places as its variables"""
        r = self.r
        self.f("range-modified")
        a, b, i = self.fresh("a"), self.fresh("b"), self.fresh("i")
        t = r.choice(INTS)
        s = ["%s := []%s{%s}" % (a, t, ", ".join(self.ex(t, 1).s for _ in range(4))), "%s := [3]%s{1, 2, 3}" % (b, t)]
        s += ["for i, x := range %s {" % a, r.choice(["%s = append(%s, x)" % (a, a), "%s[(i+1)%%len(%s)]++" % (a, a), "%s = %s[:1]" % (a, a), "%s = nil" % a]), "out(%s, i, x)" % self.tag(), "}"] + self.show(a)
        s += ["for i, x := range %s%s {" % (r.choice(["", "&"]), b), "%s[2-i] += x" % b, "out(%s, i, x)" % self.tag(), "}"] + self.show(b)
        s += ["var %s struct { k int; v [2]%s }" % (i, t), "for %s.k, %s.v[%s.k%%2] = range %s {" % (i, i, i, b), "if %s.k == %d { break }" % (i, r.randint(0, 3)), "}"] + self.show(i)
        return s

    def s_complexes(self):
        """complex arithmetic over small integers (exact), division by powers of two, comparison, real and imag"""
        r = self.r
        self.f("complex-ops")
        t, f = r.choice([("complex128", "float64"), ("complex64", "float32")])
        a, b, c = self.fresh("a"), self.fresh("b"), self.fresh("c")
        k = lambda: r.randint(-8, 8)
        s = ["%s, %s := %s(complex(%d, %d)), complex(%s(%d), %d)" % (a, b, t, k(), k(), f, k(), k())]
        s += ["%s := %s*%s" % (c, a, b)] + self.show(c, "%s+%s" % (a, b), "%s-%s*2i" % (a, b), "-%s" % a, "%s == %s" % (a, b), "real(%s)" % c, "imag(%s) + 1" % c, "%s / 2" % c, "%s / (0+4i)" % a)
        s += ["%s %s= %s" % (c, r.choice("+-*"), a), "%s++" % c] + self.show(c, "any(%s) == any(%s)" % (c, a), "map[%s]int{%s: 1}[%s]" % (t, a, a))
        return s

    def s_conc(self):
        """a wait group, a mutex, a channel of channels, a closed channel's range, sync.Once, a semaphore"""
        r = self.r
        k = r.randrange(4)
        self.f("sync-%d" % k)
        n = r.randint(1, 9)
        w, x = self.fresh("w"), self.fresh("x")
        if k == 0:
            m = self.fresh("mu")
            return ["var %s sync.WaitGroup" % w, "var %s sync.Mutex" % m, "%s := map[int]int{}" % x, "for i := range %d {" % n, "%s.Add(1)" % w, "go func() {", "defer %s.Done()" % w, "%s.Lock()" % m, "defer %s.Unlock()" % m,
                    "%s[i%%3] += i" % x, "}()", "}", "%s.Wait()" % w] + self.show(x)
        if k == 1:
            return ["%s := make(chan chan int)" % w, "go func() { for c := range %s { v := <-c; c <- v * v } }()" % w,
                    "for i := range %d {" % n, "c := make(chan int)", "%s <- c" % w, "c <- i", "out(%s, i, <-c)" % self.tag(), "}", "close(%s)" % w]
        if k == 2:
            return ["var %s sync.Once" % w, "%s := 0" % x, "for range %d { %s.Do(func() { %s++; out(%s, \"once\") }) }" % (n, w, x, self.tag())] + self.show(x)
        return ["%s := make(chan int, %d)" % (w, n), "%s := make(chan [2]int)" % x, "for range 3 { go func() { s, k := 0, 0; for v := range %s { s += v; k++ }; %s <- [2]int{s, k} }() }" % (w, x),
                "for i := range %d { %s <- i }" % (n * 3, w), "close(%s)" % w, "%sr := [3][2]int{<-%s, <-%s, <-%s}" % (x, x, x, x)] + self.show("%sr[0][0]+%sr[1][0]+%sr[2][0]" % (x, x, x), "%sr[0][1]+%sr[1][1]+%sr[2][1]" % (x, x, x))

    def s_genmeth(self):
        """constraints of methods, a generic struct embedded, explicit and inferred instances, a generic closure's own state"""
        r = self.r
        self.f("generic-methods")
        C, N, M, B, W, A = (self.tname(x) for x in ("C", "N", "m", "B", "W", "a"))
        t = r.choice(INTS)
        k, v = r.choice(INTS), self.rplain(1)
        self.top += ["type %s interface {\n\t~%s\n\tNext() string\n}" % (C, t), "type %s %s" % (N, t), "func (n %s) Next() string { return strconv.Itoa(int(n&15) + 1) }" % N,
                     "func %s[T %s](xs ...T) (s string, m T) {\n\tfor i, x := range xs {\n\t\ts += x.Next()\n\t\tif i == 0 || x > m {\n\t\t\tm = x\n\t\t}\n\t}\n\treturn\n}" % (M, C),
                     "type %s[T any] struct {\n\tV T\n\tn int\n}" % B, "func (b *%s[T]) Set(v T) *%s[T] {\n\tb.V, b.n = v, b.n+1\n\treturn b\n}" % (B, B), "func (b %s[T]) Zero() (z T, same bool) { return z, any(z) == any(b.V) }" % B,
                     "type %s struct {\n\t%s[%s]\n\to *%s[string]\n}" % (W, B, k, B),
                     "func %s[T any, R integer](init R, step func(R, T) R) func(T) R {\n\tacc := init\n\treturn func(x T) R {\n\t\tacc = step(acc, x)\n\t\treturn acc\n\t}\n}" % A]
        w, g = self.fresh("w"), self.fresh("g")
        s = ["%s := %s{o: &%s[string]{}}" % (w, W, B), "%s.Set(%s).Set(%s)" % (w, self.ex(k, 1).s, self.ex(k, 1).s), "%s.o.Set(%s)" % (w, self.ex(STR, 1).s)]
        s += self.show(w + ".V", w + ".n", w + ".o.V", "*%s.o" % w, 'fmt.Sprintf("%%T", %s.%s)' % (w, B))
        s += ["out(%s, fmt.Sprint(%s(%s, %s, %s)))" % (self.tag(), M, "%s(%s)" % (N, self.ex(t, 1).s), "%s(3)" % N, "%s(4)" % N), "{", "z, same := %s.Zero()" % w] + self.show("z", "same") + ["}"]
        s += ["%s := %s(%s, func(a %s, b %s) %s { return a + %s(len(fmt.Sprint(b))) })" % (g, A, self.nc(t, self.ex(t, 1)).s, t, v, t, t)]
        for _ in range(2):
            s += self.show("%s(%s)" % (g, self.ex(v, 1).s))
        return s

    def s_ifembed(self):
        """an interface embedded in a struct, interfaces of interfaces, asserted from one to another, a nil embedded one called"""
        r = self.r
        self.f("interface-embedded")
        R, D, T, I = self.tname("R"), self.tname("D"), self.tname("T"), self.tname("I")
        self.top += ["type %s interface{ Read(n int) string }" % R, "type %s interface {\n\t%s\n\tClose() error\n}" % (I, R), "type %s struct {\n\t%s\n\tlog []string\n}" % (D, R),
                     "func (d *%s) Close() error {\n\td.log = append(d.log, \"close\")\n\treturn nil\n}" % D, "type %s string" % T,
                     "func (t %s) Read(n int) string { return string(t[min(n, len(t)):]) }" % T]
        d, i, a = self.fresh("d"), self.fresh("i"), self.fresh("a")
        s = ["%s := &%s{%s: %s(\"hello\")}" % (d, D, R, T), "var %s %s = %s" % (i, I, d)] + self.show("%s.Read(%d)" % (i, r.randint(0, 7)))
        s += ["%s := %s.Close()" % (a, i)] + self.show(a, d + ".log")
        x, y = self.fresh("x"), self.fresh("ok")
        s += ["%s, %s := %s(%s).(%s)" % (x, y, R, r.choice([d, d + "." + R]), I)] + self.show(y, "%s == nil" % x)
        s += ["%s.%s = %s" % (d, R, r.choice(["nil", d + "." + R, "%s(\"\")" % T])), "try(%s, func() { out(%s, %s.Read(0)) })" % (self.tag(), self.tag(), i)]
        s += ["try(%s, func() { out(%s, any(%s).(fmt.Stringer) == nil) })" % (self.tag(), self.tag(), d)]
        s += ["switch z := any(%s).(type) { case interface{ Foo() }: out(%s, \"foo\"); case %s, error: out(%s, z != nil); default: out(%s, \"none\") }" % (d, self.tag(), I, self.tag(), self.tag())]
        return s

    def s_initswitch(self):
        """statements with an init: a switch's, a type switch's, an if's chain, its names shadowed; a case of several values; no tag"""
        r = self.r
        self.f("init-statements")
        t = r.choice(INTS)
        x, y = self.fresh("x"), self.fresh("y")
        e = self.nc(t, self.ex(t, 2)).s
        s = ["%s := %s" % (x, e), "switch %s := %s & 7; {" % (y, x), "case %s < 2, %s == 5:" % (y, y), "out(%s, \"a\", %s)" % (self.tag(), y), "case %s == 3:" % y, "%s := \"in\"" % y, "out(%s, %s)" % (self.tag(), y), "fallthrough",
             "default:", "out(%s, \"d\", %s)" % (self.tag(), y), "}"]
        s += ["if %s := %s %% 3; %s == 0 {" % (y, x, y), "out(%s, %s)" % (self.tag(), y), "} else if %s := %s + 1; %s > 1 {" % (y + "b", y, y + "b"), "out(%s, %s, %s)" % (self.tag(), y, y + "b"), "} else {", "out(%s, %s, %s)" % (self.tag(), y + "b", y), "}"]
        s += ["switch %s, k := %s, any(%s); v := k.(type) {" % (y, x, x), "case string, nil:", "out(%s, v, %s)" % (self.tag(), y), "case %s:" % t, "out(%s, v+1 == %s+1)" % (self.tag(), y), "}"]
        return s

    def s_funcfields(self):
        """functions in structs, arrays and maps, one that returns functions, a method value of an element, an immediate call's defer"""
        r = self.r
        self.f("func-fields")
        O = self.tname("O")
        self.top += ["type %s struct {\n\tf  func(int) int\n\tgs [2]func() %s\n\tn  int\n}" % (O, O), "func (o *%s) Add(k int) int {\n\to.n += k\n\treturn o.n\n}" % O]
        o, h, m = self.fresh("o"), self.fresh("h"), self.fresh("m")
        s = ["%s := %s{n: %d}" % (o, O, r.randint(0, 9)), "%s.f = %s.Add" % (o, o), "%s.gs[1] = func() %s { %s.n *= 2; return %s }" % (o, O, o, o), "%s := %s.gs[1]()" % (h, o)] + self.show(h + ".n", h + ".gs[0] == nil")
        s += self.show("%s.f(%d)" % (h, r.randint(0, 9))) + self.show(o + ".n", h + ".n")
        s += ["%s := map[string]func(...string) func() string{\"j\": func(a ...string) func() string { return func() string { a[0] += \"!\"; return strings.Join(a, \"-\") } }}" % m]
        k = self.fresh("k")
        s += ["%s := []string{\"p\", \"q\"}" % k, "%s := %s[\"j\"](%s...)" % (k + "f", m, k)] + self.show(k + "f()") + self.show(k, "%s[\"j\"](\"z\")()" % m)
        s += ["func(f func() int) { defer func() { out(%s, f()) }(); out(%s, f()) }(func() int { return %s.Add(1) })" % (self.tag(), self.tag(), o)]
        return s

    def s_arrays2(self):
        """arrays of arrays, of structs and in structs: assignment, comparison, a call's argument and a channel's value are copies"""
        r = self.r
        self.f("array-values")
        S = self.tname("S")
        t = r.choice(INTS)
        self.top += ["type %s struct {\n\tG [2][2]%s\n\tn string\n}" % (S, t), "func (s %s) Mut(i int) %s {\n\ts.G[i%%2][0]++\n\ts.n += \"m\"\n\treturn s\n}" % (S, S)]
        a, b, c, p = self.fresh("a"), self.fresh("b"), self.fresh("c"), self.fresh("p")
        s = ["%s := %s{G: [2][2]%s{{1, 2}, {%s, 4}}}" % (a, S, t, self.ex(t, 1).s), "%s := %s" % (b, a), "%s := &%s.G[1]" % (p, b), "%s[0]--" % p, "%s := %s.Mut(%d)" % (c, b, r.randint(0, 3))]
        s += self.show(a, b, c, "%s == %s" % (a, b), "%s.G == %s.G" % (a, c), "%s.G[0] == %s.G[0]" % (a, b))
        s += ["%s.G[0], %s.G[1] = %s.G[1], %s.G[0]" % (a, a, a, a), "%s := make(chan %s, 1)" % (a + "c", S), "%sc <- %s" % (a, a), "%s.G[1][1] = 9" % a] + self.show("(<-%sc).G" % a) + self.show(a)
        s += ["%s := [...]%s{{n: \"x\"}, 2: {n: \"y\"}}" % (b + "s", S), "for _, e := range %ss { e.n += \"z\"; e.G[0][0] = 7 }" % b, "for i := range %ss { %ss[i].G[1][1] += %s(i) }" % (b, b, t)] + self.show(b + "s", "len(%ss)" % b)
        return s

    def s_goexit(self):
        """runtime.Goexit runs the deferred calls and no recover sees it; a goroutine's panic recovered inside it"""
        self.f("goexit")
        d = self.fresh("d")
        return ["%s := make(chan string, 4)" % d, "go func() {", "defer close(%s)" % d, "defer func() { %s <- fmt.Sprint(\"r\", recover()) }()" % d, "func() { defer func() { %s <- \"inner\" }(); %s }()" % (d, self.r.choice(["runtime.Goexit()", "panic(\"p\")", "return"])),
                "%s <- \"after\"" % d, "}()", "for x := range %s { out(%s, x) }" % (d, self.tag())]

    def s_strs2(self):
        """bytes and strings shared or not, builders, runes ranged and counted, conversions of named byte types"""
        r = self.r
        self.f("string-values")
        B = self.tname("B")
        self.top += ["type %s []byte" % B, "func (b *%s) Write(p []byte) (int, error) {\n\t*b = append(*b, p...)\n\treturn len(p), nil\n}" % B]
        a, b, c = self.fresh("a"), self.fresh("b"), self.fresh("c")
        x = self.strlit()
        s = ["%s := id(%s)" % (a, x), "%s := []byte(%s)" % (b, a), "for i := range %s { %s[i] ^= 0x20 }" % (b, b)] + self.show(a, "string(%s)" % b, "len([]rune(%s))" % a, "string([]rune(%s)) == %s" % (a, a))
        s += ["var %s %s" % (c, B), "fmt.Fprintf(&%s, \"%%v,%%q\", %d, %s)" % (c, r.randint(-99, 99), a), "fmt.Fprint(&%s, %s)" % (c, self.strlit())] + self.show("string(%s)" % c, "strings.ToUpper(string(%s[:2]))" % c)
        s += self.show("strings.Map(func(r rune) rune { if r == 'a' || r > 0x7f { return -1 }; return r + 1 }, %s)" % a, "strings.FieldsFunc(%s, func(r rune) bool { return r == 'b' || r == ' ' })" % self.strlit(), "strings.Compare(%s, %s)" % (a, self.strlit()))
        return s

    def func(self, pure):
        r = self.r
        n = self.tname("f")
        ps = [(self.fresh("a"), self.rplain(1) if pure else self.rtype(1)) for _ in range(r.randint(0, 3))]
        rs = [self.rplain(1) if pure else self.rtype(1) for _ in range(1 if pure else r.randint(0, 2))]
        named = [(self.fresh("r"), t) for t in rs] if rs and self.ch(0.4) else None
        self.cost, self.mult = 0, 1
        self.nodefer = pure
        b = self.body(ps, rs, r.randint(2, 5), named, pure, keep=False)
        self.nodefer = False
        if named:
            self.f("named-results")
        rt = "(%s)" % ", ".join("%s %s" % x for x in named) if named else "(%s)" % ", ".join(map(str, rs)) if len(rs) > 1 else str(rs[0]) if rs else ""
        self.top.append("func %s(%s) %s {\n%s\n}" % (n, ", ".join("%s %s" % p for p in ps), rt, "\n".join(b)))
        self.funcs.append(Func(n, [p[1] for p in ps], rs, self.cost + 1, pure))

    def program(self):
        r = self.r
        for _ in range(r.randint(1, 4)):
            self.mktype()
        for _ in range(r.randint(1, 3)):
            self.func(True)
        for _ in range(r.randint(1, 3)):
            self.func(False)
        # package variables: read and written by the last function alone
        gl = []
        for _ in range(r.randint(0, 3)):
            t = self.rtype(1)
            g = self.tname("G")
            self.scopes, self.pure = [[]], True
            self.top.append("var %s %s = %s" % (g, t, self.ex(t, 2).s))
            self.pure = False
            self.f("package-var")
            gl.append(Var(g, t))
        self.cost, self.mult = 0, 1
        self.scopes = [gl]
        save = self.scopes
        self.loops, self.res, self.depth = [], [], 0
        b = []
        for _ in range(r.randint(5, 12)):
            b += self.stmt()
            if self.ch(0.35):
                b += self.showvars()
        b += self.showvars(6)
        self.top.append("func %smain() {\n%s\n}" % (self.pre, "\n".join(b)))
        return "\n\n".join(self.top)


FOCUS = []  # the kinds of statement a run wants most (--focus: names of STMTS)
AVOID = set()  # known faults a run steps round (--avoid): iter-recover, an iterator that recovers its loop body's panic; nil-call, a nil function's
# call with an argument that writes (both cured in goi's runtime: the next build's)
DECL = re.compile(r"^([a-zA-Z_]\w*(?:, \w+)*) := ")


def used(text):
    """each short declaration's variables used once more (the compiler refuses an unused variable)"""
    res = []
    for l in text.split("\n"):
        res.append(l)
        m = DECL.match(l)
        if m and not l.endswith("{"):
            ns = m.group(1).split(", ")
            res.append("%s = %s" % (", ".join("_" for _ in ns), ", ".join("0" if n == "_" else n for n in ns)))
    return "\n".join(res)


def main():
    a = sys.argv[1:]
    out, drop, feats, seeds = None, set(), None, None
    while a:
        x = a.pop(0)
        if x == "--out":
            out = a.pop(0)
        elif x == "--drop":
            drop = {int(y) for y in a.pop(0).split(",") if y}
        elif x == "--avoid":
            AVOID.update(a.pop(0).split(","))
        elif x == "--focus":
            FOCUS.extend(y for y in a.pop(0).split(",") if y)
        elif x == "--features":
            feats = a.pop(0)
        else:
            seeds = []
            for y in x.split(","):
                lo, _, hi = y.partition("-")
                seeds += range(int(lo), int(hi or lo) + 1)
    seeds = [s for s in seeds if s not in drop]
    with open(out, "w") as f:
        f.write(PRELUDE + "\nfunc ptrto[T any](x T) *T { return &x }\n")
        # one type each for the file: goi's compiled callers reach 16 types' methods of a signature (go/arbace/gotable.edn, :stubs)
        for t in ("string", "int", "uint8", "float32"):
            f.write("\ntype BY []struct {\n\tk T\n\ti int\n}\n\nfunc (s BY) Len() int { return len(s) }\nfunc (s BY) Less(i, j int) bool { return s[i].k < s[j].k || s[i].k == s[j].k && s[i].i < s[j].i }\nfunc (s BY) Swap(i, j int) { s[i], s[j] = s[j], s[i] }\n"
                    .replace("BY", "by" + t.capitalize()).replace("\tk T", "\tk " + t))
        ft = []
        for s in seeds:
            g = G(s)
            f.write("\n// program %d\n%s\n" % (s, used(g.program())))
            ft += ["%d\t%s\t%d\n" % (s, k, v) for k, v in sorted(g.feat.items())]
        f.write("\nfunc main() {\n%s}\n" % "".join('\trun(%d, p%d_main)\n' % (s, s) for s in seeds))
    if feats:
        with open(feats, "a") as f:
            f.writelines(ft)


main()
