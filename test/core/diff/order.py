#!/usr/bin/env python3
"""Random assignments whose place and value see each other's effects, for the core's roads (doc/core/SPEC.md §50, doc/c/SPEC.md §13.3).

Usage: python3 -I order.py --out FILE [--family order] [--drop N[,N...]] [--lines S.N[,S.N...]] SEED...      (gen.py's, for c-diff)

Seeds over 1000 take parts of nested structures and arrays too, and arms a constant condition or _Generic chooses (Gen.nest, arm, part).

One C file: a program a seed of LINES assignments in test/c/run/assign-order.c's shape, each a function pSEED_lN of its own on objects set
afresh, that prints "SEED.N", the letters of the calls in the order they ran and every object. --lines: the assignments left out.

What C leaves open and gcc settles is the subject: the turn of a read, a call, an assignment on either side. Never undefined: an
expression carries the objects it reads and writes outside a call, and two operands no sequence point parts are not joined when one
writes what the other reads or writes; every integer carries the interval of its values. Left out are the limits doc/c/SPEC.md §13.3
names: an operand gcc's fold regroups (a sum in a sum, a product in a product, a bitwise operation in its like, a sign or a
complement in either, an operation with a constant in a comparison, `x % 1`, a comparison its operands' types decide, `x | x`), a variable widened
beside an effect in an operation that is narrowed again (`int i = g + fl()`; seeds over 1000), a comma or a
statement expression as the right operand of an operator whose left one is no variable or whose last part has an effect, or as the left
one of a right one with an effect (to gcc a compound assignment of a value with an effect is a comma, and so are an assignment of a
constant, converted, and any operation on a comma), a compound assignment through a pointer variable that its place changes (`gp[P()] += 1`: gcc reads the pointer twice, and so
stores elsewhere than it read), a `?:` of two equal arms (a comma to gcc), a local that a nested function changes, a structure of variable size.
"""
import random
import sys

LINES = 40
HEAD = """#include <stdio.h>
#include <string.h>
struct s { int x, y; };
struct bf { unsigned f : 5; int i : 7; unsigned long long w : 40; _Bool o : 1; };
static char tr[256];
static int a[3], b[3], bb[3], g, h, *gp, *ip[3];
static long l[3], gl;
static unsigned u;
static short sh[3];
static unsigned char uc;
static volatile int vg, va[3];
static double d, da[3];
static struct s S[3], T0, T1, *gs, *ps[3];
static struct bf B[3], B0, B1, *bp;
static struct nest { struct s in, q[2]; int w[2][2]; } N0, N1;
static int id(int x) { strcat(tr, "i"); return x; }
static int inc(int x) { strcat(tr, "+"); return x + 1; }
static int (*fnp)(int);
/* every object as before a line, small and distinct */
static void z0(void) {
  tr[0] = 0; memset(B, 0, sizeof B);
  for (int k = 0; k < 3; k++) {
    a[k] = 10 + k; b[k] = 1 + k; bb[k] = 20 + k; ip[k] = a; l[k] = 30 + k; sh[k] = 40 + k; va[k] = 50 + k; da[k] = k + .5;
    S[k] = (struct s){60 + k, 70 + k}; ps[k] = S;
  }
  g = 1; h = 2; gp = b; gl = 3; u = 4; uc = 5; vg = 6; d = 1.5; T0 = (struct s){1, 2}; T1 = (struct s){3, 4}; gs = &T0; fnp = id;
  N0 = (struct nest){{1, 2}, {{3, 4}, {5, 6}}, {{7, 8}, {9, 10}}}; N1 = (struct nest){{11, 12}, {{13, 14}, {15, 16}}, {{17, 18}, {19, 20}}};
  B0 = (struct bf){1, -2, 3, 1}; B1 = (struct bf){4, 5, 6, 0}; bp = &B0;
}
/* the effects: P changes every object a value reads, C a few, V, W, L and D none */
static int P(void) {
  strcat(tr, "P"); g = 7; h = 8; b[0] = 9; b[1] = 11; b[2] = 13; bb[0] = 27; bb[1] = 28; bb[2] = 29; gp = bb; gl = 17; u = 18; uc = 19; vg = 21;
  d = 2.5; T0 = (struct s){31, 32}; T1 = (struct s){33, 34}; gs = &T1; fnp = inc; B0 = (struct bf){7, -8, 9, 0}; B1 = (struct bf){10, 11, 12, 1}; bp = &B1;
  N0 = (struct nest){{41, 42}, {{43, 44}, {45, 46}}, {{47, 48}, {49, 50}}}; N1 = (struct nest){{51, 52}, {{53, 54}, {55, 56}}, {{57, 58}, {59, 60}}};
  return 1;
}
static int C(int k) { strcat(tr, "c"); g += 2; b[0] = 14; gs = &T1; T0.x = 35; d = 3.5; gl = 23; B0.f = 13; return k; }
static int V(void) { strcat(tr, "V"); return 5; }
static int W(void) { strcat(tr, "W"); return 6; }
static long L(void) { strcat(tr, "L"); return 4; }
static double D(void) { strcat(tr, "D"); return 2.25; }
static int rd(void) { strcat(tr, "r"); return g + b[0]; }
static int ab(int x, int y) { strcat(tr, "f"); return x - y; }
static int sx(struct s p) { strcat(tr, "x"); return p.x; }
static int at(int *p) { strcat(tr, "*"); return p[0]; }
static struct s mk(int x) { strcat(tr, "m"); return (struct s){x, g}; }
static struct s Vs(void) { strcat(tr, "s"); return T0; }
static struct s *Vsp(void) { strcat(tr, "S"); return gs; }
static int *Vip(void) { strcat(tr, "p"); return gp; }
static int (*Vf(void))(int) { strcat(tr, "F"); return fnp; }
static int wh(int *p) { for (int k = 0; k < 3; k++) { if (p == a + k) return k; if (p == b + k) return 10 + k; if (p == bb + k) return 20 + k; } return 99; }
static void out(int seed, int n) {
  printf("%d.%d %s |", seed, n, tr);
  for (int k = 0; k < 3; k++) printf(" %d %d %d %d %ld %d %d %g %d %d %d", a[k], b[k], bb[k], wh(ip[k]), l[k], sh[k], va[k], da[k], S[k].x, S[k].y, ps[k] == &T0 ? -1 : ps[k] == &T1 ? -2 : (int)(ps[k] - S));
  for (int k = 0; k < 3; k++) printf(" %d %d %llu %d", B[k].f, B[k].i, (unsigned long long)B[k].w, B[k].o);
  printf(" | %d %d %d %ld %u %d %d %g | %d %d %d %d %d", g, h, wh(gp), gl, u, uc, vg, d, T0.x, T0.y, T1.x, T1.y, gs == &T1);
  printf(" | %d %d %llu %d %d %d %llu %d %d\\n", B0.f, B0.i, (unsigned long long)B0.w, B0.o, B1.f, B1.i, (unsigned long long)B1.w, B1.o, bp == &B1);
}
"""
# an object read outside a call stands for its class: what a pointer may name with it
SMALL = (-10000, 10000)
RANGE = {"(char)": ("i", -128, 127), "(short)": ("i", -32768, 32767), "(unsigned char)": ("i", 0, 255), "(_Bool)": ("i", 0, 1),
         "(int)": ("i", -2**31, 2**31 - 1), "(long)": ("l", -2**63, 2**63 - 1), "(unsigned)": ("u", 0, 2**32 - 1)}
FULL = {"i": (-2**31, 2**31 - 1), "l": (-2**63, 2**63 - 1), "u": (0, 2**32 - 1)}
NONE = frozenset()
CALLS = ("P", "C", "V", "W", "L", "D", "rd", "id", "inc", "fnp", "Vs", "Vsp", "Vip", "Vf", "mk", "ab", "sx", "at", "fnp)", "inc)", "Vf()")


class X:
    """an expression: its text (parenthesized where it is an operation), its type (i l u d int-like, s, p), the interval of its values,
    the classes read and written outside a call, k: var, call, op with its operator, comma, lit or other"""
    def __init__(self, x, t, lo=0, hi=0, r=NONE, w=NONE, k="other"):
        self.x, self.t, self.lo, self.hi, self.r, self.w, self.k, self.c = x, t, lo, hi, frozenset(r), frozenset(w), k, None

    def eff(self):
        """an effect in it: a call, a volatile's read, an assignment"""
        return bool(self.w) or any(f + "(" in self.x for f in CALLS)


def comma(v):
    """the kind of a comma expression whose last part is v"""
    return "comma!" if v.eff() else "comma"


def moved(q):
    """a place through a pointer variable, with a call beside it that may change the variable"""
    return bool(q.r & {"gp", "gs", "bp"}) and q.eff()


def bare(e):
    """e's text without its parentheses"""
    return e.c or e.x.replace("(", "").replace(")", "")


def same(e, c):
    """e, bare's text of it c: what gcc's fold leaves of a constant condition"""
    e.c = c
    return e


def clash(*es):
    return any(p.w & (q.r | q.w) or q.w & p.r for i, p in enumerate(es) for q in es[i + 1:])


def rw(*es):
    return {"r": frozenset().union(*(e.r for e in es)), "w": frozenset().union(*(e.w for e in es))}


class Gen:
    def __init__(self, seed):
        self.rnd = random.Random("core-order-1:%d" % seed)
        self.deep = seed > 1000

    def p(self, x):
        return self.rnd.random() < x

    def ch(self, xs):
        return self.rnd.choice(xs)

    def lit(self, lo=0, hi=9):
        v = self.rnd.randint(lo, hi)
        return X(str(v), "i", v, v, k="lit")

    def joined(self, f, *gens):
        """f of operands no sequence point parts: made until none writes what another reads or writes"""
        for _ in range(20):
            es = [q() for q in gens]
            if not clash(*es):
                return f(*es)
        return self.leaf()

    # -- places: (text, type, reads and writes of its own, the class stored to, the interval of its values)
    def index(self, dp=1):
        """an index, 0 to 2"""
        c = self.rnd.randint(0, 13)
        k = self.rnd.randint(0, 2)
        if c < 6:
            return X("P()", "i", 1, 1, k="call") if self.p(.8) else X("P() + 1", "i", 2, 2)
        if c == 6:
            return X("C(%d)" % k, "i", k, k, k="call")
        if c == 7:
            return X(self.ch(["V() - 4", "W() - 5", "L() - 3"]), "i", 1, 1)
        if c == 8:
            v = self.ch([("g", "g"), ("h", "h"), ("b[0]", "b"), ("*gp", "b gp"), ("gs->x", "T gs"), ("gl", "gl"), ("uc", "uc"), ("bp->f", "B bp")])
            return X("%s & 1" % v[0], "i", 0, 1, r=v[1].split())
        if c == 9:
            return X("(V(), %d)" % k, "i", k, k)
        if c == 10:
            return X("vg & 1", "i", 0, 1, w=["vg"])
        if c == 11:
            return X("id(%d)" % k, "i", k, k, k="call")
        if c == 12:
            return X("g++ & 1", "i", 0, 1, r=["g"], w=["g"])
        return X(str(k), "i", k, k, k="lit")

    def place(self, kinds="ildusbvpqBG"):
        """a place of a kind: i int, l long, d double, u narrow, s structure, b bit-field, v volatile, p pointer, q structure's pointer, B member"""
        k = self.ch(kinds)
        i = self.index()
        own = {"r": i.r, "w": i.w}

        def at(x, t, c, **o):
            return X(x % i.x, t, *SMALL, r=i.r | set(o.get("r", ())), w=i.w, k=c)
        if k == "i":
            c = self.rnd.randint(0, 6)
            if c < 4:
                return at("a[%s]", "i", "a")
            if c == 4:
                return at("gp[%s]", "i", "b", r=["gp"])
            if c == 5:
                return X("*(%s, &a[1])" % i.x, "i", *SMALL, k="a", **own)
            return X("*Vip()", "i", *SMALL, k="b")
        if k == "l":
            return at("l[%s]", "l", "l")
        if k == "d":
            return at("da[%s]", "d", "da")
        if k == "u":
            return at("sh[%s]", "i", "sh")
        if k == "s":
            return at("S[%s]", "s", "S") if self.p(.8) else X("*gs", "s", r=["gs"], k="T")
        if k == "b":
            m = self.ch("fiwo")
            q, c, r = self.ch([("B[%s]." % i.x, "B", i), ("(&B[%s])->" % i.x, "B", i), ("bp->", "B", None)])
            return X(q + m, "b", 0, 31, r=(r.r if r else {"bp"}), w=(r.w if r else NONE), k=c)
        if k == "v":
            return at("va[%s]", "i", "va") if self.p(.7) else X("vg", "i", *SMALL, k="vg")
        if k == "p":
            return at("ip[%s]", "p", "ip")
        if k == "q":
            return at("ps[%s]", "q", "ps")
        if k == "B":
            return self.ch([at("S[%s].x", "i", "S"), at("S[%s].y", "i", "S"), at("(&S[%s])->y", "i", "S"), X("gs->x", "i", *SMALL, r=["gs"], k="T"),
                            X("Vsp()->y", "i", *SMALL, k="T")])
        return self.ch([X("g", "i", *SMALL, k="g"), X("gl", "l", *SMALL, k="gl"), X("*gp", "i", *SMALL, r=["gp"], k="b"), X("T0.x", "i", *SMALL, k="T"),
                        X("uc", "i", 0, 255, k="uc"), X("b[0]", "i", *SMALL, k="b"), X("d", "d", *SMALL, k="d")])

    # -- values
    def nest(self, n):
        """a structure of structures and arrays, or what a comma, an assignment or a constant condition leaves of one (seeds over 1000)"""
        c = self.rnd.randint(0, 7)
        x = self.ch(["N0", "N0", "N1"])
        if c < 2 or n <= 0:
            return X(x, "n", r=["N"], k="svar")
        if c < 5:
            q, v = self.value(n - 1), self.nest(n - 1)
            return X("(%s, %s)" % (q.x, v.x), "n", k="comma", **rw(q, v))
        if c == 5:
            return X("(N1 = N0)", "n", r=["N"], w=["N"], k="asg")
        return self.arm(self.nest(n - 1), self.nest(n - 1))

    def arm(self, v, z):
        """v chosen by a constant, z the arm never evaluated"""
        if bare(v) == bare(z):
            return v
        c = self.rnd.randint(0, 5)
        if c == 5 and (v.k == "call" or v.t in "sn" and v.k != "svar"):  # (an object is no value in _Generic: its own order)
            return X("_Generic(1, int: %s, long: %s)" % (v.x, z.x), v.t, v.lo, v.hi, r=v.r, w=v.w, k=v.k)
        f = ["(1 ? %s : %s)", "(!0 ? %s : %s)", "((2 > 1) ? %s : %s)", "(sizeof(int) == 4 ? %s : %s)", "((3 && 2) ? %s : %s)"][c % 5]
        if self.p(.4):
            return same(X("(0 ? %s : %s)" % (z.x, v.x), v.t, v.lo, v.hi, r=v.r, w=v.w, k=v.k), bare(v))
        return same(X(f % (v.x, z.x), v.t, v.lo, v.hi, r=v.r, w=v.w, k=v.k), bare(v))

    def part(self, n, whole):
        """a structure (whole) or an int of a nest"""
        b = self.nest(n)
        ix = [self.ch([X("0", "i"), X("1", "i"), X("V() - 4", "i", 1, 1), X("g & 1", "i", 0, 1, r=["g"])]) for _ in range(2)]
        i, j = ix
        if clash(b, i, j):
            i = j = X("1", "i")
        t = self.ch([".in", ".q[%s]" % i.x])
        o = rw(b, i) if "[" in t else rw(b)
        if whole:
            return same(X("(%s)%s" % (b.x, t), "s", k="svar", **o), bare(b) + t)
        if self.p(.4):
            return same(X("(%s).w[%s][%s]" % (b.x, i.x, j.x), "i", *SMALL, k="member", **rw(b, i, j)), "%s.w %s %s" % (bare(b), i.x, j.x))
        m = self.ch("xy")
        return same(X("(%s)%s.%s" % (b.x, t, m), "i", *SMALL, k="member", **o), "%s%s.%s" % (bare(b), t, m))

    def var(self):
        x, t, lo, hi, r = self.ch([("g", "i", *SMALL, "g"), ("g", "i", *SMALL, "g"), ("h", "i", *SMALL, "h"), ("*gp", "i", *SMALL, "gp b"), ("gp[1]", "i", *SMALL, "gp b"),
                                   ("b[0]", "i", *SMALL, "b"), ("gs->x", "i", *SMALL, "gs T"), ("gs->y", "i", *SMALL, "gs T"), ("T0.x", "i", *SMALL, "T"),
                                   ("gl", "l", *SMALL, "gl"), ("u", "u", 0, 10000, "u"), ("uc", "i", 0, 255, "uc"), ("d", "d", *SMALL, "d"),
                                   ("B0.f", "i", 0, 31, "B"), ("bp->i", "i", -64, 63, "bp B"), ("bp->w", "l", 0, 10000, "bp B"), ("B0.o", "i", 0, 1, "B"),
                                   ("a[0]", "i", *SMALL, "a"), ("S[0].y", "i", *SMALL, "S")])
        return X(x, t, lo, hi, r=r.split(), k="var")

    def leaf(self):
        c = self.rnd.randint(0, 9)
        if c < 5:
            return self.var()
        if c == 5:
            return X(self.ch(["vg", "va[1]"]), "i", *SMALL, w=["vg", "va"], k="volatile")
        if c == 6:
            return self.lit()
        return self.ch([X("V()", "i", 5, 5, k="call"), X("W()", "i", 6, 6, k="call"), X("L()", "l", 4, 4, k="call"), X("D()", "d", 2, 3, k="call"),
                        X("rd()", "i", -20000, 20000, k="call"), X("C(3)", "i", 3, 3, k="call")])

    def intv(self, n):
        """an int argument: a value that fits"""
        for _ in range(20):
            e = self.value(n)
            if e.t != "d" and FULL["i"][0] / 4 < e.lo and e.hi < FULL["i"][1] / 4:
                return e
        return self.lit()

    def cond(self, n):
        a = self.value(n)
        if self.p(.6):
            return a
        return self.joined(lambda x, y: X("(%s %s %s)" % (x.x, self.ch(["==", "<", ">", "!="]), y.x), "i", 0, 1, k="op==", **rw(x, y)) if x.hi >= y.lo and y.hi >= x.lo and not (self.deep and bare(x) == bare(y)) else x,
                           lambda: self.plain(n - 1), lambda: self.plain(n - 1))

    def plain(self, n):
        """an operand gcc's fold does not regroup: no operation"""
        for _ in range(30):
            e = self.value(n)
            if not e.k.startswith("op") and not e.k.startswith("comma"):
                return e
        return self.leaf()

    def binary(self, n):
        o = self.ch(["+", "+", "-", "*", "&", "|", "^", "/", "%", "<<", ">>", "==", "<", "&&", "||"])
        if o in ("&&", "||"):
            x, y = self.value(n), self.value(n)
            return X("(%s %s %s)" % (x.x, o, y.x), "i", 0, 1, k="op==", **rw(x, y))
        if o in ("/", "%", "<<", ">>"):
            x = self.value(n)
            y = self.ch([self.lit(2, 3), X("V()", "i", 5, 5, k="call")])
            if x.t == "d" or (o == "<<" and (x.lo < 0 or x.hi > 2**20)):
                return x
            lo, hi = {"/": (min(x.lo, 0), max(x.hi, 0)), "%": (-4 if x.lo < 0 else 0, 4), "<<": (0, x.hi * 32), ">>": (min(x.lo, 0), max(x.hi, 0))}[o]
            return X("(%s %s %s)" % (x.x, o, y.x), "i" if x.t == "i" and y.t == "i" else x.t, lo, hi, k="op" + o if not x.k.startswith("comma") else "comma!", **rw(x, y))

        def made(x, y):
            like = {"+": "+-*~n<", "-": "+-*~n<", "*": "+-*~n</", "&": "&~", "|": "|~", "^": "^~", "==": "+-*~n^&|</%=", "<": "+-*~n^&|</%="}[o]
            for e in (x, y):
                if e.k.startswith("op") and e.k[2] in like:
                    return None
            if y.k == "comma!" or y.k == "comma" and not (x.k == "var" and x.t != "d") or x.k.startswith("comma") and y.eff():
                return None
            if bare(x) == bare(y):  # (x | x is x)
                return None
            if o in "==<" and (x.hi < y.lo or y.hi < x.lo):  # (its types may decide it)
                return None
            t = "d" if "d" in (x.t, y.t) else "l" if "l" in (x.t, y.t) else "u" if "u" in (x.t, y.t) else "i"
            if self.deep and t == "l" and o in "+*&|^" and x.k == "var" and x.t != "l" and y.eff():  # (gcc computes it narrow where it is narrowed)
                return None
            if t == "d" and o in "&|^":
                return None
            if t == "u" and min(x.lo, y.lo) < 0:
                return None
            c = [x.lo + y.lo, x.hi + y.hi] if o == "+" else [x.lo - y.hi, x.hi - y.lo] if o == "-" else \
                [p * q for p in (x.lo, x.hi) for q in (y.lo, y.hi)] if o == "*" else [0, 1] if o in "==<" else None
            if c is None:
                m = 1
                while m <= max(abs(v) for v in (x.lo, x.hi, y.lo, y.hi)):
                    m *= 2
                c = [0 if min(x.lo, y.lo) >= 0 else -m, m - 1]
            if o in "==<":
                t = "i"
            lo, hi = min(c), max(c)
            if t != "d" and not (FULL[t][0] < lo and hi < FULL[t][1]) or t == "d" and max(-lo, hi) > 10**12:
                return None
            return X("(%s %s %s)" % (x.x, o, y.x), t, lo, hi, k="op" + o if not (x.k + y.k).count("comma") else "comma!", **rw(x, y))
        for _ in range(20):
            e = self.joined(made, lambda: self.value(n), lambda: self.value(n))
            if e:
                return e
        return self.leaf()

    def call(self, n):
        c = self.rnd.randint(0, 9)
        if c < 3:
            x = self.intv(n)
            f = self.ch(["id", "inc", "C"])
            return X("%s(%s)" % (f, x.x), "i", x.lo, x.hi + 1, k="call", **rw(x))
        if c < 5:
            return self.joined(lambda x, y: X("ab(%s, %s)" % (x.x, y.x), "i", x.lo - y.hi, x.hi - y.lo, k="call", **rw(x, y)), lambda: self.intv(n), lambda: self.intv(n))
        if c == 5:
            f = self.ch([X("fnp", "f", r=["fnp"]), X("(*fnp)", "f", r=["fnp"]), X("Vf()", "f")])
        elif c == 6:
            q = self.cond(n)
            f = X("(%s ? id : %s)" % (q.x, self.ch(["inc", "fnp"])), "f", r=q.r | {"fnp"}, w=q.w)
        elif c == 7:
            s = self.struct(n)
            return X("sx(%s)" % s.x, "i", *SMALL, k="call", **rw(s))
        else:
            q = self.pointer(n)
            return X("at(%s)" % q.x, "i", *SMALL, k="call", **rw(q))
        return self.joined(lambda f, x: X("%s(%s)" % (f.x, x.x), "i", x.lo, x.hi + 1, k="call", **rw(f, x)), lambda: f, lambda: self.intv(n))

    def struct(self, n):
        if self.deep and n > 0 and self.p(.4):
            return self.part(n - 1, True) if self.p(.6) else self.arm(self.struct(n - 1), self.struct(n - 1))
        c = self.rnd.randint(0, 10 if n > 0 else 4)
        if c < 4:
            x, r = self.ch([("T0", ["T"]), ("*gs", ["T", "gs"]), ("Vs()", []), ("*Vsp()", ["T"]), ("T1", ["T"])])
            return X(x, "s", r=r, k="svar")
        if c == 4 or c == 5:
            x = self.intv(n - 1)
            return X("mk(%s)" % x.x, "s", k="call", **rw(x))
        if c == 6:
            i = self.index()
            return X("S[%s]" % i.x, "s", k="svar", r=i.r | {"S"}, w=i.w)
        if c == 7:
            q, s = self.value(n - 1), self.struct(n - 1)
            return X("(%s, %s)" % (q.x, s.x), "s", k="comma", **rw(q, s))
        if c == 8:
            q, s, z = self.cond(n - 1), self.struct(n - 1), self.struct(n - 1)
            return X("(%s ? %s : %s)" % (q.x, s.x, z.x), "s", k="cond", **rw(q, s, z)) if bare(s) != bare(z) else s
        if c == 9:
            return self.joined(lambda x, y: X("(struct s){%s, %s}" % (x.x, y.x), "s", k="lits", **rw(x, y)), lambda: self.intv(n - 1), lambda: self.intv(n - 1))
        v = self.struct(n - 1)
        return X("(T1 = %s)" % v.x, "s", k="asg", r=v.r, w=v.w | {"T"}) if "T" not in v.w else v

    def pointer(self, n):
        """a pointer to an int with one more after it"""
        c = self.rnd.randint(0, 8)
        if c < 3:
            return X("gp", "p", r=["gp"], k="pvar")
        if c == 3:
            return X("Vip()", "p", k="call")
        if c == 4:
            i = self.index()
            return X("&b[(%s) %% 2]" % i.x, "p", r=i.r, w=i.w)
        if c == 5:
            return X("(gp + %d)" % self.rnd.randint(0, 1), "p", r=["gp"], k="op+")
        if c == 6:
            q = self.value(n - 1)
            return X("(%s, gp)" % q.x, "p", r=q.r | {"gp"}, w=q.w, k="comma")
        if c == 7:
            q = self.cond(n - 1)
            return X("(%s ? gp : a)" % q.x, "p", r=q.r | {"gp"}, w=q.w)
        return self.ch([X("&gp[1]", "p", r=["gp"]), X("b", "p"), X("(gp = bb)", "p", w=["gp"])])

    def assigned(self, n):
        """an assignment as a value: the object's type"""
        q = self.place("ildubvBG")
        o = self.ch(["=", "=", "=", "+=", "-=", "|=", "++", "--", "post++", "post--"])
        if q.t == "b" and o != "=":
            o = "="
        if q.t == "d" and o == "|=":
            o = "="
        t = "i" if q.t == "b" else q.t
        rng = SMALL if q.k != "uc" else (0, 255)
        if o[-2:] in ("++", "--"):
            x = "(%s)%s" % (q.x, o[4:]) if o.startswith("post") else "%s(%s)" % (o, q.x)
            return X("(%s)" % x, t, *rng, r=q.r | {q.k}, w=q.w | {q.k}, k="asg")
        for _ in range(20):
            v = self.value(n)
            if v.t == "d" and q.t != "d" or v.lo < -100 or v.hi > 100 or clash(q, v) or q.k in v.w or q.k in q.w:
                continue
            if q.t == "b":
                m = q.x[-1]
                if v.lo < 0 or v.hi > {"f": 31, "i": 63, "w": 10**9, "o": 1}[m]:
                    continue
            if o != "=" and moved(q):
                continue
            return X("(%s %s %s)" % (q.x, o, v.x), t, *rng, r=q.r | v.r | (set() if o == "=" else {q.k}), w=q.w | v.w | {q.k}, k="comma!" if o != "=" and v.eff() or v.k == "lit" else "asg")
        return self.leaf()

    def value(self, n):
        if n <= 0:
            return self.leaf()
        if self.deep and self.p(.3):
            if self.p(.6):
                return self.part(n - 1, False)
            v, z = self.value(n - 1), self.value(n - 1)
            return self.arm(v, z) if v.t == z.t else v
        c = self.rnd.randint(0, 23)
        if c < 4:
            return self.leaf()
        if c < 8:
            return self.binary(n - 1)
        if c < 12:
            return self.call(n - 1)
        if c < 15:
            return self.assigned(n - 1)
        if c == 15 or c == 16:
            q, v = self.value(n - 1), self.value(n - 1)
            return X("(%s, %s)" % (q.x, v.x), v.t, v.lo, v.hi, k=comma(v), **rw(q, v))
        if c == 17 or c == 18:
            q, v, z = self.cond(n - 1), self.value(n - 1), self.value(n - 1)
            if bare(v) == bare(z) or "u" in (v.t, z.t) and min(v.lo, z.lo) < 0:
                return v
            t = "d" if "d" in (v.t, z.t) else "l" if "l" in (v.t, z.t) else "u" if "u" in (v.t, z.t) else "i"
            return X("(%s ? %s : %s)" % (q.x, v.x, z.x), t, min(v.lo, z.lo), max(v.hi, z.hi), k="cond", **rw(q, v, z))
        if c == 19:
            v = self.value(n - 1)
            f = self.ch(sorted(RANGE) + ["(double)"])
            if f == "(double)":
                return X("%s%s" % (f, v.x), "d", v.lo, v.hi, k=v.k if v.k.startswith(("op", "comma")) else "conv", **rw(v))
            t, lo, hi = RANGE[f]
            if v.t == "d" and not (lo < v.lo and v.hi < hi) and f != "(_Bool)":
                return v
            if lo <= v.lo and v.hi <= hi and f != "(_Bool)":
                lo, hi = v.lo, v.hi
            return X("%s%s" % (f, v.x), t, lo, hi, k=v.k if v.k.startswith(("op", "comma")) else "conv", **rw(v))
        if c == 20:
            v = self.value(n - 1)
            o = self.ch("-~!")
            if o == "!":
                return X("(!%s)" % v.x, "i", 0, 1, k="comma!" if v.k.startswith("comma") else "op==", **rw(v))
            if v.t in "du" or v.lo < -10**9 or v.hi > 10**9:
                return v
            return X("(%s%s)" % (o, v.x), v.t, -v.hi - 1, -v.lo, k="comma!" if v.k.startswith("comma") else "opn" if o == "-" else "op~", **rw(v))
        if c == 21:
            s = self.struct(n - 1)
            return X("(%s).%s" % (s.x, self.ch("xy")), "i", *SMALL, k="member", **rw(s))
        if c == 22:
            q = self.pointer(n - 1)
            return X(self.ch(["*(%s)", "(%s)[1]"]) % q.x, "i", *SMALL, r=q.r | {"a", "b"}, w=q.w, k="deref")
        q, v = self.value(n - 1), self.value(n - 1)
        if self.p(.5):
            return X("({ %s; %s; })" % (q.x, v.x), v.t, v.lo, v.hi, k=comma(v), **rw(q, v))
        ty = {"i": "int", "l": "long", "u": "unsigned", "d": "double"}[v.t]
        return X("({ %s t = %s; t; })" % (ty, v.x), v.t, v.lo, v.hi, k="comma!", **rw(v))

    # -- lines
    def store(self, n):
        q = self.place()
        for _ in range(60):
            o = "="
            if q.t == "s":
                v = self.struct(n)
            elif q.t == "p":
                v = self.pointer(n)
            elif q.t == "q":
                v = self.ch([X("gs", "q", r=["gs"]), X("Vsp()", "q"), X("(%s, gs)" % self.value(n - 1).x, "q", r=["gs"]), X("&S[1]", "q")])
                if "," in v.x and "g" in v.x[:-5]:
                    v = X("(V(), gs)", "q", r=["gs"])
            else:
                v = self.value(n) if self.p(.85) else self.assigned(n)
                if self.p(.3):
                    o = self.ch(["+=", "-=", "*=", "|=", "^=", "&=", "<<=", "/=", "%="])
                    if o in ("/=", "%=", "<<="):
                        v = self.ch([X("V()", "i", 5, 5), X("(%s, 2)" % self.value(n - 1).x, "i", 2, 2, w=["?"]), X("(id(%d) + 1)" % self.rnd.randint(0, 3), "i", 1, 4), X("(%s & 1) + 1" % self.ch(["g", "h"]), "i", 1, 2, r=["g", "h"])])
                        if "?" in v.w:
                            continue
                    if "d" in (q.t, v.t) and o in ("|=", "^=", "&=", "<<=", "%=") or q.x.endswith(".o") or q.x.endswith(">o"):
                        o = "="
                    if o != "=" and max(-v.lo, v.hi) > 10000:
                        continue
                    if o == "<<=" and q.x.endswith((".i", ">i")):  # (B0's is negative)
                        o = "="
                    if o == "<<=" and q.t != "b" and q.lo < 0 and q.k not in ("a", "l", "sh", "S", "g", "gl", "uc"):
                        o = "="
            if v.t == "d" and q.t != "d" and max(-v.lo, v.hi) > 120:
                continue
            if v.t == "d" and q.t == "b" and v.lo < 0:
                continue
            if clash(q, v) or q.k in v.w or q.k in q.w or o != "=" and moved(q):
                continue
            if not (v.r or v.w or "(" in v.x):  # (a constant sees nothing)
                continue
            return "%s %s %s" % (q.x, o, v.x)
        return None

    def line(self):
        while True:
            s = self.store(self.rnd.randint(1, 4))
            if s and "(" in s and 12 < len(s) < 160 and any(f + "(" in s for f in CALLS):
                return s


def program(seed, skip):
    g, seen, ls = Gen(seed), set(), []
    while len(ls) < LINES:
        s = g.line()
        if s not in seen:
            seen.add(s)
            ls.append(s)
    keep = [n for n in range(1, LINES + 1) if "%d.%d" % (seed, n) not in skip]
    return ["/* seed %d, family order */" % seed] + ["static void p%d_l%d(void) { z0(); %s; out(%d, %d); }" % (seed, n, ls[n - 1], seed, n) for n in keep], keep


def main():
    a, out, seeds, drop, skip = sys.argv[1:], None, [], set(), set()
    while a:
        x = a.pop(0)
        if x == "--family":
            a.pop(0)
        elif x == "--out":
            out = a.pop(0)
        elif x == "--trace":
            pass
        elif x == "--drop":
            drop = {int(y) for y in a.pop(0).split(",") if y}
        elif x == "--lines":
            skip = {y for y in a.pop(0).split(",") if y}
        elif "-" in x[1:]:
            lo, hi = x.split("-")
            seeds += range(int(lo), int(hi) + 1)
        else:
            seeds.append(int(x))
    if not seeds:
        print(__doc__, file=sys.stderr)
        return 2
    text, calls = [HEAD], []
    for s in seeds:
        if s not in drop:
            ls, keep = program(s, skip)
            text += ls
            calls += ["  " + " ".join("p%d_l%d();" % (s, n) for n in keep)]
    text = "\n".join(text + ["int main(void) {"] + calls + ["  return 0;", "}"]) + "\n"
    if out:
        with open(out, "w") as f:
            f.write(text)
    else:
        sys.stdout.write(text)
    return 0


if __name__ == "__main__":
    sys.exit(main())
