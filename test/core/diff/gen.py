#!/usr/bin/env python3
"""Random C programs of defined behaviour for the core's roads (doc/core/SPEC.md §50).

Usage: python3 -I gen.py --out FILE [--family F[,F...]] [--trace] [--drop N[,N...]] SEED...

One C file holding a program a seed, each its own types, objects and functions under the prefix pSEED_, and a main that runs
them in turn; a program prints lines "SEED.POINT HASH", the running checksum at each point, so the first line that differs is
near its cause (--trace: every value given to the checksum on a line of its own). A local that nothing reads is given to it whole, at
its declaration or after its last write (seen; until gen-seeds-1224 most of them were computed for nothing, two or three a program). The same seed, family and generator give the
same program. The family "all" is every family in turn, seed S the family S modulo their number (--families prints them, "unused" after
them, which "all" does not draw: objects, values, labels, functions and parameters that nothing uses, s_unused).

Defined by construction: every integer expression carries the interval of its values, and an operator is printed on operands
whose intervals exclude overflow, a shift past the width and a division by zero, else the operands are narrowed first (a mask,
a remainder, a cast, a shift); every expression carries the objects it reads and writes, and two operands no sequence point
parts are never joined when one writes what the other reads or writes; every object has an initializer; a pointer carries the
interval of its places in its array; a floating expression carries the bound of its magnitude and never makes a NaN or an
infinity. What gcc defines and ISO C leaves to it (conversions to a signed type, a negative value's >>, a union's other member
read) is used, both of gcc and of clang.
"""
import random
import re
import sys

# ------------------------------------------------------------------------------------------------------------------ types


class T:
    """an arithmetic type: its name, width, signedness, rank and kind (int, float)"""

    def __init__(self, name, w, s, rank, kind="int"):
        self.name, self.w, self.s, self.rank, self.kind = name, w, s, rank, kind
        if kind == "int":
            self.lo, self.hi = (-(1 << (w - 1)), (1 << (w - 1)) - 1) if s else (0, (1 << w) - 1)

    def as_enum(self, name):
        t = T(name, self.w, self.s, self.rank)
        t.canon = self
        return t


BOOL = T("_Bool", 1, False, 0)
CHAR, SCHAR, UCHAR = T("char", 8, True, 1), T("signed char", 8, True, 1), T("unsigned char", 8, False, 1)
SHORT, USHORT = T("short", 16, True, 2), T("unsigned short", 16, False, 2)
INT, UINT = T("int", 32, True, 3), T("unsigned", 32, False, 3)
LONG, ULONG = T("long", 64, True, 4), T("unsigned long", 64, False, 4)
LLONG, ULLONG = T("long long", 64, True, 5), T("unsigned long long", 64, False, 5)
I128, U128 = T("__int128", 128, True, 6), T("unsigned __int128", 128, False, 6)
FLOAT, DOUBLE = T("float", 32, True, 10, "float"), T("double", 64, True, 11, "float")
UNSIGNED = {INT: UINT, LONG: ULONG, LLONG: ULLONG, I128: U128}
FLIM = {FLOAT: 1 << 66, DOUBLE: 1 << 80}  # the bound of what a floating object holds


def canon(t):
    return getattr(t, "canon", t)


def size(t):
    """how many arithmetic values an object of type t holds"""
    return t.n * size(t.el) if isinstance(t, Arr) else sum(size(m[1]) for m in t.members) if isinstance(t, Rec) else 1


def promote(t, bw=None):
    t = canon(t)
    if t.kind == "float":
        return t
    if bw is not None:
        return INT if bw < 32 or (bw == 32 and t.s) else UINT if bw == 32 else t
    return INT if t.rank < 3 else t


def usual(a, b):
    if a.kind == "float" or b.kind == "float":
        return DOUBLE if DOUBLE in (a, b) else FLOAT
    if a is b:
        return a
    if a.s == b.s:
        return a if a.rank > b.rank else b
    u, s = (b, a) if a.s else (a, b)
    if u.rank >= s.rank:
        return u
    return s if s.w > u.w else UNSIGNED[s]


class Arr:
    kind = "array"

    def __init__(self, el, n):
        self.el, self.n = el, n


class Rec:
    """a struct or union: its tag, members (name, type, bit-field width or None)"""
    kind = "rec"

    def __init__(self, tag, members, union=False):
        self.tag, self.members, self.union = tag, members, union
        self.name = ("union " if union else "struct ") + tag


class Fun:
    """a function's type for pointers to it: its return type and parameters"""
    kind = "fun"

    def __init__(self, ret, params, name):
        self.ret, self.params, self.name = ret, params, name


# ------------------------------------------------------------------------------------------------------------ expressions

COMMA, ASSIGN, COND, LOR, LAND, BOR, XOR, BAND, EQ, REL, SHIFT, ADD, MUL, UNARY, POST, PRIM = range(1, 17)
BINPREC = {"|": BOR, "^": XOR, "&": BAND, "==": EQ, "!=": EQ, "<": REL, ">": REL, "<=": REL, ">=": REL, "<<": SHIFT,
           ">>": SHIFT, "+": ADD, "-": ADD, "*": MUL, "/": MUL, "%": MUL}
NONE = frozenset()


class E:
    """an expression: its text and precedence, its type, the interval of its values, the objects read and written"""

    __slots__ = ("x", "p", "t", "lo", "hi", "r", "w", "nz", "bw", "cost")

    def __init__(self, x, p, t, lo, hi, r=NONE, w=NONE, nz=False, bw=None, cost=1):
        self.x, self.p, self.t, self.lo, self.hi, self.r, self.w = x, p, t, lo, hi, r, w
        self.nz = nz or (t.kind == "int" and (lo > 0 or hi < 0))
        self.bw, self.cost = bw, cost


class LV:
    """an lvalue: its text, type, the interval of what it holds, its object's region, the regions its address reads"""

    __slots__ = ("x", "p", "t", "lo", "hi", "region", "r", "w", "bw", "vol")

    def __init__(self, x, p, t, region, r=NONE, w=NONE, bw=None, lo=None, hi=None, vol=False):
        self.x, self.p, self.t, self.region, self.r, self.w, self.bw, self.vol = x, p, t, region, r, w, bw, vol
        if t.kind == "float":
            self.lo, self.hi = -FLIM[t], FLIM[t]
        elif bw is not None and t is not BOOL:
            self.lo, self.hi = (-(1 << (bw - 1)), (1 << (bw - 1)) - 1) if t.s else (0, (1 << bw) - 1)
        else:
            self.lo, self.hi = t.lo, t.hi
        if lo is not None:
            self.lo, self.hi = lo, hi


def clash1(ws, xs):
    for a in ws:
        for b in xs:
            if a == b or (a[0] == "*" and b[0] in "g*") or (b[0] == "*" and a[0] == "g"):
                return True
    return False


def clash(a, b):
    """whether two unsequenced expressions conflict"""
    return clash1(a.w, b.r | b.w) or clash1(b.w, a.r)


def conv(e, t):
    """the interval of e converted to the integer type t (canonical), or None when undefined (a floating value out of range)"""
    c = canon(t)
    if c is BOOL:
        return (0, 0) if e.lo == e.hi == 0 else (1, 1) if e.nz else (0, 1)
    if e.t.kind == "float":
        if e.lo > c.lo - 1 and e.hi < c.hi + 1 and not (e.hi >= c.hi or (c.s and e.lo <= c.lo)):
            return int(e.lo), int(e.hi)
        return None
    if c.lo <= e.lo and e.hi <= c.hi:
        return e.lo, e.hi
    return c.lo, c.hi


FAMILIES = ["ints", "bitfields", "structs", "unions", "arrays", "inits", "fnptr", "switch", "goto", "loops", "varargs",
            "statics", "compound", "comma", "floats", "bool", "enums", "int128", "recurse", "mix"]
# families asked for by name alone: none of "all"'s seeds changes its program
MORE = ["unused"]


class Gen:
    def __init__(self, seed, family, trace=False):
        if family == "all":
            family = FAMILIES[seed % len(FAMILIES)]
        self.rnd = random.Random("core-diff-1:%s:%d" % (family, seed))
        self.seed, self.family = seed, family
        self.pre = "p%d_" % seed
        self.on = {family, "ints"}
        if family == "mix":
            self.on |= set(self.rnd.sample([f for f in FAMILIES if f not in ("ints", "mix")], self.rnd.randint(4, 8)))
        self.n = 0
        self.types, self.globals, self.funs, self.recs, self.unions, self.enums = [], [], [], [], [], []
        self.fptabs, self.sigs, self.out = [], [], []
        self.scopes, self.fn = [[]], None
        self.mult, self.budget = 1, 60000
        self.constmode = False
        self.lab, self.point = 0, 0
        self.nodecl = 0

    # -- small helpers
    def ri(self, a, b):
        return self.rnd.randint(a, b)

    def ch(self, xs):
        return self.rnd.choice(xs)

    def p(self, x):
        return self.rnd.random() < x

    def has(self, f):
        return f in self.on

    def new(self, k):
        self.n += 1
        return "%s%d" % (k, self.n)

    def itypes(self):
        ts = [CHAR, SCHAR, UCHAR, SHORT, USHORT, INT, INT, UINT, UINT, LONG, ULONG, LLONG, ULLONG]
        if self.has("int128"):
            ts += [I128, U128] * 3
        if self.has("bool"):
            ts += [BOOL] * 4
        if self.has("enums"):
            ts += self.enums * 2
        return ts

    def ty(self):
        if self.has("floats") and self.p(.35):
            return self.ch([FLOAT, DOUBLE])
        return self.ch(self.itypes())

    def par(self, e, p):
        """e's text where precedence p is needed; now and then parenthesized without need"""
        return "(" + e.x + ")" if e.p < p or self.p(.12) else e.x

    # -- constants
    def lit(self, v=None, small=False):
        """an integer constant, its type by C's rules"""
        if v is None:
            k = self.ri(0, 10)
            # (the last: a bit, one 20 to 60 places below and maybe a last one, a tie or nearly when rounded to a float or a double)
            v = ((1 << self.ri(40, 62)) + (1 << self.ri(0, 38)) + self.ri(0, 1) if k == 10 else
                 self.ri(0, 9) if small or k < 4 else self.ri(0, 255) if k < 6 else self.ri(0, 65535) if k == 6
                 else self.ch([127, 128, 255, 256, 32767, 32768, 65535, 65536, 0x7fffffff, 0x80000000, 0xffffffff]) if k == 7
                 else self.ri(0, 0x7fffffff) if k == 8 else self.ri(0, (1 << 64) - 1))
        if v < 0:
            e = self.lit(-v - 1)
            m = self.lit(-v) if -v <= 0x7fffffff else None
            if m is not None and m.t.s:
                return E("-" + m.x, UNARY, m.t, v, v)
            if e.t.s and e.t.lo <= v:
                return E("(-%s - 1)" % e.x, PRIM, e.t, v, v)
            return E("(-%dL - 1)" % (-v - 1), PRIM, LONG, v, v)
        if v >= 1 << 64:
            return E("((unsigned __int128)0x%xUL << 64 | 0x%xUL)" % (v >> 64, v & ((1 << 64) - 1)), PRIM, U128, v, v)
        hexa = self.p(.35)
        suf, ts = self.ch([("", [INT, LONG]), ("", [INT, LONG]), ("", [INT, LONG]), ("u", [UINT, ULONG]), ("l", [LONG]),
                           ("L", [LONG]), ("UL", [ULONG]), ("LL", [LLONG]), ("ull", [ULLONG])])
        if hexa and ts[0].s:
            ts = [x for t in ts for x in (t, UNSIGNED[t])]
        for t in ts:
            if v <= t.hi:
                return E(("0x%x" if hexa else "%d") % v + suf, PRIM, t, v, v)
        return E("%du" % v if v <= UINT.hi else "%dul" % v, PRIM, UINT if v <= UINT.hi else ULONG, v, v)

    def flit(self, t):
        v = self.ch([self.ri(0, 100), self.ri(0, 1000) / 8.0, self.ri(1, 9) / 10.0, self.ri(1, 1 << 16), .5, .25, 1.5])
        x = repr(float(v)) if self.p(.7) else float(v).hex()
        if t is FLOAT:
            x += "f"
        return E(x, PRIM, t, float(v), float(v) * 1.0000002 + 1e-9)

    # -- lvalues
    def visible(self):
        for s in self.scopes:
            for o in s:
                yield o

    def walk(self, o, d, want=None):
        """a scalar lvalue inside the object o = (text, prec, type, region, readonly, volatile, interval)"""
        x, p, t, region, vol, iv = o[0], o[1], o[2], o[3], o[5], o[6]
        r, w, bw = NONE, NONE, None
        while not isinstance(t, T):
            if isinstance(t, Arr):
                i = self.index(t.n, d - 1)
                if clash(E("", 0, INT, 0, 0, r, w), i):
                    i = self.lit(self.ri(0, t.n - 1))
                if self.p(.12) and i.p == PRIM and p >= POST:
                    x, p = "%s[%s]" % (i.x, x), POST
                else:
                    x, p = "%s[%s]" % (x if p >= POST else "(" + x + ")", i.x), POST
                r, w, t = r | i.r, w | i.w, t.el
            elif isinstance(t, Rec):
                m = self.ch(t.members)
                if o[2] is t and x.startswith("*"):
                    x = x[1:] + "->" + m[0]
                else:
                    x = (x if p >= POST else "(" + x + ")") + "." + m[0]
                p, t, bw = POST, m[1], m[2]
            else:
                return None
        return LV(x, p, t, region, r, w, bw, iv[0] if iv else None, iv[1] if iv else None, vol)

    def lvalue(self, d, write=False, pred=None):
        os = [o for o in self.visible() if not (write and o[4]) and not isinstance(o[2], Fun)]
        if not os:
            return None
        for _ in range(8):
            # the nearer scopes the more often
            o = os[max(self.ri(0, len(os) - 1), self.ri(0, len(os) - 1))]
            lv = self.walk(o, d)
            if lv is not None and (pred is None or pred(lv)):
                return lv
        return None

    def read(self, lv):
        r = lv.r | {lv.region}
        w = lv.w | ({lv.region} if lv.vol else NONE)
        if lv.bw is not None and lv.bw > 32 and canon(lv.t) is not BOOL:
            # a bit-field wider than int: gcc computes in the field's own width, clang in its declared type
            return E("(%s)%s" % (lv.t.name, lv.x if lv.p >= UNARY else "(" + lv.x + ")"), UNARY, canon(lv.t), lv.lo, lv.hi, r, w)
        return E(lv.x, lv.p, canon(lv.t), lv.lo, lv.hi, r, w, bw=lv.bw)

    def index(self, n, d):
        """an integer expression in [0, n)"""
        if d <= 0 or self.p(.35):
            loops = [o for o in self.visible() if o[6] and isinstance(o[2], T) and o[2].kind == "int" and o[6][0] >= 0 and o[6][1] < n]
            if loops and self.p(.8):
                return self.read(self.walk(self.ch(loops), 0))
            return self.lit(self.ri(0, n - 1))
        return self.fit(self.iexpr(d - 1), 0, n - 1)

    # -- narrowing
    def fit(self, e, lo, hi):
        """e brought into [lo, hi] (lo <= 0 <= hi)"""
        if e.t.kind == "int" and lo <= e.lo and e.hi <= hi:
            return e
        if e.t.kind == "float":
            return self.lit(self.ri(0, min(hi, 1000)))
        k = min(hi + 1, 1 << 62).bit_length() - 1
        ways = ["mask"] * 3
        pt = promote(e.t, e.bw)
        if hi <= 1 << 62 and hi >= 1:
            if not pt.s:
                ways += ["urem"] * 3
            elif lo <= -1:
                ways += ["rem"] * 2
        for t in (SCHAR, UCHAR, SHORT, USHORT, INT, UINT):
            if lo <= t.lo and t.hi <= hi and t.w < e.t.w:
                ways += ["cast", "cast"]
                break
        if not pt.s and 0 < k < pt.w and e.w is NONE:
            ways.append("shr")
        way = self.ch(ways)
        if way == "urem":
            m = min(hi + 1, 1 << 62)
            m = m if self.p(.5) else self.ri(max(1, m // 2), m)
            c = self.small(m, pt)
            return self.bin("%", e, c)
        if way == "rem":
            m = min(hi, -lo, 1 << 61) + 1
            m = m if self.p(.5) else self.ri(max(1, m // 2), m)
            return self.bin("%", e, self.small(m, pt))
        if way == "cast":
            ts = [t for t in (SCHAR, UCHAR, SHORT, USHORT, INT, UINT) if lo <= t.lo and t.hi <= hi and t.w < e.t.w]
            return self.cast(self.ch(ts), e)
        if way == "shr":
            return self.bin(">>", e, E(str(pt.w - k), PRIM, INT, pt.w - k, pt.w - k))
        m = (1 << k) - 1
        r = self.bin("&", e, self.small(m, pt))
        return r if lo <= r.lo and r.hi <= hi else self.lit(0)

    def small(self, v, pt):
        """v >= 0 as a constant whose type does not turn the signed type pt unsigned"""
        if v <= INT.hi:
            return E(("%d" if self.p(.6) else "0x%x") % v, PRIM, INT, v, v)
        return E("0x%xL" % v, PRIM, LONG, v, v)

    # -- operators
    def cast(self, t, e):
        c = canon(t)
        if c.kind == "float":
            m = 1.0000002
            lo, hi = e.lo * (m if e.lo < 0 else 1), e.hi * (m if e.hi > 0 else 1)
            if max(abs(lo), abs(hi)) > 1e30:
                return None
            return E("(%s)%s" % (t.name, self.par(e, UNARY)), UNARY, c, lo, hi, e.r, e.w, cost=e.cost)
        iv = conv(e, c)
        if iv is None:
            return None
        return E("(%s)%s" % (t.name, self.par(e, UNARY)), UNARY, c, iv[0], iv[1], e.r, e.w, nz=c is not BOOL and e.nz and c.w >= e.t.w and e.t.kind == "int", cost=e.cost)

    def bin(self, op, a, b, strict=False):
        """a op b of integers; the operands narrowed when the operation could be undefined, or None when strict"""
        for _ in range(4):
            pa, pb = promote(a.t, a.bw), promote(b.t, b.bw)
            t = pa if op in ("<<", ">>") else usual(pa, pb)
            tb = pb if op in ("<<", ">>") else t
            (al, ah), (bl, bh) = conv(a, t), conv(b, tb)
            na = nb = None
            if op in ("+", "-", "*"):
                if op == "+":
                    lo, hi = al + bl, ah + bh
                elif op == "-":
                    lo, hi = al - bh, ah - bl
                else:
                    c = (al * bl, al * bh, ah * bl, ah * bh)
                    lo, hi = min(c), max(c)
                if lo < t.lo or hi > t.hi:
                    if t.s:
                        lim = (1 << (t.w - 2)) - 1 if op != "*" else (1 << (t.w // 2 - 1)) - 1
                        if al < -lim or ah > lim:
                            na = (-lim, lim)
                        if bl < -lim or bh > lim:
                            nb = (-lim, lim)
                    else:
                        lo, hi = t.lo, t.hi
            elif op in ("/", "%"):
                if bl <= 0 <= bh and not b.nz:
                    if strict:
                        return None
                    # made odd, so never zero
                    if self.p(.5) or bh < 7:
                        b = E("%s | 1" % self.par(b, BOR), BOR, pb, min(b.lo, bl) if pb.s else 0, pb.hi, b.r, b.w, nz=True, cost=b.cost)
                    else:
                        b = self.fit(b, 0, 7)
                        b = E("%s + %d" % (self.par(b, ADD), self.ri(1, 3)), ADD, promote(b.t, b.bw), 1, 10, b.r, b.w, cost=b.cost)
                    continue
                if t.s and al == t.lo and bl <= -1 <= bh:
                    na = (-(1 << (t.w - 2)), (1 << (t.w - 2)) - 1)
                m = max(abs(al), abs(ah))
                if op == "%":
                    m = min(m, max(abs(bl), abs(bh)) - 1)
                    lo, hi = -m if al < 0 else 0, m if ah > 0 else 0
                else:
                    lo, hi = (0, ah) if al >= 0 and bl >= 0 else (-m, m)
            elif op == "<<":
                if bl < 0 or bh >= t.w:
                    nb = (0, t.w - 1 if self.p(.5) else self.ri(0, min(7, t.w - 1)))
                    lo = hi = 0
                else:
                    lo, hi = al << bl, ah << bh
                    if t.s and (al < 0 or hi > t.hi):
                        if ah > 0xff or al < 0:
                            na = (0, 0xff)
                        elif bh > t.w - 10:
                            nb = (0, 15 if t.w == 32 else 31)
                    elif hi > t.hi:
                        lo, hi = t.lo, t.hi
            elif op == ">>":
                if bl < 0 or bh >= t.w:
                    nb = (0, t.w - 1)
                lo, hi = min(al, 0) if al < 0 else al >> min(bh, 200) if bh >= 0 else 0, max(ah, 0) if bl < 0 else max(ah >> bl, 0) if ah >= 0 else -1
            else:  # & | ^
                if op == "&" and (al >= 0 or bl >= 0):
                    lo, hi = 0, min([x for y, x in ((al, ah), (bl, bh)) if y >= 0])
                else:
                    k = max((x if x >= 0 else ~x).bit_length() for x in (al, ah, bl, bh))
                    lo, hi = 0 if al >= 0 and bl >= 0 else -(1 << k), (1 << k) - 1
                    if not t.s:
                        lo, hi = max(lo, 0), min(hi, t.hi)
            if na is None and nb is None:
                nz = op == "|" and (a.nz or b.nz)
                pr = BINPREC[op]
                return E("%s %s %s" % (self.par(a, pr), op, self.par(b, pr + 1)), pr, t, lo, hi, a.r | b.r, a.w | b.w, nz=nz, cost=a.cost + b.cost)
            if strict:
                return None
            if na:
                a = self.fit(a, *na)
            if nb:
                b = self.fit(b, *nb)
        return self.lit(self.ri(0, 9))

    def seq(self, f, d):
        """two operands no sequence point parts: made again, then replaced, while they conflict"""
        a = f(d)
        for _ in range(3):
            b = f(d)
            if not clash(a, b):
                return a, b
        return a, self.flit(b.t) if b.t.kind == "float" else self.lit()

    # -- integer expressions
    def iexpr(self, d):
        for _ in range(6):
            e = self.iexpr1(d)
            if e is not None and e.t.kind == "int" and e.cost * self.mult < self.budget:
                return e
        return self.lit()

    def leaf(self):
        if self.constmode or self.p(.22):
            if self.enums and self.p(.3):
                en = self.ch(self.enums)
                n, v = self.ch(en.consts)
                return E(n, PRIM, en.ct, v, v)
            if self.has("bool") and self.p(.15):
                return E(self.ch(["(_Bool)1", "(_Bool)0"]), UNARY, BOOL, 0, 1)
            if self.p(.08):
                return E("'%s'" % self.ch(["a", "0", "\\n", "\\xff", "\\0", "~"]), PRIM, INT, -1, 127)
            v = self.lit()
            return E("-" + self.par(v, UNARY), UNARY, v.t, *((-v.hi, -v.lo) if v.t.s else (0, v.t.hi))) if self.p(.2) else v
        lv = self.lvalue(1, pred=lambda v: v.t.kind == "int")
        return self.read(lv) if lv else self.lit()

    def iexpr1(self, d):
        if d > 0 and not self.constmode and self.p(.05):  # a constant expression, each road's folding
            self.constmode = True
            e = self.iexpr(d)
            self.constmode = False
            return e
        if d <= 0 or self.p(.08):
            return self.leaf()
        k = self.rnd.random()
        if k < .50:
            op = self.ch(["+", "-", "*", "/", "%", "&", "|", "^", "<<", ">>", "+", "-", "^"])
            a, b = self.seq(self.iexpr, d - 1)
            return self.bin(op, a, b)
        if k < .60:
            return self.compare(d)
        if k < .68:
            op, e = self.ch(["-", "~", "!", "-", "~", "+"]), self.iexpr(d - 1)
            t = promote(e.t, e.bw)
            lo, hi = conv(e, t)
            if op == "!":
                return E("!" + self.par(e, UNARY), UNARY, INT, 0, 1, e.r, e.w, cost=e.cost)
            if op == "-":
                if t.s and lo == t.lo:
                    e = self.fit(e, -(1 << (t.w - 2)), (1 << (t.w - 2)) - 1)
                    t = promote(e.t, e.bw)
                    lo, hi = conv(e, t)
                lo, hi = (-hi, -lo) if t.s else (0, t.hi)
            elif op == "~":
                lo, hi = (~hi, ~lo) if t.s else (t.hi - hi, t.hi - lo)
            x = self.par(e, UNARY)
            return E(op + (" " if x[0] == op else "") + x, UNARY, t, lo, hi, e.r, e.w, cost=e.cost)
        if k < .76:
            return self.cast(self.ch(self.itypes()), self.expr(d - 1))
        if k < .81 or (self.has("comma") and k < .90):
            return self.cond(d)
        if k < .84 and not self.constmode:
            a, b = self.iexpr(d - 1), self.iexpr(d - 1)
            op = self.ch(["&&", "||"])
            pr = LAND if op == "&&" else LOR
            return E("%s %s %s" % (self.par(a, pr), op, self.par(b, pr + 1)), pr, INT, 0, 1, a.r | b.r, a.w | b.w, cost=a.cost + b.cost)
        if self.constmode:
            return self.leaf()
        if self.has("comma") and k < .94:
            a, b = self.expr(d - 1), self.iexpr(d - 1)
            return E("%s, %s" % (a.x, self.par(b, ASSIGN)), COMMA, promote(b.t, b.bw) if b.bw else b.t, b.lo, b.hi, a.r | b.r, a.w | b.w, cost=a.cost + b.cost)
        if self.has("compound") and self.p(.6):
            return self.assignment(d)
        if self.funs and self.p(.6):
            return self.call(d)
        return self.leaf()

    def compare(self, d):
        op = self.ch(["<", ">", "<=", ">=", "==", "!="])
        a, b = self.seq(self.expr if not self.constmode else self.iexpr, d - 1)
        pr = BINPREC[op]
        return E("%s %s %s" % (self.par(a, pr), op, self.par(b, pr + 1)), pr, INT, 0, 1, a.r | b.r, a.w | b.w, cost=a.cost + b.cost)

    def cond(self, d, f=None):
        c, a, b = self.expr(d - 1) if not self.constmode else self.iexpr(d - 1), (f or self.iexpr)(d - 1), (f or self.iexpr)(d - 1)
        t = usual(promote(a.t, a.bw), promote(b.t, b.bw))
        if t.kind == "float":
            lo, hi = min(a.lo, b.lo), max(a.hi, b.hi)
            lo, hi = lo * 1.000001, hi * 1.000001
        else:
            (al, ah), (bl, bh) = conv(a, t), conv(b, t)
            lo, hi = min(al, bl), max(ah, bh)
        return E("%s ? %s : %s" % (self.par(c, LOR), self.par(a, COND) if self.p(.5) else self.par(a, ASSIGN), self.par(b, COND)), COND, t, lo, hi,
                 c.r | a.r | b.r, c.w | a.w | b.w, cost=a.cost + b.cost + c.cost)

    def assignment(self, d, stmt=False):
        """an assignment, a compound one or ++ and -- as an expression"""
        lv = self.lvalue(d, write=True)
        if lv is None:
            return None
        return self.assign_to(lv, d, stmt)

    def assign_to(self, lv, d, stmt=False):
        own = E("", 0, INT, 0, 0, lv.r | {lv.region}, lv.w)
        c = canon(lv.t)
        place = E("", 0, INT, 0, 0, lv.r, lv.w)
        if c.kind == "float":
            e = self.fexpr(d - 1, FLIM[c])
            if clash1(e.w, lv.r | lv.w | {lv.region}) or clash1(lv.w, e.r | e.w):
                e = self.flit(c)
            if self.p(.2):
                op, e = self.ch([("*=", E("0.5", PRIM, DOUBLE, .5, .5)), ("/=", E("2", PRIM, INT, 2, 2)), ("*=", E("-1", UNARY, INT, -1, -1))])
            else:
                op = "="
            if op == "=" and max(abs(e.lo), abs(e.hi)) > FLIM[c]:
                return None
            return E("%s %s %s" % (self.par(E(lv.x, lv.p, c, 0, 0), UNARY), op, self.par(e, ASSIGN)), ASSIGN, c, lv.lo, lv.hi, lv.r | e.r | {lv.region}, lv.w | e.w | {lv.region}, cost=e.cost)
        cur = self.read(lv)
        if lv.bw is not None and lv.bw > 32:
            cur = E(lv.x, lv.p, c, lv.lo, lv.hi, cur.r, cur.w)
        full = (lv.lo, lv.hi)

        def store(iv):  # what the object holds after a value of the interval iv is stored
            if iv is None:
                return None
            return iv if full[0] <= iv[0] and iv[1] <= full[1] else full if lv.bw is not None or full == (c.lo, c.hi) else None

        res = lambda x, p, iv, e: E(x, p, c, iv[0], iv[1], lv.r | e.r | {lv.region}, lv.w | e.w | {lv.region}, bw=lv.bw if lv.bw and lv.bw <= 32 else None, cost=e.cost)
        lx = lv.x if lv.p >= UNARY else "(" + lv.x + ")"
        nil = E("", 0, INT, 0, 0)
        if self.p(.22 if not self.has("compound") else .35):  # ++ and --
            one = E("1", PRIM, INT, 1, 1)
            op = self.ch(["++", "--"])
            r = self.bin(op[0], cur, one, strict=True) if c is not BOOL else E("", 0, INT, 0, 1)
            if lv.bw is not None and lv.bw > 32 and c.s:
                r = None
            if r is not None:
                iv = store(conv(r, c))
                if iv is not None:
                    wide = lv.bw is not None and lv.bw > 32
                    if self.p(.5) or wide:
                        return res(op + lx, UNARY, iv, nil) if not wide or stmt else None
                    return res((lx if lv.p >= POST else "(" + lv.x + ")") + op, POST, full, nil)
        if self.p(.45 if not self.has("compound") else .75):
            # (a bit-field wider than int: gcc's operation is in the field's own width, so only those whose low bits are the same)
            op = self.ch(["+", "-", "*", "/", "%", "&", "|", "^", "<<", ">>"] if lv.bw is None or lv.bw <= 32 else ["&", "|", "^"] if c.s else ["&", "|", "^", "+", "-", "*"])
            e = self.iexpr(d - 1)
            if not (clash1(e.w, own.r | own.w) or clash1(lv.w, e.r | e.w)):
                r = self.bin(op, cur, e, strict=True)
                if r is None and op in ("/", "%"):
                    e = self.fit(e, 0, 255)
                    e = self.bin("|", e, self.lit(1))
                    r = self.bin(op, cur, e, strict=True)
                if r is None and op in ("<<", ">>"):
                    e = self.fit(e, 0, promote(c, lv.bw).w - 1)
                    r = self.bin(op, cur, e, strict=True)
                if r is not None:
                    iv = store(conv(r, c))
                    if iv is not None and not (lv.bw is not None and lv.bw > 32 and not stmt):
                        return res("%s %s= %s" % (lx, op, self.par(e, ASSIGN)), ASSIGN, iv, e)
        e = self.expr(d - 1) if self.p(.2) else self.iexpr(d - 1)
        if clash1(e.w, own.r | own.w) or clash1(lv.w, e.r | e.w):
            e = self.lit()
        iv = store(conv(e, c))
        if iv is None:
            e = self.fit(e, lv.lo if lv.lo < 0 else 0, lv.hi) if e.t.kind == "int" else self.lit(1)
            iv = store(conv(e, c))
            if iv is None:
                return None
        if lv.bw is not None and lv.bw > 32 and not stmt:
            return None
        return res("%s = %s" % (lx, self.par(e, ASSIGN)), ASSIGN, iv, e)

    # -- floating expressions, every value's magnitude bounded
    def expr(self, d):
        return self.fexpr(d) if self.has("floats") and self.p(.35) and not self.constmode else self.iexpr(d)

    def fexpr(self, d, lim=1 << 60):
        for _ in range(5):
            e = self.fexpr1(d)
            if e is None:
                continue
            m = max(abs(e.lo), abs(e.hi))
            if m > lim:
                k = 0
                while m > lim * (1 << k):
                    k += 1
                k += 1
                f = "0x1p-%d%s" % (k, "f" if self.p(.3) else "")
                t = usual(promote(e.t, e.bw), DOUBLE if f[-1] != "f" else FLOAT)
                s = 1.000001 / (1 << k)
                e = E("%s * %s" % (self.par(e, MUL), f), MUL, t, e.lo * s if e.lo < 0 else 0.0, e.hi * s if e.hi > 0 else 0.0, e.r, e.w, cost=e.cost)
            return e
        return self.flit(DOUBLE)

    def fexpr1(self, d):
        if d > 0 and not self.constmode and self.p(.06):
            self.constmode = True
            e = self.fexpr(d)
            self.constmode = False
            return e
        k = self.rnd.random()
        if d <= 0 or k < .2:
            if self.p(.3) or self.constmode:
                return self.flit(self.ch([FLOAT, DOUBLE]))
            lv = self.lvalue(1, pred=lambda v: v.t.kind == "float")
            return self.read(lv) if lv else self.flit(DOUBLE)
        if k < .4:
            return self.cast(self.ch([FLOAT, DOUBLE]), self.expr(d - 1))
        if k < .48:
            e = self.fexpr(d - 1)
            return E("-" + (" " if e.x[0] == "-" else "") + self.par(e, UNARY), UNARY, e.t, -e.hi, -e.lo, e.r, e.w, cost=e.cost)
        if k < .56:
            return self.cond(d, self.expr) if self.p(.5) else self.cond(d, self.fexpr)
        a = self.fexpr(d - 1)
        b = self.expr(d - 1)
        if clash(a, b):
            b = self.flit(DOUBLE)
        if self.p(.4):
            a, b = b, a
        op = self.ch("+-*/")
        t = usual(promote(a.t, a.bw), promote(b.t, b.bw))
        if t.kind != "float":
            return None
        if op == "/":
            b = self.ch([E("(%s * %s + 1)" % (b.x, b.x), PRIM, b.t, 1, 1e30) if b.t.kind == "float" and not b.w and b.p == PRIM and max(abs(b.lo), abs(b.hi)) < 1e6 else self.flit(t),
                         E(str(self.ri(2, 9)), PRIM, INT, 2, 9), self.flit(t)])
            if b.lo <= .01:
                b = E("4", PRIM, INT, 4, 4)
            t = usual(promote(a.t, a.bw), promote(b.t, b.bw))
            if t.kind != "float":
                return None
            m = max(abs(a.lo), abs(a.hi)) / b.lo
            lo, hi = (0.0 if a.lo >= 0 else -m), (m if a.hi > 0 else 0.0)
        elif op == "*":
            c = (a.lo * b.lo, a.lo * b.hi, a.hi * b.lo, a.hi * b.hi)
            lo, hi = min(c), max(c)
        elif op == "+":
            lo, hi = a.lo + b.lo, a.hi + b.hi
        else:
            lo, hi = a.lo - b.hi, a.hi - b.lo
        s = 1.000001
        lo, hi = lo * s if lo < 0 else lo / s, hi * s if hi > 0 else hi / s
        if max(abs(lo), abs(hi)) > 1e30:
            return None
        pr = BINPREC[op]
        return E("%s %s %s" % (self.par(a, pr), op, self.par(b, pr + 1)), pr, t, lo, hi, a.r | b.r, a.w | b.w, cost=a.cost + b.cost)

    # -- calls
    def arg(self, t, d):
        """an argument for a parameter of type t: (expression, region of the array pointed to)"""
        if isinstance(t, tuple):  # a pointer to t[1] elements of t[0]
            el, n = t
            cs = []
            for o in self.visible():
                ot = o[2]
                if o[4] or o[5] or o[6]:
                    continue
                if isinstance(ot, Arr) and ot.el is el and ot.n >= n and o[3][0] != "*":
                    k = self.ri(0, ot.n - n)
                    cs.append(E(o[0] if k == 0 and self.p(.7) else "&%s[%d]" % (o[0], k) if self.p(.5) else "%s + %d" % (o[0], k), ADD, INT, 0, 0, NONE, NONE, bw=None))
                    cs[-1] = (cs[-1], o[3])
                elif ot is el and n == 1:
                    cs.append((E("&" + o[0] if o[0][0] != "*" else o[0][1:], UNARY, INT, 0, 0), o[3]))
            return self.ch(cs) if cs else None
        if isinstance(t, Rec):
            e = self.rexpr(t, d)
            return (e, None) if e else None
        if isinstance(t, Fun):
            fs = [f for f in self.sigs if f[1] is t]
            return (E(self.ch(["", "&"]) + self.ch(fs)[0], UNARY, INT, 0, 0), None) if fs else None
        if t.kind == "float":
            return self.fexpr(d, FLIM[t]), None
        e = self.expr(d) if self.p(.2) else self.iexpr(d)
        if conv(e, t) is None:
            e = self.lit()
        return e, None

    def rexpr(self, t, d):
        """an expression of the struct type t"""
        os = [o for o in self.visible() if o[2] is t and not o[5]]
        k = self.rnd.random()
        if d > 0 and k < .25 and len(os) > 1:
            c, a, b = self.iexpr(d - 1), self.ch(os), self.ch(os)
            return E("%s ? %s : %s" % (self.par(c, LOR), a[0], b[0]), COND, t, 0, 0, c.r | {a[3], b[3]}, c.w, cost=c.cost) if a[0][0] != "*" and b[0][0] != "*" else None
        if k < .45 and not t.union:
            fs = [f for f in self.funs if f["ret"] is t]
            if fs and d > 0:
                return self.call(d, fs)
        if k < .6 and t in self.recs and not self.constmode:
            x, r, w = self.recinit(t, d)
            return E("(%s)%s" % (t.name, x), POST, t, 0, 0, r, w)
        if not os:
            return None
        o = self.ch(os)
        return E(o[0], o[1], t, 0, 0, frozenset([o[3]]))

    def recinit(self, t, d):
        """a brace initializer of t from expressions without effects"""
        xs, r = [], set()
        for m in t.members:
            if m[0] and self.p(.75):
                x, mr = self.init(m[1], d, m[2])
                r |= mr
                xs.append("." + m[0] + " = " + x)
        if self.p(.4):
            self.rnd.shuffle(xs)
        return "{%s}" % ", ".join(xs), frozenset(r), NONE

    def init(self, t, d, bw=None):
        """an initializer for t: (text, regions read), without effects"""
        if isinstance(t, Arr):
            n = self.ri(1, t.n)
            xs, r = [], set()
            desig = self.has("inits") and self.p(.6)
            i = 0
            while i < t.n and len(xs) < n:
                x, ir = self.init(t.el, d)
                r |= ir
                if desig and self.p(.5):
                    i = self.ri(0, t.n - 1)
                    if self.p(.25) and i < t.n - 1 and (self.constmode or isinstance(t.el, T)):
                        j = self.ri(i, t.n - 1)
                        xs.append("[%d ... %d] = %s" % (i, j, x))
                        i = j
                    else:
                        xs.append("[%d] = %s" % (i, x))
                else:
                    xs.append(x)
                i += 1
            return "{%s%s}" % (", ".join(xs), self.ch(["", "", ","])), r
        if isinstance(t, Rec):
            if t.union:
                m = t.members[0]
                x, r = self.init(m[1], d)
                return ("{.%s = %s}" % (m[0], x) if self.p(.5) else "{%s}" % x), r
            if self.has("inits") and self.p(.5):
                xs, r = [], set()
                ms = [m for m in t.members if m[0]]
                for m in self.rnd.sample(ms, self.ri(1, len(ms))):
                    if isinstance(m[1], Arr) and self.p(.3):
                        x, mr = self.init(m[1].el, d)
                        xs.append(".%s[%d] = %s" % (m[0], self.ri(0, m[1].n - 1), x))
                    else:
                        x, mr = self.init(m[1], d, m[2])
                        xs.append(".%s = %s" % (m[0], x))
                    r |= mr
                return "{%s}" % ", ".join(xs), r
            xs, r = [], set()
            ms = [m for m in t.members if m[0]]
            for m in ms[:self.ri(1, len(ms))]:
                x, mr = self.init(m[1], d, m[2])
                xs.append(x)
                r |= mr
            return "{%s}" % ", ".join(xs), r
        if t.kind == "float":
            e = self.flit(self.ch([FLOAT, DOUBLE])) if self.constmode and self.p(.3) else self.iexpr(d) if self.constmode and self.p(.5) else self.fexpr(d, FLIM[t])
            if e.t.kind == "int" and max(abs(e.lo), abs(e.hi)) > FLIM[t]:
                e = self.lit()
            if e.w:
                e = self.flit(t)
            return self.par(e, ASSIGN), e.r
        e = self.iexpr(d)
        if e.w:
            e = self.lit()
        return self.par(e, ASSIGN), e.r

    def call(self, d, fs=None):
        f = self.ch(fs or self.funs)
        if fs is None and self.fptabs and self.p(.4):
            return self.call_ptr(d)
        if f["cost"] * self.mult > self.budget:
            return None
        return self.call_with(f["name"], f, d)

    def call_with(self, fx, f, d, extra=NONE):
        args, r, w = [], set(extra), set()
        cost = f["cost"]
        for i, t in enumerate(f["params"]):
            a = self.arg(t, d - 1)
            if a is None:
                return None
            e, region = a
            for q in args:
                if clash(q[0], e):
                    if isinstance(t, T):
                        e = self.flit(t) if t.kind == "float" else self.lit()
                    else:
                        return None
            args.append((e, region))
            cost += e.cost
        for i, (e, region) in enumerate(args):
            r |= e.r
            w |= e.w
        # the callee's effects, its pointer parameters' regions the arguments'
        for s, out in ((f["r"], r), (f["w"], w)):
            for g in s:
                if g[0] == "*":
                    if args[int(g[1:])][1]:
                        out.add(args[int(g[1:])][1])
                else:
                    out.add(g)
        x = "%s(%s)" % (fx, ", ".join(self.par(e, ASSIGN) for e, _ in args))
        t = f["ret"]
        if isinstance(t, Rec):
            return E(x, POST, t, 0, 0, frozenset(r), frozenset(w), cost=cost)
        lo, hi = (-FLIM[t], FLIM[t]) if t.kind == "float" else (t.lo, t.hi)
        return E(x, POST, canon(t), lo, hi, frozenset(r), frozenset(w), cost=cost)

    def call_ptr(self, d):
        tab, sig, n, fs, region = self.ch(self.fptabs)
        i = self.index(n, d - 1)
        if i.w:
            i = self.lit(self.ri(0, n - 1))
        m = {"ret": sig.ret, "params": sig.params, "r": frozenset().union(*[f["r"] for f in fs]), "w": frozenset().union(*[f["w"] for f in fs]), "cost": max(f["cost"] for f in fs)}
        if m["cost"] * self.mult > self.budget:
            return None
        fx = "%s[%s]" % (tab, i.x)
        # the designator is evaluated beside the arguments: it reads the table and its index only
        e = self.call_with(fx if self.p(.7) else "(*%s)" % fx, m, d, i.r | {region})
        return e if e is not None and not clash1(e.w, i.r) else None

    # ------------------------------------------------------------------------------------------------------ statements
    def use(self, e):
        self.fn["r"] |= {x for x in e.r if x[0] != "l"}
        self.fn["w"] |= {x for x in e.w if x[0] != "l"}
        self.fn["cost"] += e.cost * self.mult
        return e

    def ck(self, e):
        self.use(e)
        self.fn["w"].add("g:h")
        t = e.t
        if t.kind == "float":
            return "ckd(%s);" % self.par(e, ASSIGN)
        if t.w == 128:
            return "ckw(%s);" % self.par(e, ASSIGN)
        return "ck(%s);" % self.par(e, ASSIGN)

    def decl(self, name, t, init=None, quals=""):
        dims = ""
        while isinstance(t, Arr):
            dims += "[%d]" % t.n
            t = t.el
        return "%s%s %s%s%s;" % (quals, t.name, name, dims, " = " + init if init is not None else "")

    def add(self, name, t, region, ro=False, vol=False, iv=None, text=None, prec=PRIM):
        self.scopes[-1].append((text or name, prec, t, region, ro, vol, iv))

    def local(self):
        """a declaration of a local object with its initializer"""
        if self.has("unused") and self.p(.3):
            return self.unused()
        t = self.objtype()
        name = self.new("v") if self.p(.93) or not isinstance(t, T) else self.shadow()
        if isinstance(t, T):
            e = self.fexpr(2, FLIM[t]) if t.kind == "float" else self.expr(2)
            if t.kind == "int" and conv(e, t) is None:
                e = self.lit()
            self.use(e)
            line = self.decl(name, t, self.par(e, ASSIGN), self.ch(["", "", "", "register ", "volatile "]) if self.p(.3) else "")
        else:
            x, r = self.init(t, 1)
            self.use(E("", 0, INT, 0, 0, frozenset(r)))
            line = self.decl(name, t, x)
        self.add(name, t, "l:" + name, vol=line.startswith("volatile"))
        return [line]

    def shadow(self):
        return self.new("v")

    def objtype(self):
        k = self.rnd.random()
        if self.recs and k < .35 and (self.has("structs") or self.has("bitfields") or self.has("inits")):
            return self.ch(self.recs)
        if self.unions and k < .3:
            return self.ch(self.unions)
        if k < .45 and (self.has("arrays") or self.has("inits") or self.has("loops")):
            t = self.ty()
            if self.recs and self.p(.25):
                t = self.ch(self.recs)
            a = Arr(t, self.ri(2, 8))
            return Arr(a, self.ri(2, 4)) if self.p(.2) else a
        return self.ty()

    def block(self, n, d, nodecl=False):
        """n statements in a scope of their own; its declarations first or among them (nodecl: none at its top)"""
        self.scopes.append([])
        out = []
        for _ in range(n):
            if self.p(.25) and not nodecl:
                out += self.local()
            else:
                out += self.stmt(d)
        out = self.seen(out)
        self.scopes.pop()
        return out

    def seen(self, out):
        """OUT, the lines of the scope at hand, with what nothing would read given to the checksum: a local or a parameter that they
        name once, after the line that does (a parameter's one use may be in an inner block of a loop: its cost is then counted low);
        and one whose last mention is a write, at the scope's end, before the jump that ends it"""
        text = "\n".join(out)
        end = []
        for o in self.scopes[-1]:
            n = o[3][2:]
            at = [i for i, x in enumerate(out) if re.search(r"\b%s\b" % n, x)] if o[3].startswith("l:") else []
            if not at:
                continue
            if len(re.findall(r"\b%s\b" % n, text)) == 1:
                if out[at[0]].rstrip().endswith(";"):
                    out = out[:at[0] + 1] + self.dump(n, o[2], 0) + out[at[0] + 1:]
                    self.fn["cost"] += self.mult * size(o[2])
                    self.fn["w"].add("g:h")
            elif re.search(r"(\+\+|--)\(?%s\b[^\w]*$|\b%s\)?((\.\w+|\[[^][]*\])*)\s*(\+\+|--|([-+*/%%&|^]|<<|>>)?=(?!=))(?!.*\b%s\b)" % (n, n, n), out[at[-1]]):
                end += self.dump(n, o[2], 0)
                self.fn["cost"] += self.mult * size(o[2])
                self.fn["w"].add("g:h")
        k = len(out) - (1 if out and re.match(r"\s*(return\b|break;|continue;|goto\b)", out[-1]) else 0)
        return out[:k] + end + out[k:]

    def ind(self, ls):
        return ["  " + x for x in ls]

    def loopvar(self, lo, hi, t=None):
        t = t or self.ch([INT, INT, UINT, LONG, ULONG, SCHAR, UCHAR, USHORT, SHORT])
        return self.new("i"), t

    def stmt(self, d):
        if self.fn["cost"] > self.budget:
            return [";"]
        fam = [("assign", 6), ("ck", 3), ("if", 2), ("for", 1.5)]
        for f, k, w in (("switch", "switch", 7), ("goto", "goto", 7), ("loops", "loop", 7), ("arrays", "ptr", 6), ("structs", "rec", 6),
                        ("bitfields", "rec", 2), ("fnptr", "fp", 6), ("varargs", "va", 6), ("unions", "union", 6), ("compound", "assign", 6),
                        ("comma", "comma", 4), ("statics", "static", 4), ("unused", "unused", 9), ("switch", "ck", 1), ("floats", "fl", 4)):
            if self.has(f):
                fam.append((k, w))
        if d <= 0:
            fam = [(k, w) for k, w in fam if k in ("assign", "ck", "rec", "fp", "va", "union", "comma", "fl", "unused")]
        k = self.rnd.choices([a for a, _ in fam], [b for _, b in fam])[0]
        if self.mult > 200 and k in ("for", "loop", "goto", "ptr"):
            k = "assign"
        r = getattr(self, "s_" + k)(d)
        return r if r is not None else [self.ck(self.expr(2))]

    def s_assign(self, d):
        e = self.assignment(3, stmt=True)
        if e is None:
            return None
        self.use(e)
        return [e.x + ";"]

    def s_ck(self, d):
        return [self.ck(self.expr(3))]

    def s_fl(self, d):
        e = self.fexpr(3)
        out = [self.ck(e)]
        if self.p(.4):
            t = self.ch([INT, LONG, SHORT, UCHAR, ULONG, UINT, CHAR])
            f = self.fexpr(2, min(t.hi // 2, 1 << 40))
            lo = f.lo
            if not t.s:
                f = E("(%s) * (%s)" % (f.x, f.x), MUL, f.t, 0, 0, f.r, f.w) if False else f
                if lo < 0:
                    f = E("%s + %d" % (self.par(f, ADD), min(t.hi // 2, 1 << 40) + 1), ADD, usual(f.t, INT), 0, 0, f.r, f.w, cost=f.cost)
                    if f.t is FLOAT and t.w < 32:
                        pass
                    elif f.t is FLOAT:
                        return out
            out.append(self.ck(E("(%s)(%s)" % (t.name, f.x), UNARY, t, t.lo, t.hi, f.r, f.w, cost=f.cost)))
        return out

    def s_comma(self, d):
        a, b, c = self.assignment(2), self.assignment(2), self.assignment(2)
        if a is None or b is None or c is None:
            return None
        self.use(a), self.use(b), self.use(c)
        g = self.use(self.iexpr(2))
        k = self.ri(0, 2)
        if k == 0:
            return ["%s, %s, %s;" % (a.x, b.x, c.x)]
        if k == 1:
            return ["%s ? (%s) : (%s);" % (self.par(g, LOR), a.x, b.x)]
        return ["%s && ((%s), %s) || (%s);" % (self.par(g, BOR), a.x, self.par(c, ASSIGN), b.x)]

    def s_unused(self, d):
        return ["{"] + self.ind(self.unused()) + ["}"]

    def unused(self):
        """an object that nothing reads, and what may be done to it: its value never, or only to a comma's left, a cast to void, a
        statement of its own, sizeof, dead code or itself. No scope holds it, so no other statement names it"""
        self.fn["w"].add("g:h")
        a, i, l, lit = self.new("u"), self.new("i"), "L_", str(self.ri(0, 9))
        k = self.rnd.random()
        if self.recs and k < .2:
            t = self.ch(self.recs)
        elif k < .35:
            t = Arr(self.ty(), self.ri(1, 4))
        else:
            t = self.ty()

        def value(t):  # an initializer of t
            if isinstance(t, T):
                e = self.fexpr(1, FLIM[t]) if t.kind == "float" else self.expr(1)
                if t.kind == "int" and conv(e, t) is None:
                    e = self.lit()
                self.use(e)
                return self.par(e, ASSIGN)
            x, r = self.init(t, 1)
            self.use(E("", 0, INT, 0, 0, frozenset(r)))
            return x
        q = self.ch(["", "", "", "", "register ", "volatile ", "static ", "const ", "[[maybe_unused]] "])
        if q == "register " and not isinstance(t, T):
            q = ""
        noaddr = q == "register "
        if q == "static ":
            self.constmode = True
        init = self.p(.75) or q == "const "
        head = [self.decl(a, t, value(t) if init else None, q)]
        self.constmode = False
        # what reads or writes one part of it
        x, u = a, t
        while not isinstance(u, T):
            if isinstance(u, Arr):
                x, u = "%s[%d]" % (x, self.ri(0, u.n - 1)), u.el
            else:
                m = self.ch(u.members)
                x, u = "%s.%s" % (x, m[0]), m[1]
        bit = "." in x or noaddr
        ops = []
        if q != "const ":
            ops += [lambda: ["%s = %s;" % (x, value(u))]] * 3
            ops += [lambda: ["%s = %s;" % (x, value(u)), "%s = %s;" % (x, lit)],
                    lambda: ["for (int %s = 0; %s < 2; %s++) %s = %s;" % (i, i, i, x, i)],
                    lambda: ["ck((%s = %s, %s));" % (x, value(u), lit)],
                    lambda: ["if (%s) %s = 1; else %s = 0;" % (value(INT), x, x)],
                    lambda: ["for (;;) {", "  break;", "  %s = 1;" % x, "}"],
                    lambda: ["do {", "  continue;", "  %s = 0;" % x, "} while (0);"],
                    lambda: ["goto %s;" % l, "%s = 1;" % x, "ck(%s != 0);" % x, l + ": ;"],
                    lambda: ["switch (%s) {" % lit, "  %s = 1;" % x, "  default: ck(%s);" % lit, "}"]]
            if u.kind == "int" and init:
                ops += [lambda: ["%s ^= 1;" % x], lambda: ["%s = %s;" % (x, x)]]
        if init:
            ops += [lambda: ["(void)%s;" % a], lambda: ["%s;" % a], lambda: ["(void)%s;" % x], lambda: ["%s;" % x],
                    lambda: ["ck((%s, %s));" % (a, lit)], lambda: ["ck((%s, %s));" % (x, lit)], lambda: ["%s, ck(%s);" % (x, lit)],
                    lambda: ["ck((%s == 0, %s));" % (x, value(INT))], lambda: ["!%s;" % x], lambda: ["%s == 0;" % x],
                    lambda: ["%s && %s;" % (x, value(INT))], lambda: ["%s ? %s : %s;" % (value(INT), x, lit)],
                    lambda: ["(void)(%s ? %s : 1);" % (value(INT), x)], lambda: ["(char)(%s != 0);" % x],
                    lambda: ["({ %s; });" % x], lambda: ["ck(({ %s; %s; }));" % (x, lit)],
                    lambda: ["for (int %s = 0; %s, %s < 2; %s, %s++) ck(%s);" % (i, x, i, x, i, i)]]
        ops += [lambda: [], lambda: [], lambda: ["ck(0 && %s);" % x], lambda: ["ck(1 || %s);" % x], lambda: ["ck(1 ? %s : (%s != 0));" % (lit, x)],
                lambda: ["if (0) ck(%s != 0);" % x], lambda: ["while (0) ck(%s != 0);" % x], lambda: ["for (; 0;) %s;" % x],
                lambda: ["goto %s;" % l, "ck(%s != 0);" % x, l + ": ;"], lambda: [l + ": ;"],
                lambda: ["switch (%s) {" % lit, "  case 10: ck(%s != 0);" % x, "}"],
                lambda: ["for (;;) {", "  break;", "  ck(%s != 0);" % x, "}"],
                lambda: ["typeof(%s) %s_ = 0;" % (x, a)] if not bit else []]
        ops += [lambda: ["ck(sizeof %s);" % a]]
        ops += [] if "." in x else [lambda: ["ck(sizeof(%s));" % x]]
        if not noaddr:
            ops += [lambda: ["&%s;" % a], lambda: ["(void)&%s;" % a], lambda: ["void *%s_p = (void *)&%s;" % (a, a)],
                    lambda: ["void *%s_q;" % a, "%s_q = (void *)&%s;" % (a, a)], lambda: ["ck((&%s, %s));" % (a, lit)]]
        out = list(head)
        for _ in range(self.ri(0, 2)):
            n = self.label()
            out += [y.replace(l, n) for y in self.ch(ops)()]
        # a name an operation makes is made once
        seen, r = set(), []
        for y in out:
            m = re.match(r"(?:typeof\(.*\) |void \*)(\w+_[pq]?)[ ;]", y)
            n = m and m[1]
            if n and n in seen:
                continue
            seen.add(n)
            r.append(y)
        return r

    def s_if(self, d):
        c = self.use(self.expr(3))
        n = self.ri(1, 3)
        k = self.rnd.random()
        out = ["if (%s) {" % c.x] + self.ind(self.block(n, d - 1))
        if k < .5:
            out += ["} else {"] + self.ind(self.block(self.ri(1, 2), d - 1))
        elif k < .65:
            c2 = self.use(self.iexpr(2))
            out += ["} else if (%s) {" % c2.x] + self.ind(self.block(self.ri(1, 2), d - 1)) + ["} else {"] + self.ind(self.block(1, d - 1))
        return out + ["}"]

    def loop(self, n, body, d):
        self.mult *= n
        self.scopes.append([])
        r = body()
        self.scopes.pop()
        self.mult //= n
        return r

    def jump(self, words):
        """a conditional break, continue or goto"""
        c = self.use(self.iexpr(2))
        return ["if (%s) %s;" % (c.x, self.ch(words))]

    def s_for(self, d):
        n = self.ri(2, 9)
        i, t = self.loopvar(0, n)
        down = self.p(.25) and t.s

        def body():
            self.add(i, t, "l:" + i, ro=True, iv=(0, n - 1))
            out = self.block(self.ri(1, 2), d - 1)
            if self.p(.35):
                out += self.jump(["continue", "break"]) + self.block(1, d - 1)
            return out

        b = self.loop(n, body, d)
        if down:
            return ["for (%s %s = %d; %s >= 0; %s) {" % (t.name, i, n - 1, i, self.ch([i + "--", "--" + i, i + " -= 1"]))] + self.ind(b) + ["}"]
        return ["for (%s %s = 0; %s; %s) {" % (t.name, i, self.ch(["%s < %d" % (i, n), "%s != %d" % (i, n), "%d > %s" % (n, i), "%s <= %d" % (i, n - 1)]),
                                              self.ch([i + "++", "++" + i, i + " += 1", "%s = %s + 1" % (i, i)]))] + self.ind(b) + ["}"]

    def s_loop(self, d):
        k = self.ri(0, 5)
        n = self.ri(2, 7)
        i, t = self.loopvar(0, n)
        if k == 0:  # while, the counter first
            def body():
                self.add(i, t, "l:" + i, ro=True, iv=(0, n - 1))
                out = self.block(self.ri(1, 2), d - 1)
                return out + self.jump(["continue", "break"]) + self.block(1, d - 1)
            post = self.p(.5) and t.s
            b = self.loop(n, body, d)
            if post:
                return ["{", "  %s %s = %d;" % (t.name, i, n), "  while (%s-- > 0) {" % i] + self.ind(self.ind(b)) + ["  }"] + (["  ck(%s);" % i]) + ["}"]
            return ["{", "  %s %s = %d;" % (t.name, i, n), "  while (%s) {" % i, "    %s--;" % i] + self.ind(self.ind(b)) + ["  }", "  ck(%s);" % i, "}"]
        if k == 1:  # do while, continue to the condition
            def body():
                self.add(i, t, "l:" + i, ro=True, iv=(0, n - 1))
                return self.block(self.ri(1, 2), d - 1) + self.jump(["continue", "break", "continue"]) + self.block(1, d - 1)
            b = self.loop(n, body, d)
            c = self.iexpr(1)
            if c.w:
                c = self.lit()
            self.use(c)
            tail = self.ch(["++%s < %d" % (i, n), "%s++ < %d" % (i, n - 1), "++%s < %d && %s" % (i, n, self.par(c, LAND + 1))])
            return ["{", "  %s %s = 0;" % (t.name, i), "  do {"] + self.ind(self.ind(b)) + ["  } while (%s);" % tail, "  ck(%s);" % i, "}"]
        if k == 2:  # two counters, a comma in each clause
            j, m = self.new("j"), self.ri(1, 3)

            def body():
                self.add(i, t, "l:" + i, ro=True, iv=(0, n - 1))
                self.add(j, INT, "l:" + j, ro=True, iv=(0, n * m))
                return self.block(self.ri(1, 2), d - 1) + self.jump(["continue", "break"]) + self.block(1, d - 1)
            b = self.loop(n, body, d)
            return ["{", "  int %s;" % j, "  %s %s;" % (t.name, i), "  for (%s = 0, %s = %d; %s < %d; %s++, %s -= %d) {" % (i, j, n * m, i, n, i, j, m)] + \
                self.ind(self.ind(b)) + ["  }", "  ck(%s * 31 + %s);" % (i, j), "}"]
        if k == 3:  # for (;;) with its exits inside
            def body():
                self.add(i, t, "l:" + i, ro=True, iv=(0, n - 1))
                out = self.block(1, d - 1) + self.jump(["{ %s++; continue; }" % i]) + self.block(1, d - 1)
                return out
            b = self.loop(n, body, d)
            return ["{", "  %s %s = 0;" % (t.name, i), "  for (;;) {", "    if (%s >= %d) break;" % (i, n)] + self.ind(self.ind(b)) + ["    %s++;" % i, "  }", "}"]
        if k == 4:  # a nest, the inner loop's bound the outer's counter
            j = self.new("j")

            def body():
                self.add(i, INT, "l:" + i, ro=True, iv=(0, n - 1))
                self.add(j, INT, "l:" + j, ro=True, iv=(0, n - 1))
                return self.block(1, d - 1) + self.jump(["continue", "break"]) + self.block(1, d - 1)
            b = self.loop(n * n, body, d)
            return ["for (int %s = 0; %s < %d; %s++)" % (i, i, n, i), "  for (int %s = %s; %s >= 0; %s--) {" % (j, i, j, j)] + self.ind(self.ind(b)) + ["  }"]
        # an unsigned counter down past zero, its wrap the end
        u = self.ch([UINT, ULONG, UCHAR, USHORT])

        def body():
            self.add(i, u, "l:" + i, ro=True, iv=(0, n - 1))
            return self.block(self.ri(1, 2), d - 1)
        b = self.loop(n, body, d)
        return ["for (%s %s = %d; %s < %d; %s--) {" % (u.name, i, n - 1, i, n, i)] + self.ind(b) + ["}"]

    def s_switch(self, d):
        e = self.iexpr(3)
        k = self.rnd.random()
        if k < .7:
            e = self.fit(e, self.ch([0, -9]), self.ch([3, 7, 9]))
        self.use(e)
        t = promote(e.t, e.bw)
        lo, hi = conv(e, t)
        cases, labels = [], set()
        n = self.ri(2, 7)
        dflt = self.ri(0, n) if self.p(.8) else -1
        inloop = False
        self.scopes.append([])
        out = []
        fall = False
        for i in range(n):
            ls = []
            for _ in range(self.ri(1, 2)):
                v = self.ri(max(lo, -20), min(hi, 20)) if self.p(.7) and lo <= 20 and hi >= -20 else self.ch([0, 1, 255, 127, 128, 65535, 0x7fffffff, 4])
                if v < t.lo or v > t.hi:
                    continue
                w = v
                if self.p(.12) and v + 2 <= t.hi:
                    w = v + self.ri(1, 2)
                if any(x in labels for x in range(v, w + 1)):
                    continue
                labels |= set(range(v, w + 1))
                x = self.lit(v)
                if v < 0 and not t.s:
                    continue
                ls.append("case %s:" % x.x if v == w else "case %d ... %d:" % (v, w))
            if i == dflt:
                ls.insert(self.ri(0, len(ls)), "default:")
            if not ls:
                continue
            out += ls
            out += self.ind(["{"] + self.ind(self.block(self.ri(1, 2), d - 1)) + ["}"]) if self.p(.5) else self.ind(self.block(self.ri(1, 2), d - 1, nodecl=True))
            r = self.rnd.random()
            if r < .6:
                out.append("  break;")
            elif r < .7:
                out += self.ind(self.jump(["break"]))
        if not out:
            out = ["default: ;"]
        self.scopes.pop()
        return ["switch (%s) {" % e.x] + out + ["}"]

    def label(self):
        self.lab += 1
        return "L%d" % self.lab

    def s_goto(self, d):
        k = self.ri(0, 6)
        l = self.label()
        if k == 0:  # out of a nest
            i, j, n, m = self.new("i"), self.new("j"), self.ri(2, 6), self.ri(2, 6)

            def body():
                self.add(i, INT, "l:" + i, ro=True, iv=(0, n - 1))
                self.add(j, INT, "l:" + j, ro=True, iv=(0, m - 1))
                return self.block(1, d - 1) + self.jump(["goto " + l, "goto " + l, "break", "continue"]) + self.block(1, d - 1)
            b = self.loop(n * m, body, d)
            return ["for (int %s = 0; %s < %d; %s++) {" % (i, i, n, i), "  for (int %s = 0; %s < %d; %s++) {" % (j, j, m, j)] + self.ind(self.ind(b)) + \
                ["  }"] + self.ind(self.block(1, 0, nodecl=True)) + ["}", l + ":"] + self.block(1, 0, nodecl=True)
        if k == 1:  # back, counted
            i, n = self.new("i"), self.ri(2, 6)

            def body():
                self.add(i, INT, "l:" + i, ro=True, iv=(0, n - 1))
                return self.block(self.ri(1, 2), d - 1)
            b = self.loop(n, body, d)
            c = self.iexpr(1)
            if c.w:
                c = self.lit()
            self.use(c)
            return ["{", "  int %s = 0;" % i, l + ":"] + self.ind(b) + ["  if (++%s < %d%s) goto %s;" % (i, n, self.ch(["", " && " + self.par(c, LAND + 1)]), l), "  ck(%s);" % i, "}"]
        if k == 2:  # into a loop's body
            i, n = self.new("i"), self.ri(2, 6)

            def body():
                self.add(i, INT, "l:" + i, ro=True, iv=(0, n - 1))
                return self.block(1, d - 1, nodecl=True), self.block(self.ri(1, 2), d - 1, nodecl=True)
            a, b = self.loop(n, body, d)
            c = self.use(self.iexpr(2))
            return ["{", "  int %s = %d;" % (i, self.ri(0, n - 1)), "  if (%s) goto %s;" % (c.x, l), "  for (%s = 0; %s < %d; %s++) {" % (i, i, n, i)] + self.ind(self.ind(a)) + \
                ["  " + l + ":"] + self.ind(self.ind(b)) + ["  }", "  ck(%s);" % i, "}"]
        if k == 3:  # forward over statements, into an else arm
            c, c2 = self.use(self.iexpr(2)), self.use(self.iexpr(2))
            return ["if (%s) {" % c.x] + self.ind(self.block(1, d - 1, nodecl=True)) + ["  if (%s) goto %s;" % (c2.x, l)] + self.ind(self.block(1, d - 1, nodecl=True)) + \
                ["} else {"] + self.ind(self.block(1, d - 1, nodecl=True)) + [l + ":"] + self.ind(self.block(1, d - 1, nodecl=True)) + ["}"]
        if k == 4:  # Duff's device
            i, n = self.new("i"), self.ri(2, 5)
            e = self.use(self.fit(self.iexpr(2), 0, 3))

            def body():
                self.add(i, INT, "l:" + i, ro=True, iv=(0, n))
                return [self.block(1, 0, nodecl=True) for _ in range(4)]
            bs = self.loop(n, body, d)
            return ["{", "  int %s = %d;" % (i, n), "  switch (%s) {" % e.x, "  case 0:", "    do {"] + self.ind(self.ind(self.ind(bs[0]))) + ["  case 3:"] + \
                self.ind(self.ind(self.ind(bs[1]))) + ["  case 2:"] + self.ind(self.ind(self.ind(bs[2]))) + ["  case 1:"] + self.ind(self.ind(self.ind(bs[3]))) + \
                ["    } while (--%s > 0);" % i, "  }", "}"]
        if k == 5:  # a state machine
            s, i, n = self.new("s"), self.new("i"), self.ri(3, 9)
            ls = [self.label() for _ in range(3)]

            def body():
                self.add(i, INT, "l:" + i, ro=True, iv=(0, n))
                return [(self.block(1, 0, nodecl=True), self.use(self.iexpr(2))) for _ in range(3)]
            bs = self.loop(n, body, d)
            out = ["{", "  int %s = 0;" % i]
            for q in range(3):
                b, c = bs[q]
                x, y = self.rnd.sample(ls, 2)
                out += ["%s:" % ls[q]] + self.ind(b) + ["  if (%s++ >= %d) goto %s;" % (i, n - 1, l), "  if (%s) goto %s; else goto %s;" % (c.x, x, y)]
            return out + [l + ":", "  ck(%s);" % i, "}"]
        # two ways to one label past an inner block
        c, c2 = self.use(self.iexpr(2)), self.use(self.iexpr(2))
        return ["{"] + self.ind(self.block(1, d - 1, nodecl=True)) + ["  if (%s) goto %s;" % (c.x, l), "  {"] + self.ind(self.ind(self.block(2, d - 1))) + \
            ["    if (%s) goto %s;" % (c2.x, l), "  }"] + self.ind(self.block(1, 0, nodecl=True)) + [l + ": ;", "}"] + self.block(1, 0, nodecl=True)

    def arrays(self, pred=lambda t: True, write=False):
        return [o for o in self.visible() if isinstance(o[2], Arr) and isinstance(o[2].el, T) and not o[5] and not (write and o[4]) and pred(o[2])]

    def s_ptr(self, d):
        """a pointer walked over an array, or held at a place of it"""
        os = self.arrays(write=True)
        if not os:
            return None
        o = self.ch(os)
        a, t, n = o[0], o[2].el, o[2].n
        q = self.new("q")
        k = self.ri(0, 5)
        fx = "ckd" if t.kind == "float" else "ckw" if t.w == 128 else "ck"
        self.use(E("", 0, INT, 0, 0, frozenset([o[3]]), frozenset([o[3]])))
        if k <= 1:
            def body():
                self.add("*" + q, t, o[3], text="*" + q, prec=UNARY)
                self.mult_ok = True
                return self.block(self.ri(1, 2), d - 1)
            b = self.loop(n, body, d)
            self.fn["w"].add("g:h")
            if k == 0:
                return ["for (%s *%s = %s; %s < %s + %d; %s++) {" % (t.name, q, a, q, a, n, q)] + self.ind(b) + ["}"]
            return ["for (%s *%s = &%s[%d]; %s != %s; ) {" % (t.name, q, a, n, q, a), "  --%s;" % q] + self.ind(b) + ["}"]
        if k == 2:  # *q++ and pointers' difference
            self.fn["w"].add("g:h")
            q2 = self.new("q")
            self.scopes.append([])
            self.add("*" + q, t, o[3], text="*" + q, prec=UNARY)
            lv = self.walk(self.scopes[-1][-1], 0)
            self.scopes.pop()
            e = self.assign_to(LV("*%s++" % q, UNARY, t, o[3]), 2)
            if e is None or "?" in e.x:
                e = E("*%s++ = %d" % (q, self.ri(0, 100)), ASSIGN, t, 0, 0)
            e = E("*%s++ = %d" % (q, self.ri(0, 100)), ASSIGN, t, 0, 0) if e.x.startswith(("+", "-")) or not e.x.startswith("*%s++ " % q) else e
            self.use(e)
            return ["{", "  %s *%s = %s, *%s = %s + %d;" % (t.name, q, a, q2, a, n), "  while (%s < %s) %s;" % (q, q2, e.x),
                    "  ck(%s - %s);" % (q, a), "  while (%s-- > %s + 1) %s(*%s);" % (q2, a, fx, q2), "}"]
        i = self.index(n, 2)
        self.use(i)
        if k == 3:  # held at a place, the array read through it
            self.fn["w"].add("g:h")
            j = self.ri(0, n - 1)
            return ["{", "  %s *%s = %s + %d;" % (t.name, q, a, j), "  %s(%s[%d]);" % (fx, q, self.ri(-j, n - 1 - j)),
                    "  %s(*(%s + (%s) - %d));" % (fx, q, i.x, j) if not i.w else "  %s(*%s);" % (fx, q), "  ck(&%s[%d] - %s);" % (a, self.ri(0, n), q),
                    "  ck(%s %s %s + %d);" % (q, self.ch(["<", "==", ">=", "!="]), a, self.ri(0, n)), "}"]
        # a pointer to the element an expression picks, then statements through it
        self.scopes.append([])
        self.add("*" + q, t, o[3], text="*" + q, prec=UNARY)
        b = self.block(self.ri(1, 3), d - 1)
        self.scopes.pop()
        return ["{", "  %s *%s = &%s[%s];" % (t.name, q, a, i.x)] + self.ind(b) + ["}"]

    def s_rec(self, d):
        """a struct assigned whole, or a pointer to one"""
        os = [o for o in self.visible() if isinstance(o[2], Rec) and not o[4] and not o[5]]
        if not os:
            return None
        o = self.ch(os)
        t = o[2]
        lx = o[0] if o[1] >= UNARY else "(" + o[0] + ")"
        k = self.rnd.random()
        if k < .5:
            e = self.rexpr(t, 2)
            if e is None or clash1(e.w, {o[3]}):
                return None
            self.use(e), self.use(E("", 0, INT, 0, 0, NONE, frozenset([o[3]])))
            if self.p(.3):
                m = self.ch([m for m in t.members if isinstance(m[1], T) and m[0]] or [None])
                if m and not (m[2] and m[2] > 32):
                    self.fn["w"].add("g:h")
                    return ["%s((%s = %s).%s);" % ("ckd" if m[1].kind == "float" else "ckw" if m[1].w == 128 else "ck", lx, e.x, m[0])]
            return ["%s = %s;" % (lx, self.par(e, ASSIGN))]
        q = self.new("q")
        self.scopes.append([])
        self.add("*" + q, t, o[3], text="*" + q, prec=UNARY)
        b = self.block(self.ri(1, 3), d - 1)
        self.scopes.pop()
        return ["{", "  %s *%s = %s;" % (t.name, q, "&" + lx if o[0][0] != "*" else o[0][1:])] + self.ind(b) + ["}"]

    def s_union(self, d):
        os = [o for o in self.visible() if isinstance(o[2], Rec) and o[2].union and not o[4] and not o[5]]
        if not os:
            return None
        o = self.ch(os)
        out = []
        for _ in range(2):
            lv = self.walk(o, 2)
            e = self.assign_to(lv, 2, stmt=True)
            if e is not None:
                out.append(self.use(e).x + ";")
            out.append(self.ck(self.read(self.walk(o, 2))))
        return out

    def s_static(self, d):
        """a static local, counted in the function's calls"""
        if self.fn.get("static") or self.nodecl:
            return None
        t = self.ch([x for x in self.itypes()])
        name = self.new("st")
        if self.p(.4):
            t = Arr(t, self.ri(2, 5))
        cm, self.constmode = self.constmode, True
        x, _ = self.init(t, 1)
        self.constmode = cm
        out = ["{", "  " + self.decl(name, t, x if self.p(.8) else None, "static ")]
        self.scopes.append([])
        self.add(name, t, "g:%s.%s" % (self.fn["name"], name))
        b = self.block(self.ri(2, 3), d - 1)
        self.scopes.pop()
        return out + self.ind(b) + ["}"]

    def s_fp(self, d):
        if not self.fptabs:
            return None
        k = self.rnd.random()
        if k < .5:
            e = self.call_ptr(3)
            return [self.ck(e)] if e is not None else None
        tab, sig, n, fs, region = self.ch(self.fptabs)
        q = self.new("fp")
        c = self.use(self.iexpr(2))
        a, b = self.ch(fs), self.ch(fs)
        m = {"ret": sig.ret, "params": sig.params, "r": a["r"] | b["r"], "w": a["w"] | b["w"], "cost": max(a["cost"], b["cost"])}
        if m["cost"] * self.mult > self.budget:
            return None
        e = self.call_with(q, m, 2)
        if e is None:
            return None
        return ["{", "  %s *%s = %s ? %s : %s;" % (sig.name, q, self.par(c, LOR), a["name"], self.ch(["&", ""]) + b["name"]), "  " + self.ck(e),
                "  ck(%s == %s);" % (q, a["name"]) if a is not b else "  ck(%s != 0);" % q, "}"]

    def s_va(self, d):
        fs = self.vas
        f = self.ch(fs)
        n = self.ri(0, 7)
        args, r, w = [], set(), set()
        for i in range(n):
            t = f["seq"][i % len(f["seq"])]
            if isinstance(t, Rec):
                e = self.rexpr(t, 1)
                if e is None:
                    n = i
                    break
            else:
                e = self.fexpr(2, FLIM[t]) if t.kind == "float" else self.expr(2)
                if t.kind == "int" and conv(e, t) is None:
                    e = self.lit()
                if promote(e.t, e.bw) is not t and not (t is DOUBLE and e.t is FLOAT):
                    e = self.cast(t, e) or self.cast(t, self.lit())
            if any(clash(e, q) for q in args):
                e = self.cast(t, self.lit()) if isinstance(t, T) else None
                if e is None:
                    n = i
                    break
            args.append(e)
        for e in args:
            self.use(e)
        self.fn["cost"] += 40 * self.mult
        self.fn["w"].add("g:h")
        return ["ck(%s(%s));" % (f["name"], ", ".join([str(n)] + [self.par(e, ASSIGN) for e in args]))]

    # ----------------------------------------------------------------------------------------------------- the program
    def make_types(self):
        out = []
        if self.has("enums"):
            for i in range(self.ri(1, 3)):
                neg = self.p(.5)
                names, v = [], -self.ri(1, 100) if neg else self.ri(0, 5)
                xs = []
                for j in range(self.ri(2, 6)):
                    nm = "%sE%d_%d" % (self.pre, i, j)
                    if self.p(.4):
                        v = v + self.ri(0, 1000)
                        xs.append("%s = %d" % (nm, v) if not (names and self.p(.4)) else "%s = %s + %d" % (nm, names[-1][0], v - names[-1][1]))
                    elif j == 0:
                        xs.append("%s = %d" % (nm, v))
                    else:
                        v = names[-1][1] + 1
                        xs.append(nm)
                    names.append((nm, v))
                fixed = self.p(.25)
                base = self.ch([UCHAR, SHORT, LONG, UINT]) if fixed else INT if neg else UINT
                if fixed and any(not base.lo <= v <= base.hi for _, v in names):
                    fixed, base = False, INT if neg else UINT
                e = base.as_enum("enum %se%d" % (self.pre, i))
                e.consts, e.ct = names, base if fixed else INT
                self.enums.append(e)
                out.append("enum %se%d%s { %s };" % (self.pre, i, " : " + base.name if fixed else "", ", ".join(xs)))
        for i in range(self.ri(1, 3) if self.has("structs") or self.has("bitfields") or self.has("inits") else 0):
            ms = []
            tag = "%ss%d" % (self.pre, i)
            for j in range(self.ri(1, 7)):
                nm = "m%d" % j
                k = self.rnd.random()
                if self.has("bitfields") and k < .65:
                    t = self.ch([INT, UINT, INT, UINT, SCHAR, UCHAR, SHORT, USHORT, LONG, ULONG, ULLONG, LLONG] + ([BOOL] * 3 if self.p(.4) else []))
                    if t is BOOL:
                        ms.append((nm, t, 1))
                    else:
                        ms.append((nm, t, self.ri(1, t.w)))
                    if self.p(.08):
                        ms.append(("", INT, 0 if self.p(.5) else self.ri(1, 9)))
                elif self.recs and k < .75:
                    r = self.ch(self.recs)
                    ms.append((nm, Arr(r, 2) if self.p(.3) else r, None))
                elif k < .85:
                    ms.append((nm, Arr(self.ty(), self.ri(1, 5)), None))
                else:
                    ms.append((nm, self.ty(), None))
            if not any(m[0] for m in ms):
                ms.append(("m9", INT, None))
            attr = " __attribute__((packed))" if self.has("bitfields") and self.p(.15) else ""
            r = Rec(tag, [m for m in ms if m[0]])
            self.recs.append(r)
            out.append("struct%s %s { %s };" % (attr, tag, " ".join(self.member(m) for m in ms)))
        for i in range(self.ri(1, 2) if self.has("unions") else 0):
            tag = "%su%d" % (self.pre, i)
            if self.p(.6):
                ms = [("a", ULONG, None), ("b", Arr(UCHAR, 8), None), ("c", Arr(SHORT, 4), None), ("d", Arr(UINT, 2), None), ("e", LLONG, None)]
            else:
                ms = [("a", UINT, None), ("b", Arr(SCHAR, 4), None), ("c", Arr(USHORT, 2), None), ("d", INT, None)]
            if self.has("bitfields"):
                t = Rec(tag + "f", [("x", UINT, 5), ("y", INT, 11), ("z", UINT, 16)])
                out.append("struct %sf { unsigned x : 5; int y : 11; unsigned z : 16; };" % tag)
                ms.append(("f", t, None))
            ms = ms[:1] + self.rnd.sample(ms[1:], self.ri(1, len(ms) - 1))
            r = Rec(tag, ms, True)
            self.unions.append(r)
            out.append("union %s { %s };" % (tag, " ".join(self.member(m) for m in ms)))
            if self.p(.5) and (self.has("structs") or self.has("inits")):
                s = Rec(tag + "s", [("k", self.ch([INT, SCHAR, LONG]), None), ("u", r, None), ("t", self.ch([UCHAR, UINT]), None)])
                self.recs.append(s)
                out.append("struct %ss { %s };" % (tag, " ".join(self.member(m) for m in s.members)))
        return out

    def member(self, m):
        nm, t, bw = m
        if bw is not None:
            return "%s %s: %d;" % (t.name, nm + " " if nm else "", bw)
        return self.decl(nm, t)

    def global_(self):
        t = self.objtype()
        name = self.pre + self.new("g")
        self.constmode = True
        x, _ = self.init(t, 2 if isinstance(t, T) else 1)
        self.constmode = False
        vol = isinstance(t, T) and self.p(.08)
        ro = self.p(.08)
        self.add(name, t, "g:" + name, ro=ro, vol=vol)
        return self.decl(name, t, x if self.p(.88) or ro else None, self.ch(["static ", "static ", ""]) + ("volatile " if vol else "") + ("const " if ro else ""))

    def ptypes(self):
        ps = []
        for _ in range(self.ri(0, 4) if self.p(.9) else self.ri(6, 9)):
            k = self.rnd.random()
            if self.recs and k < .3 and self.has("structs"):
                ps.append((self.ch(self.recs), 1) if self.p(.4) else self.ch(self.recs))
            elif self.unions and k < .3:
                ps.append(self.ch(self.unions))
            elif self.has("arrays") and k < .5:
                gs = [o for o in self.scopes[0] if isinstance(o[2], Arr) and isinstance(o[2].el, T) and not o[4]]
                if gs:
                    a = self.ch(gs)[2]
                    ps.append((a.el, self.ri(1, a.n)))
            else:
                ps.append(self.ty())
        return ps

    def ptext(self, ps, names=None):
        xs = []
        for i, t in enumerate(ps):
            nm = names[i] if names else ""
            if isinstance(t, tuple):
                xs.append("%s *%s" % (t[0].name, nm))
            elif isinstance(t, Fun):
                xs.append("%s *%s" % (t.name, nm))
            else:
                xs.append(("%s %s" % (t.name, nm)).rstrip())
        return ", ".join(xs) or "void"

    def function(self, ret, ps, size, d):
        name = self.pre + self.new("f")
        self.fn = {"name": name, "ret": ret, "params": ps, "r": set(), "w": set(), "cost": 5}
        names = [self.new("a") for _ in ps]
        self.scopes.append([])
        for i, t in enumerate(ps):
            if isinstance(t, tuple):
                if t[1] == 1 and self.p(.5) or isinstance(t[0], Rec):
                    self.add("*" + names[i], t[0], "*%d" % i, text="*" + names[i], prec=UNARY)
                else:
                    self.add(names[i], Arr(t[0], t[1]), "*%d" % i)
            else:
                self.add(names[i], t, "l:" + names[i])
        body = []
        for _ in range(self.ri(1, 2)):
            body += self.local()
        for _ in range(size):
            body += self.stmt(d) if self.p(.85) else self.local()
        if isinstance(ret, Rec):
            e = self.rexpr(ret, 1)
            if e is None:
                x, r = self.init(ret, 1)
                e = E("(%s)%s" % (ret.name, x), POST, ret, 0, 0, frozenset(r))
        elif ret.kind == "float":
            e = self.fexpr(2, FLIM[ret])
        else:
            e = self.expr(3)
            if conv(e, ret) is None:
                e = self.lit()
        self.use(e)
        body = self.seen(body + ["return %s;" % e.x])
        self.scopes.pop()
        q = self.ch(["static ", "static ", "static __attribute__((noinline)) ", "static inline ", ""])
        out = ["%s%s %s(%s) {" % (q, ret.name, name, self.ptext(ps, names))] + self.ind(body) + ["}"]
        f = self.fn
        f["r"], f["w"] = frozenset(f["r"]), frozenset(f["w"])
        self.funs.append(f)
        self.fn = None
        return out

    def variadic(self):
        name = self.pre + self.new("va")
        seq = [self.ch([INT, UINT, LONG, ULONG, LLONG, INT] + ([DOUBLE] * 3 if self.has("floats") or self.p(.3) else []) + ([I128] if self.has("int128") else []))
               for _ in range(self.ri(1, 4))]
        if self.recs and self.p(.4):
            seq[self.ri(0, len(seq) - 1)] = self.ch(self.recs)
        self.vas.append({"name": name, "seq": seq})
        out = ["static int %s(int n, ...) {" % name, "  va_list ap;", "  int r = n;", "  va_start(ap, n);"]
        two = self.p(.3)
        if two:
            out += ["  va_list aq;", "  va_copy(aq, ap);"]
        out += ["  for (int i = 0; i < n; i++) {", "    switch (i %% %d) {" % len(seq)]
        for i, t in enumerate(seq):
            if isinstance(t, Rec):
                m = self.ch([m for m in t.members if isinstance(m[1], T)] or [None])
                if m is None:
                    x = "{ %s z = va_arg(ap, %s); (void)z; ck(%d); }" % (t.name, t.name, i)
                else:
                    x = "{ %s z = va_arg(ap, %s); %s(z.%s); }" % (t.name, t.name, "ckd" if m[1].kind == "float" else "ckw" if m[1].w == 128 else "ck", m[0])
            elif t.kind == "float":
                x = "ckd(va_arg(ap, double));"
            else:
                x = "%s(va_arg(ap, %s)); r ^= i;" % ("ckw" if t.w == 128 else "ck", t.name)
            out.append("    %s: %s break;" % ("case %d" % i if i < len(seq) - 1 else "default", x))
        out += ["    }", "  }"]
        if two:
            t = seq[0]
            if isinstance(t, T):
                out += ["  if (n) %s(va_arg(aq, %s));" % ("ckd" if t.kind == "float" else "ckw" if t.w == 128 else "ck", t.name)]
            out += ["  va_end(aq);"]
        return out + ["  va_end(ap);", "  return r;", "}"]

    def recursive(self):
        """a function that calls itself, its depth its first parameter, or two that call each other"""
        t = self.ch([x for x in (INT, LONG, UINT, SHORT, UCHAR, ULLONG)])
        a, b = self.pre + self.new("rec"), None
        f = {"name": a, "ret": t, "params": [], "r": set(), "w": set(), "cost": 5}
        self.fn = f
        self.scopes.append([])
        self.add("n", INT, "l:n", ro=True, iv=(-2, 12))
        self.add("x", t, "l:x")
        self.mult = 60
        body = self.local() + self.stmt(1) + self.stmt(0)
        e = self.fit(self.iexpr(2), 0, 1000)
        e2 = self.fit(self.iexpr(2), 0, 1000)
        self.use(e), self.use(e2)
        self.mult = 1
        self.scopes.pop()
        out = ["static %s %s(int n, %s x) {" % (t.name, a, t.name)] + self.ind(body) + ["  if (n <= 0) return %s;" % e.x]
        two = self.p(.5)
        out += ["  %s y = %s(n - %d, %s);" % (t.name, a, self.ri(1, 2), self.par(e2, ASSIGN))]
        if two:
            out += ["  if (y & 1) y ^= %s(n - 3, y);" % a]
        out += ["  ck(y);", "  return y ^ x;", "}"]
        f["w"].add("g:h")
        self.fn = None
        f["r"], f["w"], f["cost"] = frozenset(f["r"]), frozenset(f["w"]), max(f["cost"], 400)
        self.recf = f
        return out

    def program(self):
        out = ["/* seed %d, family %s */" % (self.seed, self.family)]
        self.vas = []
        self.recf = None
        self.scopes = [[]]
        out += self.make_types()
        for _ in range(self.ri(2, 5)):
            out.append(self.global_())
        if (self.has("arrays") or self.has("loops")) and not self.arrays():
            t = self.ty()
            n = self.ri(3, 8)
            name = self.pre + self.new("g")
            self.constmode = True
            x, _ = self.init(Arr(t, n), 1)
            self.constmode = False
            self.add(name, Arr(t, n), "g:" + name)
            out.append(self.decl(name, Arr(t, n), x, "static "))
        if self.has("varargs"):
            for _ in range(self.ri(1, 2)):
                out += self.variadic()
        if self.has("recurse"):
            out += self.recursive()
        if self.has("fnptr"):
            for _ in range(self.ri(1, 2)):
                ret, ps = self.ty(), self.ptypes()
                sname = self.pre + self.new("sig")
                sig = Fun(ret, ps, sname)
                out.append("typedef %s %s(%s);" % (ret.name, sname, self.ptext(ps)))
                k = self.ri(2, 4)
                for _ in range(k):
                    out += self.function(ret, ps, self.ri(1, 2), 1)
                fs = self.funs[-k:]
                self.sigs += [(f["name"], sig) for f in fs]
                n = self.ri(k, k + 2)
                xs = [fs[i % k] for i in range(n)]
                self.rnd.shuffle(xs)
                tab = self.pre + self.new("tab")
                out.append("static %s *%s%s[%d] = {%s};" % (sname, self.ch(["", "const "]), tab, n, ", ".join(self.ch(["", "&"]) + f["name"] for f in xs)))
                self.fptabs.append((tab, sig, n, fs, "g:" + tab))
        for _ in range(self.ri(1, 3)):
            k = self.rnd.random()
            ret = self.ch(self.recs + self.unions) if (self.recs or self.unions) and k < .35 and (self.has("structs") or self.has("unions")) else self.ty()
            out += self.function(ret, self.ptypes(), self.ri(2, 4), 2)
        if self.has("unused"):
            self.fn = {"name": "", "ret": INT, "params": [], "r": set(), "w": set(), "cost": 0}
            t = self.ty()
            out.append("static %s;" % self.decl(self.pre + "never", t)[:-1])
            out.append("static int %snever1(int a, %s b) { int c = a; %s: return 1; }" % (self.pre, t.name, self.label()))
            out.append("static void %snever2(void) { %snever1(1, 2); }" % (self.pre, self.pre))
        # the program's own main
        self.fn = {"name": self.pre + "main", "ret": INT, "params": [], "r": set(), "w": set(), "cost": 0}
        out.append("static void %smain(void) {" % self.pre)
        self.scopes.append([])
        pt = lambda: ["  pt(%d, %d);" % (self.seed, self.next_point())]
        for f in list(self.funs):
            n = self.ri(1, 3)
            for _ in range(n):
                self.budget = 60000
                self.fn["cost"] = 0
                e = self.call_with(f["name"], f, 2)
                if e is None:
                    continue
                if isinstance(e.t, Rec):
                    v = self.new("v")
                    out.append("  %s %s = %s;" % (e.t.name, v, e.x))
                    self.add(v, e.t, "l:" + v)
                else:
                    out.append("  " + self.ck(e))
                out += pt()
        if self.recf:
            for _ in range(2):
                out.append("  ck(%s(%d, %d));" % (self.recf["name"], self.ri(0, 12), self.ri(0, 100)))
            out += pt()
        for _ in range(self.ri(2, 5)):
            self.budget = 60000
            self.fn["cost"] = 0
            out += self.ind(self.local() if self.p(.3) else self.stmt(2))
            out += pt()
        # every object of the program, whole
        for s in self.scopes:
            for o in s:
                out += self.ind(self.dump(o[0], o[2], 0))
        out += pt()
        self.scopes.pop()
        out.append("}")
        return out

    def next_point(self):
        self.point += 1
        return self.point

    def dump(self, x, t, k):
        if isinstance(t, Arr):
            i = "k%d" % k
            return ["for (int %s = 0; %s < %d; %s++) {" % (i, i, t.n, i)] + self.ind(self.dump("%s[%s]" % (x, i), t.el, k + 1)) + ["}"]
        if isinstance(t, Rec):
            return [y for m in t.members for y in self.dump("%s.%s" % (x, m[0]), m[1], k)]
        if isinstance(t, Fun):
            return []
        return ["%s(%s);" % ("ckd" if t.kind == "float" else "ckw" if t.w == 128 else "ck", x)]


HEAD = """#include <stdio.h>
#include <stdarg.h>
#include <string.h>
static unsigned long long h;
static int tr;
static void ck(unsigned long long v) {
  h = (h ^ v) * 0x100000001b3ull;
  h ^= h >> 31;
#ifdef TRACE
  printf("  %d: %llx\\n", tr++, v);
#endif
}
static void ckw(unsigned __int128 v) { ck((unsigned long long)v); ck((unsigned long long)(v >> 64)); }
static void ckd(double d) {
  unsigned long long u;
  memcpy(&u, &d, sizeof u);
  ck(u);
}
static void pt(int seed, int n) { printf("%d.%d %016llx\\n", seed, n, h); }
"""


def bundle(seeds, family, trace=False):
    """one C file: a program a seed, and main"""
    out = [("#define TRACE 1\n" if trace else "") + HEAD]
    for s in seeds:
        out.append("\n".join(Gen(s, family).program()) + "\n")
    out.append("int main(void) {")
    out += ["  h = 14695981039346656037ull; tr = 0; p%d_main();" % s for s in seeds]
    return "\n".join(out + ["  return 0;", "}"]) + "\n"


def main():
    a = sys.argv[1:]
    fam, out, trace, seeds, drop = "all", None, False, [], set()
    while a:
        x = a.pop(0)
        if x == "--family":
            fam = a.pop(0)
        elif x == "--out":
            out = a.pop(0)
        elif x == "--trace":
            trace = True
        elif x == "--drop":
            drop = {int(y) for y in a.pop(0).split(",") if y}
        elif x == "--families":
            print(" ".join(FAMILIES + MORE))
            return 0
        elif "-" in x[1:]:
            lo, hi = x.split("-")
            seeds += range(int(lo), int(hi) + 1)
        else:
            seeds.append(int(x))
    if fam not in FAMILIES + MORE + ["all"] or not seeds:
        print(__doc__, file=sys.stderr)
        return 2
    text = bundle([s for s in seeds if s not in drop], fam, trace)
    if out:
        with open(out, "w") as f:
            f.write(text)
    else:
        sys.stdout.write(text)
    return 0


if __name__ == "__main__":
    sys.exit(main())
