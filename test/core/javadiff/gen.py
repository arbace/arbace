#!/usr/bin/env python3
"""Random Java programs of one right answer for Arbace's roads (doc/core/SPEC.md, "Random Java programs over the roads").

Usage: python3 -I gen.py --out DIR [--counts FILE] [--families LIST] SEED...
       python3 -I gen.py --fixture NAME [--families LIST] SEED > NAME.java

One package a seed, DIR/pSEED/Main.java: a class whose static state, helpers, classes and tests are random; main runs each test
and prints the state after it, a line "SEED.TEST ...", so the first line that differs is near its cause. The same seed and
generator give the same program. Every program is deterministic by the Java language specification: no identity hash, no time,
no thread; loops are bounded and a counter of fuel ends what grows; a NullPointerException, a ClassCastException and an
initializer's error print their class alone (their messages are the JVM's), the others their message too.
Every value counts: a local variable is taken into a sum when its block ends (see; at once when nothing reads it), and so is what the caps on lines and on the
trace cut; each test prints the sum, "seen N" (gen-seeds-1224: 3 locals of 10 were computed and read by nothing).
A random statement or expression may do anything to the state its neighbours read: Java orders all of it (JLS 15.7).
--fixture prints the seed's program as a class of test/j2g/fixtures/java: its tests are the methods tA, tB, ..., each giving the
lines it would print as one string, of what the fixtures' small world has (no collections).
--counts writes how many times each feature was generated, a line "FEATURE N PROGRAMS".
"""
import random
import re
import sys
from collections import Counter

INTS = ["byte", "short", "char", "int", "long"]
SMALL = ["byte", "short", "char", "int"]
NUMS = INTS + ["float", "double"]
PRIMS = NUMS + ["boolean"]
BOX = {"int": "Integer", "long": "Long", "short": "Short", "byte": "Byte", "char": "Character", "boolean": "Boolean",
       "float": "Float", "double": "Double"}
UNBOX = {v: k for k, v in BOX.items()}
CODE = {"byte": "b", "short": "s", "char": "c", "int": "i", "long": "l", "float": "f", "double": "d", "boolean": "z", "String": "t",
        "Integer": "I", "Long": "L", "Character": "C", "Double": "D", "C0": "o"}
EDGE = {"byte": [0, 1, -1, 127, -128, 5], "short": [0, 1, -1, 32767, -32768, 255], "char": [0, 1, 65, 97, 48, 65535, 0x7F],
        "int": [0, 1, -1, 2, 3, 7, 31, 32, 33, 127, 128, 255, 65535, 2147483647, -2147483648, 1000003, -7],
        "long": [0, 1, -1, 2, 63, 64, 65, 2147483648, -2147483649, 9223372036854775807, -9223372036854775808, 4294967295, 1000000007]}
FLO = ["0.0f", "-0.0f", "1.5f", "-2.25f", "Float.NaN", "Float.POSITIVE_INFINITY", "Float.NEGATIVE_INFINITY", "Float.MAX_VALUE",
       "Float.MIN_VALUE", "16777217f", "3.0e10f", "0.1f", "1e-40f", "2147483647f"]
DBL = ["0.0", "-0.0", "1.5", "-2.25", "Double.NaN", "Double.POSITIVE_INFINITY", "Double.NEGATIVE_INFINITY", "Double.MAX_VALUE",
       "Double.MIN_VALUE", "9007199254740993.0", "1e19", "0.1", "-1e-310", "4294967296.5", "2147483648.0"]
STR = ['""', '"a"', '"b"', '"Zq"', '"0"', '"null"', '"\\u00e9x"', '"AaAa"', '"BBBB"', '"\\ud83d\\ude00"', '"\\t|"']


class V:
    """a variable: its text, its type, whether it may be assigned, whether a lambda may read it"""

    def __init__(self, name, ty, w=True, cap=False):
        self.name, self.ty, self.w, self.cap = name, ty, w, cap


def see(v):
    """the variable's value into the test's sum"""
    return "see(%s);" % ("Arrays.toString(%s)" % v.name if v.ty.endswith("[]") else
                         "%s == null ? \"-\" : %s.x + \" \" + %s.y + \" \" + %s.n" % ((v.name,) * 4) if v.ty == "C0" else '"" + ' + v.name)


class Gen:
    def __init__(self, seed, families=None, fixture=None):
        self.fixture = self.plain = fixture
        self.sup = False
        self.seed, self.r, self.n, self.c = seed, random.Random("java-diff %d" % seed), 0, Counter()
        self.env, self.funs, self.labels, self.depth, self.types, self.families = [], [], [], 0, [], families
        self.ret, self.loop, self.nolam, self.shared = None, 0, 0, []

    # ---------------------------------------------------------------------------------------------- small things
    def f(self, name):
        self.c[name] += 1

    def ch(self, xs):
        return self.r.choice(xs)

    def p(self, x):
        return self.r.random() < x

    def id(self, b="v"):
        self.n += 1
        return "%s%d" % (b, self.n)

    def k(self):
        self.n += 1
        return self.n

    def lit(self, t):
        r = self.r
        if t == "boolean":
            return self.ch(["true", "false"])
        if t == "String":
            return self.ch(STR)
        if t == "float":
            v = self.ch(FLO) if self.p(.7) else "%sf" % round(r.uniform(-1000, 1000), 3)
            return "(%s)" % v if v[0] == "-" else v
        if t == "double":
            v = self.ch(DBL) if self.p(.7) else "%s" % round(r.uniform(-1e6, 1e6), 5)
            return "(%s)" % v if v[0] == "-" else v
        v = self.ch(EDGE[t]) if self.p(.6) else r.randint(-20, 20) if self.p(.6) else r.randint(-2**31, 2**31 - 1)
        if t == "long":
            if v == -2**63:
                return "Long.MIN_VALUE"
            return "%dL" % v if v >= 0 else "(%dL)" % v
        if t == "char":
            v &= 0xFFFF
            if 32 < v < 127 and v not in (39, 92):
                return "'%s'" % chr(v)
            return "(char) %d" % v
        if t == "int":
            return str(v) if v >= 0 else "(%d)" % v
        v = (v + 2**15) % 2**16 - 2**15 if t == "short" else (v + 128) % 256 - 128
        return "(%s) %s" % (t, v if v >= 0 else "(%d)" % v)

    def vars(self, t, w=False):
        return [v for v in self.env if v.ty == t and (not w or v.w) and (not self.nolam or v.cap)]

    # ---------------------------------------------------------------------------------------------- expressions
    def index(self, d):
        """an index of an array of four: in range mostly"""
        e = self.ex("int", d - 1)
        if self.p(.06):
            self.f("index-maybe-out")
            return e
        return "%s & 3" % e

    def array(self, t, d):
        """an expression of type t[], four long; now and then null"""
        c = CODE[t]
        if self.p(.04):
            self.f("null-array")
            return "nul_%s(%d)" % (c, self.k())
        if self.p(.12) and d > 0:
            self.f("array-by-call")
            return "arr_%s(%d)" % (c, self.k())
        if t == "int" and self.p(.15) and d > 0:
            self.f("array-of-arrays")
            return "mm[%s]" % self.index(d)
        vs = [v for v in self.env if v.ty == t + "[]" and (not self.nolam or v.cap)]
        return self.ch(vs).name if vs and self.p(.6) else "a_" + c

    def place(self, t, d):
        """something of type t that may be assigned"""
        vs = self.vars(t, True)
        k = self.r.random()
        if t in ("byte", "short", "char", "int", "long", "float", "double", "boolean", "String") and k < .35:
            self.f("element-place")
            return "%s[%s]" % (self.array(t, d), self.index(d))
        if t in ("int", "long", "byte", "double", "String") and k < .5:
            self.f("field-place")
            return "%s.%s" % (self.obj(d), {"int": "x", "long": "y", "byte": "w", "double": "g", "String": "n"}[t])
        if vs and k < .85:
            return self.ch(vs).name
        return ("Main." if self.p(.2) else "") + "s_" + CODE[t]

    def obj(self, d):
        k = self.r.random()
        if d <= 0 or k < .5:
            vs = self.vars("C0")
            return self.ch(vs).name if vs and self.p(.6) else "s_o"
        if k < .6:
            self.f("object-by-call")
            return "ob(%d, %s)" % (self.k(), self.ch(["s_o", "s_p", "null"]) if self.p(.3) else "s_p")
        if k < .72:
            self.f("new-in-expression")
            return self.newobj(d)
        if k < .8:
            self.f("conditional-object")
            return "(%s ? %s : %s)" % (self.ex("boolean", d - 1), self.obj(d - 1), self.obj(d - 1))
        if k < .86:
            self.f("assigned-object")
            return "(s_o = %s)" % self.obj(d - 1)
        return "s_p"

    def newobj(self, d):
        if self.sup:  # an object made by its own initializers, or by its constructor's super(...), never ends, before any tick
            return "s_p"
        t = self.ch(["C0", "C1", "C2"])
        return "new %s(%s)" % (t, ", ".join(self.ex(x, d - 1) for x in self.ch([["int"], ["int", "long"]])))

    def cond(self, d):
        return self.ex("boolean", d)

    def num(self, d, ts=NUMS):
        """an expression of a random numeric type: its text"""
        return self.ex(self.ch(ts), d)

    def concat(self, d):
        self.f("concat")
        parts = [self.ch(['""', self.ex("String", d - 1)])] + [self.ex(self.ch(PRIMS + ["String", "Integer", "Long"]), d - 1) for _ in range(self.r.randint(1, 3))]
        if self.p(.25):
            self.f("concat-null")
            parts.append(self.ch(["(String) null", "null", "nul_i(%d)" % self.k(), "(Object) null"]))
            if parts[-1].startswith("nul_i"):
                parts[-1] = "(%s == null)" % parts[-1]
        if self.p(.2):
            self.f("concat-sum-first")
            a = "%s + %s + " % (self.ex("int", d - 1), self.ex("char", d - 1))
            return "cut(%s%s)" % (a, " + ".join(parts))
        return "cut(%s)" % " + ".join(parts)

    def leaf(self, t):
        if t in UNBOX and t not in ("Integer", "Long", "Character", "Double"):
            return "(%s) %s" % (t, self.lit(UNBOX[t]))
        if t in UNBOX:
            vs = self.vars(t)
            return self.ch(vs).name if vs and self.p(.5) else "s_" + CODE[t] if self.p(.5) else "%s.valueOf(%s)" % (t, self.lit(UNBOX[t]))
        if t == "C0":
            return self.obj(0)
        k = self.r.random()
        vs = self.vars(t)
        if vs and k < .5:
            return self.ch(vs).name
        if k < .7:
            return "s_" + CODE[t]
        return self.lit(t)

    def ex(self, t, d):
        if t == "C0":
            return self.obj(d)
        if d <= 0 or self.p(.12):
            return self.leaf(t)
        k = self.r.random()
        # what any type can be
        if k < .09:
            self.f("traced")
            c = CODE.get(t)
            if c and t not in ("Integer", "Long", "Character", "Double"):
                return "t_%s(%d, %s)" % (c, self.k(), self.ex(t, d - 1))
        elif k < .11 and t in PRIMS:
            self.f("throwing-operand")
            return "k_%s(%d, %s)" % (CODE[t], self.k(), self.ex(t, d - 1))
        elif k < .16:
            self.f("conditional")
            return "(%s ? %s : %s)" % (self.cond(d - 1), self.ex(t, d - 1), self.ex(t, d - 1))
        elif k < .24 and t in PRIMS + ["String", "Integer", "Long"] and not (t in UNBOX and self.nolam and False):
            self.f("assignment-in-expression")
            return "(%s = %s)" % (self.place(t, d - 1), self.ex(t, d - 1) if t != "String" else "cut(%s)" % self.ex(t, d - 1))
        elif k < .27:
            self.f("switch-expression")
            return self.switch_expr(t, d)
        elif k < .31 and self.funs:
            fs = [x for x in self.funs if x[1] == t]
            if fs:
                self.f("call")
                n, _, ps = self.ch(fs)
                return "%s(%s)" % (n, ", ".join(self.ex(q, d - 1) for q in ps))
        elif k < .33 and t in PRIMS and not self.nolam:
            self.f("lambda-applied")
            return self.lambda_applied(t, d)
        if t in NUMS:
            return self.numeric(t, d)
        if t == "boolean":
            return self.boolean(d)
        if t == "String":
            return self.string(d)
        u = UNBOX[t]
        k = self.r.random()
        if k < .3:
            self.f("cast-to-box")
            return "((%s) %s)" % (t, self.ex(u, d - 1))
        if k < .4 and t in ("Integer", "Long"):
            self.f("box-incremented")
            return "%s%s" % ("s_" + CODE[t], self.ch(["++", "--"])) if self.p(.5) else "(%s += %s)" % ("s_" + CODE[t], self.ex(u, d - 1))
        if k < .46:
            self.f("box-null")
            return "(%s ? null : %s)" % (self.cond(d - 1), self.ex(t, d - 1))
        return "%s.valueOf(%s)" % (t, self.ex(u, d - 1))

    def lambda_applied(self, t, d):
        arg = self.ex("int", 1)
        self.nolam += 1
        try:
            if self.p(.5):
                v = self.id("q")
                self.env.append(V(v, "int", False, True))
                b = self.ex(t, d - 1)
                self.env.pop()
                return "((Fi%s) %s -> %s).ap(%s)" % (CODE[t], v, b, arg)
            return "((Fi%s) %s -> { tick(); return %s; }).ap(%s)" % (CODE[t], self.id("q"), self.ex(t, d - 1), arg)
        finally:
            self.nolam -= 1

    def switch_expr(self, t, d):
        v = self.ex("int", d - 1)
        k = self.r.random()
        out = ["(switch (%s & 3) {" % v]
        cs = self.r.sample([0, 1, 2, 3], self.r.randint(1, 3))
        for c in cs:
            e = self.ex(t, d - 1)
            if self.p(.25):
                self.f("yield")
                out.append(" case %d -> { %s yield %s; }" % (c, self.effect(1), e))
            else:
                out.append(" case %d -> %s;" % (c, e))
        out.append(" default -> %s; })" % self.ex(t, d - 1) if k > .06 else " default -> throw new X(%d); })" % self.k())
        s = "".join(out)
        # (a switch expression whose arms' types differ is a poly expression: the cast fixes it)
        return "((%s) %s)" % (t, s) if t in PRIMS else s

    def numeric(self, t, d):
        r, k = self.r, self.r.random()
        if k < .13:
            self.f("increment")
            return self.ch(["(%s++)", "(%s--)", "(++%s)", "(--%s)"]) % self.place(t, d - 1)
        if k < .30:
            self.f("compound")
            return "(%s)" % self.compound(t, d)
        if t in ("byte", "short", "char"):
            s = self.ch(NUMS)
            self.f("narrow-from-" + s)
            return "((%s) %s)" % (t, self.ex(s, d - 1))
        if k < .42:
            s = self.ch(NUMS + (["Integer", "Long"] if t == "long" else ["Integer", "Character"] if t == "int" else []))
            self.f("convert-%s-%s" % (s, t))
            if s in ("Integer", "Long", "Character") and self.p(.5):
                return "(%s + %s)" % (self.ex(s, d - 1), self.lit(t))
            return "((%s) %s)" % (t, self.ex(s, d - 1))
        if t in ("float", "double"):
            if k < .47:
                self.f("fp-unary")
                return "(-%s)" % self.ex(t, d - 1)
            o = self.ch(["+", "-", "*", "/", "%"])
            a, b = self.ex(t, d - 1), self.num(d - 1, INTS + ["float"] + (["double"] if t == "double" else []))
            if self.p(.5):
                a, b = b, a
            self.f("fp-" + {"+": "add", "-": "sub", "*": "mul", "/": "div", "%": "rem"}[o])
            return "(%s %s %s)" % (a, o, b)
        # int, long
        if k < .47:
            self.f("unary")
            return "(%s%s)" % (self.ch(["-", "~", "+", "- -"]), self.ex(t, d - 1))
        if k < .52:
            self.f("string-to-int")
            e = self.ex("String", d - 1)
            return "((%s) h(%s))" % (t, e)
        if k < .56:
            self.f("method-on-object")
            e = "%s.m(%s)" % (self.obj(d - 1), self.ex("int", d - 1))
            return e if t == "int" else "((long) %s)" % e
        if k < .69:
            o = self.ch(["<<", ">>", ">>>"])
            self.f("shift-" + t)
            return "(%s %s %s)" % (self.ex(t if t == "long" else self.ch(SMALL), d - 1), o, self.num(d - 1, INTS))
        o = self.ch(["+", "-", "*", "/", "%", "&", "|", "^", "+", "-", "*"])
        a, b = self.ex(t if t == "long" else self.ch(SMALL), d - 1), self.num(d - 1, SMALL if t == "int" else INTS)
        if o in "/%":
            self.f("int-div" if t == "int" else "long-div")
            if self.p(.8):
                return "(%s %s (%s | 1))" % (a, o, b)
            self.f("div-maybe-zero")
            return "(%s %s %s)" % (a, o, b)
        if self.p(.5):
            a, b = b, a
        self.f("arith-" + t)
        return "(%s %s %s)" % (a, o, b)

    def compound(self, t, d):
        p = self.place(t, d - 1)
        if t in INTS and self.p(.4):
            o = self.ch(["<<=", ">>=", ">>>=", "&=", "|=", "^="])
            self.f("compound-" + ("shift" if o[0] in "<>" else "bits"))
            return "%s %s %s" % (p, o, self.num(d - 1, INTS))
        o = self.ch(["+=", "-=", "*=", "/=", "%="])
        s = self.ch(NUMS)
        self.f("compound-%s-%s" % (t, s))
        e = self.ex(s, d - 1)
        if o in ("/=", "%=") and t in INTS and s in INTS and self.p(.85):
            e = "(%s | 1)" % e
        return "%s %s %s" % (p, o, e)

    def boolean(self, d):
        k = self.r.random()
        if k < .4:
            a, b = self.num(d - 1), self.num(d - 1)
            self.f("compare")
            return "(%s %s %s)" % (a, self.ch(["<", ">", "<=", ">=", "==", "!="]), b)
        if k < .6:
            self.f("short-circuit")
            return "(%s %s %s)" % (self.cond(d - 1), self.ch(["&&", "||"]), self.cond(d - 1))
        if k < .7:
            self.f("boolean-op")
            return "(%s %s %s)" % (self.cond(d - 1), self.ch(["&", "|", "^", "==", "!="]), self.cond(d - 1))
        if k < .78:
            return "(!%s)" % self.cond(d - 1)
        if k < .84:
            self.f("boolean-compound")
            return "(%s %s %s)" % (self.place("boolean", d - 1), self.ch(["&=", "|=", "^="]), self.cond(d - 1))
        if k < .90:
            self.f("instanceof")
            return "(%s instanceof %s)" % (self.obj(d - 1), self.ch(["C0", "C1", "C2", "D0"]))
        if k < .94:
            self.f("box-compare")
            return "(%s %s %s)" % (self.ex("Integer", d - 1), self.ch(["<", "==", "!=", ">="]), self.ex("int", d - 1))
        if k < .97:
            self.f("box-equals")
            return ("same(%s, %s)" if self.plain else "java.util.Objects.equals(%s, %s)") % (self.ex(self.ch(["Integer", "Long", "String"]), d - 1), self.ex(self.ch(["Integer", "Long", "String"]), d - 1))
        self.f("null-compare")
        return "(%s %s null)" % (self.ex(self.ch(["C0", "Integer", "String"]), d - 1), self.ch(["==", "!="]))

    def string(self, d):
        k = self.r.random()
        if k < .55:
            return self.concat(d)
        if k < .75:
            self.f("string-append-assign")
            return "(%s += %s)" % (self.place("String", d - 1), self.ex(self.ch(PRIMS + ["Integer"]), d - 1))
        if k < .9:
            self.f("value-of")
            return "String.valueOf(%s)" % self.ex(self.ch(PRIMS), d - 1)
        self.f("name-of-object")
        return "%s.q()" % self.obj(d - 1)

    def e(self, t, d):
        """a whole expression"""
        return self.ex(t, d)

    # ---------------------------------------------------------------------------------------------- statements
    def effect(self, d):
        """an expression statement"""
        k = self.r.random()
        t = self.ch(NUMS + ["boolean", "String"])
        if k < .35:
            self.f("assign")
            e = self.ex(t, d)
            return "%s = %s;" % (self.place(t, d), e if t != "String" else "cut(%s)" % e)
        if k < .65:
            t = self.ch(NUMS)
            return self.compound(t, d) + ";"
        if k < .75:
            return self.ch(["%s++;", "--%s;"]) % self.place(self.ch(NUMS), d)
        if k < .82 and not self.nolam:
            self.f("box-statement")
            b = self.ch(["Integer", "Long", "Character"])
            return "s_%s = %s;" % (CODE[b], self.ex(b, d))
        if k < .9:
            return "s_o = %s;" % self.obj(d)
        self.f("call-statement")
        return "t_%s(%d, %s);" % (CODE[t], self.k(), self.ex(t, d))

    def show(self, d=2):
        ts = [self.ch(PRIMS + ["String", "Integer"]) for _ in range(self.r.randint(1, 3))]
        return "p(%s);" % " + \" \" + ".join(['"%d"' % self.k()] + [self.ex(t, d) for t in ts])

    def block(self, n, ind):
        """statements in braces: (lines, whether the end is reached)"""
        mark = len(self.env)
        out, done = [], True
        for _ in range(n):
            ls, done = self.stmt(ind)
            out += ls
            if not done:
                break
        for v in self.env[mark:]:
            at = [i for i, l in enumerate(out) if re.search(r"\b%s\b" % v.name, l)]
            if len(re.findall(r"\b%s\b" % v.name, "\n".join(out))) == 1:  # read by nothing: at once, the block may end early
                out.insert(at[0] + 1, "  " * ind + see(v))
            elif done:
                out.append("  " * ind + see(v))
        del self.env[mark:]
        return out, done

    def jump(self):
        """a jump that is allowed here, or None"""
        js = []
        if self.ret is not None:
            js.append("return")
        for l, loop in self.labels:
            js += ["break " + l] + (["continue " + l] if loop else [])
        if self.loop:
            js += ["break", "continue"]
        js.append("throw")
        j = self.ch(js)
        self.f("jump-" + j.split()[0] + ("-label" if " " in j else ""))
        if j == "return":
            return "return;" if self.ret == "void" else "return %s;" % self.e(self.ret, 2)
        if j == "throw":
            return "throw new %s(%d);" % (self.ch(["X", "Y"]), self.k())
        return j + ";"

    def stmt(self, ind):
        """a statement: (its lines, whether what follows is reached)"""
        r, pad = self.r, "  " * ind
        self.depth += 1
        try:
            k = r.random()
            if self.depth > 3:
                k *= .52
            if k < .16:
                t = self.ch(PRIMS + ["String", "Integer", "Long", "C0"])
                v, w = self.id(), self.p(.6)
                e = self.e(t, self.r.randint(1, 3))
                self.env.append(V(v, t, w, not w))
                self.f("local-" + ("mutable" if w else "final"))
                return ["%s%s%s %s = %s;" % (pad, "" if w or self.p(.5) else "final ", t if not self.p(.1) or t == "C0" else "var", v, e if t != "var" else e)], True
            if k < .19:
                t = self.ch(NUMS + ["boolean", "String"])
                v = self.id("ar")
                es = [self.e(t, 1) for _ in range(4)]
                self.env.append(V(v, t + "[]", False, True))
                self.f("local-array")
                return ["%s%s[] %s = {%s};" % (pad, t, v, ", ".join(es))], True
            if k < .40:
                return [pad + self.effect(r.randint(1, 3))], True
            if k < .47:
                return [pad + self.show(r.randint(1, 3))], True
            if k < .52:
                self.f("guarded-jump")
                return ["%sif (%s) %s" % (pad, self.e("boolean", 2), self.jump())], True
            if k < .60:
                self.f("if")
                a, x = self.block(r.randint(1, 2), ind + 1)
                out = ["%sif (%s) {" % (pad, self.e("boolean", 3))] + a
                if self.p(.5):
                    b, y = self.block(r.randint(1, 2), ind + 1)
                    return out + [pad + "} else {"] + b + [pad + "}"], x or y
                return out + [pad + "}"], True
            if k < .72:
                return self.loop_stmt(ind)
            if k < .86:
                return self.try_stmt(ind)
            if k < .93:
                return self.switch_stmt(ind)
            if k < .96:
                self.f("labelled-block")
                l = self.id("L")
                self.labels.append((l, False))
                a, x = self.block(r.randint(1, 3), ind + 1)
                self.labels.pop()
                return ["%s%s: {" % (pad, l)] + a + [pad + "}"], x or any("break %s;" % l in q for q in a)
            if k < .98:
                self.f("synchronized")
                a, x = self.block(r.randint(1, 2), ind + 1)
                return ["%ssynchronized (Main.class) {" % pad] + a + [pad + "}"], x
            a, x = self.block(1, ind + 1)
            j = self.jump()
            return a + ([pad + j] if x else []), False
        finally:
            self.depth -= 1

    def loop_stmt(self, ind):
        r, pad = self.r, "  " * ind
        v, n = self.id("i"), r.randint(1, 5)
        lab = self.id("L") if self.p(.4) else None
        head = pad + (lab + ": " if lab else "")
        k, mark = r.random(), len(self.env)
        pre = []
        if lab:
            self.labels.append((lab, True))
        self.loop += 1
        self.env.append(V(v, "int", False, False))
        if k < .35:
            self.f("for")
            a, _ = self.block(r.randint(1, 3), ind + 1)
            out = ["%sfor (int %s = 0; %s < %d; %s++) {" % (head, v, v, n, v)] + [pad + "  tick();"] + a + [pad + "}"]
        elif k < .5:
            self.f("for-two-variables")
            w = self.id("j")
            self.env[-1] = V(w, "long", True, False)
            u = self.e("long", 2)
            self.env.append(V(v, "int", False, False))
            a, _ = self.block(r.randint(1, 3), ind + 1)
            out = ["%sfor (long %s = %s, %s_ = 0; %s_ < %d; %s_++, %s = %s) {" % (head, w, self.lit("long"), v, v, n, v, w, u),
                   "%s  tick(); int %s = (int) %s_;" % (pad, v, v)] + a + [pad + "}"]
        elif k < .7:
            self.f("while")
            a, _ = self.block(r.randint(1, 3), ind + 1)
            pre = ["%sint %s = %d;" % (pad, v, n)]
            out = ["%swhile (%s-- > 0) {" % (head, v)] + [pad + "  tick();"] + a + [pad + "}"]
        elif k < .82:
            self.f("do-while")
            a, _ = self.block(r.randint(1, 3), ind + 1)
            pre = ["%sint %s = %d;" % (pad, v, n)]
            out = ["%sdo {" % head] + [pad + "  tick();"] + a + ["%s} while (--%s > 0 %s);" % (pad, v, self.ch(["", "&& %s" % self.boolean_plain(v)]))]
            # (a body whose end is not reached and that never continues leaves the condition unreached, which Java allows)
        else:
            self.f("for-each-array")
            t = self.ch(PRIMS + ["String"])
            w = self.id("e")
            arr = self.array(t, 2)
            self.env.append(V(w, t, True, False))
            a, _ = self.block(r.randint(1, 3), ind + 1)
            pre = ["%sint %s = 0;" % (pad, v)]
            out = ["%sfor (%s %s : %s) {" % (head, t, w, arr)] + ["%s  tick(); %s++;" % (pad, v)] + a + [pad + "}"]
        self.loop -= 1
        if lab:
            self.labels.pop()
        del self.env[mark:]
        done = True
        if "do {" in out[0]:
            # do-while ends when its condition is reached or a break leaves it
            txt = "\n".join(out[1:-1])
            done = _ or "break" in txt or "continue" in txt
            if not done:
                done = False
        return pre + out, done

    def boolean_plain(self, v):
        return self.e("boolean", 1)

    def try_stmt(self, ind):
        r, pad = self.r, "  " * ind
        self.f("try")
        out, reach = [], False
        res = self.p(.2)
        if res:
            self.f("try-with-resources")
            rs = ["R %s = new R(%d, %s)" % (self.id("r"), self.k(), self.e("boolean", 1)) for _ in range(r.randint(1, 2))]
            if self.p(.15):
                rs.append("R %s = null" % self.id("r"))
            out.append("%stry (%s) {" % (pad, "; ".join(rs)))
        else:
            out.append(pad + "try {")
        a, x = self.block(r.randint(1, 3), ind + 1)
        reach = x
        out += a
        cat, fin = self.p(.75), self.p(.6)
        if not cat and not res:
            fin = True
        if cat:
            for ty in self.ch([["X"], ["Y"], ["X", "RuntimeException"], ["ArithmeticException | NullPointerException"], ["RuntimeException"], ["Throwable"],
                               ["ArrayIndexOutOfBoundsException", "Y", "RuntimeException"]]):
                v = self.id("x")
                self.f("catch")
                b, y = self.block(r.randint(0, 2), ind + 1)
                out += ["%s} catch (%s %s) {" % (pad, ty, v), "%s  p(\"%d \" + why(%s));" % (pad, self.k(), v)] + b
                reach = reach or y
        if fin:
            self.f("finally")
            b, y = self.block(r.randint(1, 2), ind + 1)
            out += [pad + "} finally {"] + b
            if not y:
                self.f("finally-abrupt")
                reach = False
        return out + [pad + "}"], reach

    def switch_stmt(self, ind):
        r, pad = self.r, "  " * ind
        kind = self.ch(["int", "char", "String", "byte", "enum", "arrow", "Integer"])
        self.f("switch-" + kind)
        if kind == "enum":
            sel, labs = "E.values()[%s & 3]" % self.e("int", 2), ["A", "B", "C", "D"]
        elif kind == "String":
            sel, labs = self.ch(["String.valueOf(%s & 3)" % self.e("int", 2), self.e("String", 2)]), ['"0"', '"1"', '"AaAa"', '"BBBB"', '"a"', '""']
        elif kind == "char":
            sel, labs = "(char) ('a' + (%s & 3))" % self.e("int", 2), ["'a'", "'b'", "'c'", "'d'"]
        elif kind == "byte":
            sel, labs = "(byte) %s" % self.e("int", 2), ["0", "1", "-1", "127", "-128"]
        elif kind == "Integer":
            sel, labs = self.e("Integer", 2), ["0", "1", "-1", "2", "128"]
        else:
            sel, labs = "%s %% 5" % self.e("int", 2), ["0", "1", "-1", "2", "4"]
        cs = r.sample(labs, r.randint(1, len(labs) - 1))
        dflt = self.p(.7)
        at = r.randint(0, len(cs)) if dflt else -1
        items = cs[:at] + ["default"] + cs[at:] if dflt else cs
        out, mark, old = ["%sswitch (%s) {" % (pad, sel)], len(self.env), self.loop
        arrow = kind == "arrow" or self.p(.3)
        reach = not dflt
        for n, c in enumerate(items):
            lab = "default" if c == "default" else "case " + c
            if arrow:
                a, x = self.block(r.randint(1, 2), ind + 2)
                out += ["%s  %s -> {" % (pad, lab)] + a + [pad + "  }"]
                reach = reach or x or any(q.strip().endswith("break;") for q in a)
            else:
                a, x = self.block(r.randint(0, 2), ind + 2)
                out += ["%s  %s: {" % (pad, lab)] + a + [pad + "  }"]
                if x and self.p(.6):
                    out.append(pad + "    break;")
                    reach = True
                elif x:
                    self.f("fallthrough")
                    reach = reach or n == len(items) - 1
                reach = reach or any(q.strip().endswith("break;") for q in a)
        del self.env[mark:]
        self.loop = old
        return out + [pad + "}"], reach

    def body(self, n, ind, ret):
        """a method's body"""
        self.ret, old = ret, (self.ret, self.labels, self.loop, self.depth)
        self.labels, self.loop, self.depth = [], 0, 0
        a, x = self.block(n, ind)
        if x and ret != "void":
            a.append("%sreturn %s;" % ("  " * ind, self.e(ret, 2)))
        self.ret, self.labels, self.loop, self.depth = old
        return a

    # ---------------------------------------------------------------------------------------------- the program
    def fun(self, i):
        t = self.ch(PRIMS + ["String", "Integer"])
        ps = [self.ch(PRIMS + ["String", "Integer", "C0"]) for _ in range(self.r.randint(0, 3))]
        ns = [self.id("a") for _ in ps]
        old, self.env = self.env, [V(n, q, True, False) for n, q in zip(ns, ps)]
        name = "f%d" % i
        out = ["  static %s %s(%s) {" % (t, name, ", ".join("%s %s" % x for x in zip(ps, ns))), "    tick();"]
        out += self.body(self.r.randint(1, 4), 2, t) + ["  }"]
        self.env = old
        self.funs.append((name, t, ps))
        self.f("function")
        return out

    def classes(self):
        """C0, C1 and C2: fields with initializers, constructors that call an overridden method, overriding and super calls"""
        out = []
        flds = [V("x", "int", True, True), V("y", "long", True, True), V("w", "byte", True, True), V("g", "double", True, True), V("n", "String", True, True)]
        for c, sup in (("C0", None), ("C1", "C0"), ("C2", "C1")):
            self.f("class")
            self.env = []
            out.append("  static class %s%s {" % (c, " extends " + sup if sup else " implements D0"))
            if not sup:
                out += ["    int x = %s;" % self.lit("int"), "    long y = t_l(%d, %s);" % (self.k(), self.lit("long")), "    byte w = %s;" % self.lit("byte"),
                        "    double g = %s;" % self.lit("double"), "    String n = %s;" % self.lit("String")]
            self.env = list(flds)
            self.sup = True
            if self.p(.5):
                self.f("instance-initializer")
                out += ["    { %s }" % self.effect(2), "    { tr(\"%s{}\"); }" % c]
            own = "int o%s = %s;" % (c, self.e("int", 2))
            out.append("    " + own)
            self.sup = False
            self.env = [V("a", "int", True, False)]
            out.append("    %s(int a) {" % c)
            self.sup = True
            out.append("      %s;" % ("super(%s)" % self.e("int", 2) if sup else "super()") if not self.p(.3) or not sup else "      this(a, %s);" % self.e("long", 1))
            self.sup = False
            self.env += flds
            out += ["      tick();", "      %s" % self.effect(2), "      see(\"\" + o%s);" % c, "      tr(\"%s\" + m(1));" % c, "    }"]
            self.env = [V("a", "int", True, False), V("b", "long", True, False)]
            out.append("    %s(int a, long b) {" % c)
            self.sup = True
            out.append("      %s;" % (self.ch(["super(%s)" % self.e("int", 2), "super(%s, %s)" % (self.e("int", 1), self.e("long", 2))]) if sup else "super()"))
            self.sup = False
            self.env += flds
            out += ["      tick();", "      %s" % self.effect(2), "    }"]
            if not sup or self.p(.75):
                self.f("override" if sup else "virtual-method")
                self.env = list(flds) + [V("a", "int", True, False), V("o" + c, "int", True, True)]
                out += ["    %sint m(int a) {" % ("@Override " if sup else ""), "      tick();"]
                if sup:
                    out.append("      a += super.m(%s);" % self.e("int", 1))
                out += self.body(self.r.randint(1, 2), 3, "int") + ["    }"]
            if not sup or self.p(.5):
                self.env = list(flds)
                out.append("    public String q() { tick(); return cut(\"%s\" + %s%s); }" % (c, "super.q() + " if sup else "", self.e(self.ch(["int", "String", "double"]), 2)))
            out.append("  }")
        self.env = []
        return out

    def frame(self):
        r = self.r
        s = self.seed
        prim = [(t, CODE[t]) for t in PRIMS + ["String"]]
        out = ["  static class X extends RuntimeException { final int k; X(int k) { super(\"x\" + k); this.k = k; } }",
               "  static class Y extends X { Y(int k) { super(-k); } }",
               "  static class Stop extends Error { }",
               "  static class R implements AutoCloseable {",
               "    final int k; final boolean z;",
               "    R(int k, boolean z) { tr(\"r\" + k); this.k = k; this.z = z; }",
               "    public void close() { tr(\"c\" + k); if (z) throw new Y(k); }",
               "  }",
               "  interface D0 { default String q() { return \"D0\"; } }",
               "  enum E { A, B, C, D }"]
        for t, c in prim:
            if t != "String":
                out.append("  interface Fi%s { %s ap(int v); }" % (c, t))
        out += ["  static int fuel = 500;", "  static int line = 0;", "  static StringBuilder trace = new StringBuilder();",
                "  static void tick() { if (--fuel < 0) throw new Stop(); }",
                "  static int seen = 0;", "  static void see(String s) { seen = seen * 31 + s.hashCode(); }",
                "  static void tr(String s) { if (trace.length() < 200) trace.append(s).append(' '); else see(s); }",
                "  static void p(String s) { if (line++ < 60) System.out.println(\"%d. \" + s); else see(s); }" % s,
                "  static String cut(String s) { return s != null && s.length() > 40 ? s.substring(0, 12) + s.hashCode() : s; }",
                "  static boolean same(Object a, Object b) { return a == b || a != null && a.equals(b); }",
                "  static int h(String s) { return s == null ? -1 : s.hashCode(); }",
                "  static String why(Throwable e) {",
                "    String c = e.getClass().getSimpleName();",
                "    for (Throwable x : e.getSuppressed()) c += \" suppressed \" + why(x);",
                "    if (e instanceof NullPointerException || e instanceof ClassCastException || e instanceof LinkageError) return c;",
                "    return c + \" \" + e.getMessage();", "  }",
                "  static C0 ob(int n, C0 v) { tr(\"o\" + n); return v; }"]
        for t, c in prim:
            out.append("  static %s s_%s = %s;" % (t, c, self.lit(t)))
            out.append("  static %s[] a_%s = {%s};" % (t, c, ", ".join(self.lit(t) for _ in range(4))))
            out.append("  static %s t_%s(int n, %s v) { tr(\"\" + n); return v; }" % (t, c, t))
            out.append("  static %s[] arr_%s(int n) { tr(\"a\" + n); return a_%s; }" % (t, c, c))
            out.append("  static %s[] nul_%s(int n) { tr(\"n\" + n); return null; }" % (t, c))
            if t != "String":
                out.append("  static %s k_%s(int n, %s v) { tr(\"k\" + n); if ((fuel & 3) == 0) throw new X(n); return v; }" % (t, c, t))
        out += ["  static int[][] mm = {{%s}, a_i, {%s}, %s};" % (", ".join(self.lit("int") for _ in range(4)), ", ".join(self.lit("int") for _ in range(4)),
                                                                  self.ch(["null", "a_i", "{1, 2, 3, 4}"])),
                "  static Integer s_I = %s;" % self.lit("int"), "  static Long s_L = %s;" % self.lit("long"), "  static Character s_C = %s;" % self.lit("char"),
                "  static Double s_D = %s;" % self.lit("double"),
                "  static C0 mk(int k, int v) {",
                "    try { return k == 0 ? new C0(v) : k == 1 ? new C1(v) : new C2(v); } catch (Throwable e) { tr(why(e)); return null; }", "  }",
                "  static C0 s_o = mk(0, %s);" % self.lit("int"), "  static C0 s_p = mk(%d, %s);" % (self.r.randint(1, 2), self.lit("int"))]
        return out

    def program(self):
        body, tests, extra = [], [], []
        import_fam = families_of(self)
        self.leaves = any(fam.__name__[2:] in LEAVES for fam in import_fam)
        n = self.ch([0, 1, 1]) if not self.fixture else 0 if self.families else 1
        funs = []
        for i in range(self.r.randint(0, 2)):
            funs += self.fun(i)
        cls = []
        for i in range(n):
            self.env = []
            tests.append(["  static void test%d() {" % i] + self.body(self.r.randint(2, 5), 2, "void") + ["  }"])
        for i, fam in enumerate(import_fam):
            self.env, self.ret, self.labels, self.loop = [], None, [], 0
            self.f("family-" + fam.__name__[2:])
            decls, stmts = fam(self)
            extra += decls
            tests.append(["  static void test%d() {" % (n + i)] + ["    " + x for x in stmts] + ["  }"])
        out = ["package p%d;" % self.seed, "", "import java.util.*;", "import java.util.function.*;", "", "@SuppressWarnings(\"all\")", "public class Main {"]
        self.env = []
        if re.search(r"\bC[012]\b|\bs_[op]\b|\bmk\(|\bob\(", "\n".join(funs + extra + sum(tests, []))):
            cls = self.classes()
        rest = cls + funs + extra + sum(tests, [])
        frame, end = used(self.frame(), "\n".join(rest) + " p( why( ")
        if self.fixture:
            return self.as_fixture(frame + cls + funs + extra + sum(tests, []), len(tests), end)
        out += frame + cls + funs + extra
        for t in tests:
            out += t
        out += ["  static void end(int n) {", "    line = 0;", "    p(\"end\" + n + \" \" + trace);", "    p(\"seen \" + seen);", "    seen = 0;"] + end + ["    trace.setLength(0);", "  }",
                "  public static void main(String[] args) {"]
        for i in range(len(tests)):
            out.append("    fuel = 1000; line = 0; try { test%d(); } catch (Throwable e) { p(\"thrown \" + why(e)); } end(%d);" % (i, i))
        return "\n".join(out + ["  }", "}", ""])


def strs(text):
    """Arrays.toString for a fixture, of the types text has"""
    ts = [t for t in PRIMS + ["String", "Object", "Integer"] if re.search(r"\b%s ?\[\]" % t, text)]
    return ["  static String str(%s[] a) { String s = \"[\"; for (int i = 0; i < a.length; i++) s += (i == 0 ? \"\" : \", \") + a[i]; return s + \"]\"; }" % t for t in ts]


def used(lines, text):
    """the frame's members that text names, and those they name; and end's lines, which print the state there is"""
    names = lambda l: set(re.findall(r"\b(?:static|interface|enum|class) (?:[\w\[\].]+ )*?(\w+)(?= =|\(| \{| extends| implements)", l)[:1])
    keep, items, i = set(), [], 0
    while i < len(lines):
        j = i + 1
        if lines[i].count("{") > lines[i].count("}"):
            while lines[j - 1] != "  }":
                j += 1
        items.append((names(lines[i]), lines[i:j]))
        i = j
    grew = True
    while grew:
        grew = False
        for n, (ns, ls) in enumerate(items):
            if n not in keep and (not ns or any(re.search(r"\b%s\b" % x, text) for x in ns) or "tick()" in ls[0] or "fuel" in ls[0] or "trace" in ls[0] or "seen" in ls[0]):
                keep.add(n)
                text += "\n" + "\n".join(ls)
                grew = True
    out = sum([ls for n, (_, ls) in enumerate(items) if n in keep], [])
    text = "\n".join(out)
    have = [c for c in "bsciltfdzILDC" if re.search(r"\bstatic \w+ s_%s =" % c, text)]
    arrs = [c for c in "bsciltfdz" if re.search(r"\bstatic \w+\[\] a_%s =" % c, text)]
    end = []
    if have:
        end.append("    p(\"\" + %s);" % " + \" \" + ".join(("(int) s_c" if c == "c" else "s_" + c) for c in have))
    if arrs:
        end.append("    p(\"\" + %s);" % " + ".join(("(int) a_c[0] + (int) a_c[3]" if c == "c" else "Arrays.toString(a_%s)" % c) for c in arrs))
    if " s_o =" in text:
        end.append("    p(s_o == null ? \"-\" : s_o.x + \" \" + s_o.y + \" \" + s_o.w + \" \" + s_o.g + \" \" + s_o.n);")
    return out, end


def as_fixture(self, members, n, end):
    name = self.fixture
    t = "\n".join(members)
    t = t.replace("  static void p(String s) { if (line++ < 60) System.out.println(\"%d. \" + s); else see(s); }" % self.seed,
                  "  static StringBuilder out = new StringBuilder();\n  static void p(String s) { if (line++ < 60) out.append(s.replace('\\n', '/')).append(\"; \"); else see(s); }")
    out = ["package j2g.fixtures;", "", "import java.util.function.*;", "",
           "/** test/core/javadiff/gen.py --fixture %s%s %d: a random program (doc/core/SPEC.md §24.29), its answers in %s.out. */"
           % (name, " --families " + ",".join(self.families) if self.families else "", self.seed, name), "@SuppressWarnings(\"all\")", "public class %s {" % name, t,
           "  static void end(int n) {", "    line = 0;", "    p(trace.toString());", "    p(\"seen \" + seen);", "    seen = 0;"] + end + ["    trace.setLength(0);", "  }"]
    for i in range(n):
        out.append("  public static String t%s() { out.setLength(0); fuel = 1000; line = 0; try { test%d(); } catch (Throwable e) { p(\"thrown \" + why(e)); } end(%d); return out.toString(); }"
                   % (chr(65 + i), i, i))
    t = "\n".join(out)
    t = re.sub(r"\bMain\b", name, t).replace("Arrays.toString(", "str(")
    return t + "\n" + "\n".join(strs(t)) + "\n}\n"


Gen.as_fixture = as_fixture
sys.path.insert(0, __file__.rsplit("/", 1)[0])
from families import FAMILIES, LEAVES  # noqa: E402


def families_of(g):
    xs = [f for f in FAMILIES if not g.families or f.__name__[2:] in g.families]
    return g.r.sample(xs, min(len(xs), g.r.randint(1, 2)))


def main(av):
    out, counts, fams, fixture, seeds = None, None, None, None, []
    while av:
        a = av.pop(0)
        if a == "--out":
            out = av.pop(0)
        elif a == "--counts":
            counts = av.pop(0)
        elif a == "--fixture":
            fixture = av.pop(0)
        elif a == "--families":
            fams = av.pop(0).split(",")
        elif "-" in a:
            lo, hi = a.split("-")
            seeds += range(int(lo), int(hi) + 1)
        else:
            seeds.append(int(a))
    if fixture:
        sys.stdout.write(Gen(seeds[0], fams, fixture).program())
        return
    import os
    total, progs = Counter(), Counter()
    for s in seeds:
        g = Gen(s, fams)
        t = g.program()
        os.makedirs("%s/p%d" % (out, s), exist_ok=True)
        with open("%s/p%d/Main.java" % (out, s), "w") as f:
            f.write(t)
        if g.leaves:  # a program that leaves a thread alive on purpose (families.LEAVES): judge.py reads the mark
            open("%s/p%d/leaves" % (out, s), "w").close()
        total += g.c
        progs += Counter(list(g.c))
    if counts:
        with open(counts, "w") as f:
            for k in sorted(total):
                f.write("%s\t%d\t%d\n" % (k, total[k], progs[k]))


if __name__ == "__main__":
    main(sys.argv[1:])
