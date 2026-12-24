"""The typed tree of a random program (gen.py), shared by the managed languages.

Types: I int, F float, B bool, S string, L immutable list of ints, A mutable array of ints, C closure int -> int, V variant
(VA int | VB int string | VN V V). An expression is (op, type, args...); a statement (op, args...); a block a list of statements.
Names are unique in a program. What bounds a run: a recursive function's first argument falls, a loop's count is small, every
recursive call and every loop's turn takes a tick of one counter (tick raises Fuel, which no handler here catches), and what a
loop may grow is cut: `cut` (an int's by a modulus where ints have no bound, a list's and a string's by a length).
"""
import collections
import random

LITS = {
    "scheme": [2**60, 2**61, 2**62, 2**63, 2**64, 2**31, 2**53],
    "ocaml": [2**62, 2**61, 2**60, 2**31, 2**53],
    "python": [2**30, 2**60, 2**62, 2**63, 2**64, 2**31, 2**53, 256],
    "js": [2**31, 2**32, 2**53, 2**30, 2**63],
    "haskell": [2**63, 2**62, 2**31, 2**32, 2**53],
}
RANGE = {"ocaml": (-2**62, 2**62 - 1), "haskell": (-2**63, 2**63 - 1)}
FLOATS = ["nan", "inf", "-inf", "-0.0", "0.0", "0.5", "-1.5", "0.1", "1e308", "5e-324", "1e21", "1e-7", "123456789012345680.0",
          "3.0", "2.5", "9007199254740993.0", "4611686018427387904.0"]
STRS = ["", "a", "xyz", "q\"uo\\te", "tab\tnl\n", "0", "Zz9"]


class Gen:
    def __init__(self, seed, lang, extras, more=False):
        self.r = random.Random(f"{lang} more {seed}" if more else f"{lang} {seed}")
        self.often = 0.7 if more else 0.4
        self.seed, self.lang, self.extras = seed, lang, extras
        self.count = collections.Counter()
        self.n = 0
        self.fns = []       # (name, params, ret, kind)
        self.env = []       # (name, type, mutable)
        self.loops = self.nocall = self.nomul = 0
        self.ret = None     # the type a return gives here, None where none may stand
        self.infin = 0
        self.depth = 0

    # -- helpers
    def new(self, p):
        self.n += 1
        return f"{p}{self.n}"

    def p(self, x):
        return self.r.random() < x

    def note(self, k):
        self.count[k] += 1

    def vars(self, t, mut=False):
        return [v for v in self.env if v[1] == t and (v[2] or not mut)]

    def int_lit(self):
        r = self.r
        if self.p(0.7):
            return r.choice([0, 1, 2, 3, 5, 7, 10, -1, -2, -3, 100, 255, -7])
        n = r.choice(LITS[self.lang]) + r.choice([-2, -1, 0, 1, 2])
        if self.p(0.4):
            n = -n
        lo, hi = RANGE.get(self.lang, (n, n))
        n = min(max(n, lo), hi)
        self.note("int:edge")
        return n

    # -- expressions
    def expr(self, t, d):
        r = self.r
        vs = self.vars(t)
        if t == "C":
            return self.closure(d, vs)
        if t == "A":
            return ("var", t, r.choice(vs)[0]) if vs else ("mkarr", t, r.randint(1, 5), self.expr("I", 0))
        if d <= 0 or self.p(0.15):
            if vs and self.p(0.75):
                return ("var", t, r.choice(vs)[0])
            return self.lit(t)
        if self.p(0.07):
            self.note("ifx")
            return ("ifx", t, self.expr("B", d - 1), self.expr(t, d - 1), self.expr(t, d - 1))
        if t != "V" and self.p(0.10):
            c = self.call(t, d)
            if c:
                return c
        if self.p(0.05) and t in "IFSL":
            return self.match(t, d)
        return getattr(self, "x" + t)(d - 1)

    def lit(self, t):
        r = self.r
        if t == "I":
            return ("int", "I", self.int_lit())
        if t == "F":
            f = r.choice(FLOATS)
            self.note("float:" + (f if f in ("nan", "-0.0", "inf", "-inf") else "plain"))
            return ("flt", "F", f)
        if t == "B":
            if self.p(0.15):
                return ("bool", "B", self.p(0.5))
            return (r.choice(["lt", "le", "eq", "ne", "gt"]), "B", self.expr("I", 0), self.expr("I", 0))
        if t == "S":
            return ("str", "S", r.choice(STRS))
        if t == "L":
            return ("list", "L", [("int", "I", self.int_lit()) for _ in range(r.randint(0, 4))])
        return ("va", "V", ("int", "I", self.int_lit()))

    def xI(self, d):
        r, e = self.r, self.expr
        k = r.randrange(24)
        if k < 8:
            op = r.choice(["add", "sub", "add", "sub", "mul"])
            a, b = e("I", d), e("I", d)
            if op == "mul" and self.nomul:
                b = ("int", "I", r.choice([2, 3, -1]))
            self.note("int:" + op)
            return (op, "I", a, b)
        if k < 11:
            op = r.choice(["quo", "rem"])
            self.note("int:" + op)
            return (op, "I", e("I", d), e("I", d) if self.p(0.5) else ("int", "I", r.choice([2, 3, -3, 7, -1, 10])))
        if k < 13:
            op = r.choice(["and", "or", "xor"])
            self.note("int:bits")
            return (op, "I", e("I", d), e("I", d))
        if k == 13:
            op = r.choice(["shl", "shr"])
            self.note("int:shift")
            return (op, "I", e("I", d), r.choice([0, 1, 2, 5, 13, 31, 32, 40, 61, 62] if not self.nomul else [1, 2]))
        if k == 14:
            return (r.choice(["min", "max"]), "I", e("I", d), e("I", d))
        if k == 15:
            t = r.choice("SLA")
            return ("len", "I", e(t, d))
        if k < 18:
            a = e("A", d)
            if self.p(0.85):
                return ("aget", "I", a, ("ix", "I", e("I", d), a) if a[0] == "var" else ("int", "I", 0))
            self.note("index:raw")
            return ("aget", "I", a, ("int", "I", r.choice([-1, 0, 3, 5, 9])))
        if k < 20:
            self.note("fold")
            x, a = self.new("x"), self.new("a")
            l, i = e("L", d), e("I", d)
            return ("fold", "I", x, a, self.under([(x, "I", False), (a, "I", False)], lambda: e("I", min(d, 2)), pure=True), i, l)
        if k == 20:
            self.note("float->int")
            return ("ftoi", "I", e("F", d))
        if k == 21:
            return ("neg", "I", e("I", d))
        self.note("closure:call")
        return ("callc", "I", self.expr("C", d), e("I", d))

    def xF(self, d):
        r, e = self.r, self.expr
        k = r.randrange(10)
        if k < 7:
            self.note("float:arith")
            return (r.choice(["fadd", "fsub", "fmul", "fdiv"]), "F", e("F", d), e("F", d))
        if k == 7:
            return ("itof", "F", e("I", d))
        return (r.choice(["fneg", "fabs", "fsqrt"]), "F", e("F", d))

    def xB(self, d):
        r, e = self.r, self.expr
        k = r.randrange(12)
        if k < 5:
            return (r.choice(["lt", "le", "eq", "ne", "gt"]), "B", e("I", d), e("I", d))
        if k < 7:
            self.note("float:compare")
            return (r.choice(["fless", "fle", "feq", "fne"]), "B", e("F", d), e("F", d))
        if k == 7:
            return ("seq", "B", e("S", d), e("S", d))
        if k == 8:
            return ("not", "B", e("B", d))
        self.note("andor")
        return (r.choice(["and2", "or2"]), "B", e("B", d), e("B", d))

    def xS(self, d):
        e = self.expr
        k = self.r.randrange(4)
        if k == 0:
            self.note("int->string")
            return ("itos", "S", e("I", d))
        return ("sapp", "S", e("S", d), e("S", d))

    def xL(self, d):
        r, e = self.r, self.expr
        k = r.randrange(8)
        if k < 2:
            return ("cons", "L", e("I", d), e("L", d))
        if k == 2:
            return ("list", "L", [e("I", d - 1) for _ in range(r.randint(1, 4))])
        if k == 3:
            return ("lapp", "L", e("L", d), e("L", d))
        if k == 4:
            return ("rev", "L", e("L", d))
        x = self.new("x")
        if k == 5:
            self.note("filter")
            return ("filter", "L", x, self.under([(x, "I", False)], lambda: e("B", min(d, 2))), e("L", d))
        self.note("map")
        return ("map", "L", x, self.under([(x, "I", False)], lambda: e("I", min(d, 2))), e("L", d))

    def xV(self, d):
        e = self.expr
        k = self.r.randrange(5)
        if k == 0:
            return ("va", "V", e("I", d))
        if k < 3:
            return ("vb", "V", e("I", d), e("S", d))
        return ("vn", "V", e("V", d), e("V", d))

    def match(self, t, d):
        self.note("match")
        a, b, c, l, r = (self.new("m") for _ in range(5))
        v = self.expr("V", d)
        return ("match", t, v, a, self.under([(a, "I", False)], lambda: self.expr(t, d - 1)),
                b, c, self.under([(b, "I", False), (c, "S", False)], lambda: self.expr(t, d - 1)),
                l, r, self.under([(l, "V", False), (r, "V", False)], lambda: self.expr(t, d - 2)))

    def under(self, vs, f, pure=False):
        """f() with vs in scope; pure: an accumulating body, whose int may not multiply"""
        n = len(self.env)
        self.env += vs
        self.nomul += pure
        try:
            return f()
        finally:
            self.nomul -= pure
            del self.env[n:]

    def call(self, t, d):
        fs = [f for f in self.fns if f[2] == t]
        if not fs or self.nocall:
            return None
        name, ps, ret, kind = self.r.choice(fs)
        self.note("call")
        args = []
        for i, (_, pt) in enumerate(ps):
            if i == 0 and kind == "rec":
                args.append(("int", "I", self.r.randint(0, 5)))
            elif i == 0 and kind == "tail":
                self.note("tailcall")
                args.append(("int", "I", self.r.choice([0, 1, 7, 60, 150] + ([] if self.lang == "python" else [3000]))))
            else:
                args.append(self.cut(self.expr(pt, d - 2)))
        return ("call", t, name, args)

    def closure(self, d, vs):
        if vs and self.p(0.7):
            return ("var", "C", self.r.choice(vs)[0])
        self.note("closure:expr")
        x = self.new("x")
        return ("lam", "C", x, self.under([(x, "I", False)], lambda: self.cut(self.expr("I", min(d, 2))), pure=False))

    def cut(self, e):
        """e, cut where what it is kept in may grow with the turns of a loop or a recursion"""
        if e[1] == "I" and self.lang in ("scheme", "python") and grows(e):
            return ("cut", "I", e)
        if e[1] in "SL" and grows(e):
            return ("cut", e[1], e)
        if e[1] == "V" and grows(e):
            return ("cut", "V", e)
        return e

    # -- statements
    def block(self, d, n=None):
        """a block of statements, its declarations in scope to its end"""
        k = len(self.env)
        out = []
        for _ in range(n or self.r.randint(1, 4)):
            s = self.stmt(d)
            out.append(s)
            if s[0] in ("return", "break", "continue", "raise"):
                break
        del self.env[k:]
        return out

    def let(self, d, t=None, mut=None):
        t = t or self.r.choice("IIIIFSLLACCVB")
        if t == "C" and self.p(0.6):
            return self.letfn(d)
        e = self.cut(self.expr(t, d)) if t != "A" or self.p(0.3) else (
            ("mkarr", "A", self.r.randint(1, 5), self.expr("I", 1)) if self.p(0.5) else
            ("arr", "A", [self.expr("I", 1) for _ in range(self.r.randint(1, 4))]))
        v = self.new("v")
        self.env.append((v, t, t != "A" and (mut if mut is not None else self.p(0.5))))
        return ("let", v, t, e)

    def letfn(self, d):
        """a closure whose body is a block: it may set what it captures"""
        self.note("closure:block")
        v, x = self.new("k"), self.new("x")
        keep = self.loops, self.ret
        self.loops, self.ret = 0, "I"
        body = self.under([(x, "I", self.p(0.3))], lambda: self.block(d - 1, self.r.randint(1, 2)) + [("return", self.cut(self.expr("I", 2)))])
        body = trim(body)
        self.loops, self.ret = keep
        self.env.append((v, "C", False))
        return ("letfn", v, x, body)

    def stmt(self, d):
        r = self.r
        k = r.randrange(100) if d > 0 else r.randrange(58)
        if k < 22:
            return self.let(min(d, 3))
        if k < 34:
            vs = [v for v in self.env if v[2]]
            if vs:
                v = r.choice(vs)
                if v[1] == "C":
                    return ("set", v[0], "C", self.lam_only(2))
                self.note("set")
                return ("set", v[0], v[1], self.cut(self.expr(v[1], min(d, 2) + 1)))
            return self.let(min(d, 3), mut=True)
        if k < 42:
            vs = self.vars("A")
            if vs:
                a = ("var", "A", r.choice(vs)[0])
                i = ("ix", "I", self.expr("I", 1), a) if self.p(0.9) else ("int", "I", r.choice([-1, 2, 5]))
                return ("aset", a, i, self.cut(self.expr("I", 2)))
            return ("print", self.expr("I", 2))
        if k < 50:
            return ("print", self.expr(r.choice("IIIFSLVB"), min(d, 2) + 1))
        if k < 53 and self.loops:
            self.note("break")
            return ("if", self.expr("B", 1), [(r.choice(["break", "continue"]),)], [])
        if k < 56 and self.ret:
            self.note("return:early")
            return ("if", self.expr("B", 1), [("return", self.cut(self.expr(self.ret, 1)))], [])
        if k < 58:
            self.note("raise")
            s = self.raise_()
            return ("if", self.expr("B", 1), [s], [])
        if k < 70:
            return ("if", self.expr("B", 2), self.block(d - 1), self.block(d - 1) if self.p(0.6) else [])
        if k < 82:
            self.note("loop")
            i = self.new("i")
            n = r.randint(1, 5)
            self.loops += 1
            b = self.under([(i, "I", False)], lambda: self.block(d - 1))
            self.loops -= 1
            return ("for", i, n, b)
        if k < 92:
            return self.try_(d)
        self.note("finally")
        if self.p(0.15):
            self.note("finally:raises")
        b = self.block(d - 1)
        keep = self.loops, self.ret
        if self.lang not in ("python", "js") or self.p(0.7):
            self.loops, self.ret = 0, None
        f = self.block(min(d - 1, 1), r.randint(1, 2))
        if self.ret and self.lang in ("python", "js") and self.p(0.3):
            self.note("finally:return")
            f = [s for s in f if s[0] not in ("raise", "break", "continue", "return")] + [("return", self.lit(self.ret))]
        self.loops, self.ret = keep
        return ("finally", b, f)

    def lam_only(self, d):
        x = self.new("x")
        return ("lam", "C", x, self.under([(x, "I", False)], lambda: self.leaf(d)))

    def leaf(self, d):
        """an expression that calls nothing: a closure set into a variable another closure calls may else call itself"""
        keep = self.env, self.fns
        self.env, self.fns = [v for v in self.env if v[1] != "C"], []
        x = self.expr("I", d)
        self.env, self.fns = keep
        return self.cut(x)

    def raise_(self):
        return ("raise", "E1", self.cut(self.expr("I", 1))) if self.p(0.6) else ("raise", "E2", self.expr("S", 1))

    def try_(self, d):
        self.note("try")
        b = self.block(d - 1)
        x = self.new("e")
        kind = self.r.choice(["E1", "E1", "E2", "any", "any"])
        self.note("catch:" + kind)
        vs = {"E1": [(x, "I", False)], "E2": [(x, "S", False)], "any": []}[kind]
        h = self.under(vs, lambda: self.block(d - 1, self.r.randint(1, 2)))
        return ("try", b, kind, x, h)

    # -- functions
    def function(self):
        r = self.r
        kind = r.choice(["plain", "plain", "rec", "rec", "tail", "leaf", "structure"])
        if kind == "tail":
            return self.tailpair()
        if kind == "structure":
            return self.overlist()
        self.note("fn:" + kind)
        name = self.new("f")
        ret = r.choice("IIIISLFB")
        ps = [(self.new("n" if i == 0 and kind == "rec" else "p"), "I" if i == 0 else r.choice("IIILSCAF"))
              for i in range(r.randint(1, 3))]
        if self.p(0.15) and kind == "plain":
            ps = []
        genv = len(self.env)
        self.env += [(p, t, t not in "AC" and not (kind == "rec" and i == 0) and self.p(0.2)) for i, (p, t) in enumerate(ps)]
        self.ret = ret
        if kind == "leaf":
            self.nocall += 1
            body = [("return", self.cut(self.expr(ret, 3)))]
            self.nocall -= 1
        elif kind == "plain":
            body = trim(self.block(2) + [("return", self.cut(self.expr(ret, 2)))])
        else:
            n = ("var", "I", ps[0][0])
            base = [("return", self.cut(self.expr(ret, 1)))]
            v = self.new("v")

            def again():
                self.note("recursion")
                return ("call", ret, name, [("sub", "I", n, ("int", "I", r.choice([1, 1, 2])))] + [self.cut(self.expr(t, 1)) for _, t in ps[1:]])
            body = [("tick",), ("if", ("le", "B", n, ("int", "I", 0)), base, [])]
            if self.p(0.4):
                body += [("let", v, ret, again())]
                self.env.append((v, ret, True))
            body += self.block(2)
            c = again()
            if self.p(0.3):
                c = again() if self.p(0.5) else c
                res = c
            elif ret == "I":
                a = self.expr("I", 1)
                res = (r.choice(["add", "sub", "xor"]), "I", c, a) if self.p(0.5) else (r.choice(["add", "sub"]), "I", a, c)
            elif ret in "SL":
                a = self.expr(ret, 1)
                res = ("sapp" if ret == "S" else "lapp", ret, c, a) if self.p(0.5) else ("sapp" if ret == "S" else "lapp", ret, a, c)
            elif ret == "F":
                res = ("fadd", "F", self.expr("F", 1), c)
            else:
                res = ("or2", "B", self.expr("B", 1), c)
            body = trim(body + [("return", self.cut(res))])
        self.ret = None
        del self.env[genv:]
        self.fns.append((name, ps, ret, kind))
        return [("fn", name, ps, ret, body)]

    def tailpair(self):
        """two functions, each calling the other (or itself) in tail position"""
        self.note("fn:tail")
        r = self.r
        f, g = self.new("f"), self.new("g")
        ts = ["I"] + [r.choice("IIIF") for _ in range(r.randint(1, 3))]
        ret = r.choice(ts[1:])
        out = []
        self.nocall += 1
        self.nomul += self.lang in ("scheme", "python")
        for me, other in ((f, g), (g, f)):
            ps = [(self.new("n" if i == 0 else "p"), t) for i, t in enumerate(ts)]
            n = ("var", "I", ps[0][0])
            dec = ("sub", "I", n, ("int", "I", 1))

            def go(to):
                return ("return", ("call", ret, to, [dec] + [self.cut(self.expr(t, 2)) for t in ts[1:]]))

            def body():
                last = r.choice([v for v in ps[1:] if v[1] == ret])[0]
                b = [("if", ("le", "B", n, ("int", "I", 0)), [("return", ("var", ret, last))], [])]
                if self.p(0.5):
                    b.append(("if", self.expr("B", 2), [go(r.choice([me, other]))], []))
                return b + [go(other)]
            keep, self.env = self.env, [v for v in self.env if v[1] not in "CA"]
            out.append(("fn", me, ps, ret, self.under([(p, t, False) for p, t in ps], body)))
            self.env = keep
        self.nocall -= 1
        self.nomul -= self.lang in ("scheme", "python")
        self.fns.append((f, ps, ret, "tail"))
        return [("fns", out)]

    def overlist(self):
        """a function by structure over a list, written with its head and tail"""
        self.note("fn:list")
        r = self.r
        f, l, a, h, t = self.new("f"), self.new("l"), self.new("p"), self.new("h"), self.new("t")
        ret = r.choice("ILI")
        vs = [(a, "I", False), (h, "I", False)]
        again = ("call", ret, f, [("var", "L", t), self.cut(self.under(vs, lambda: self.expr("I", 1)))])
        nil = self.under(vs[:1], lambda: self.expr(ret, 1))
        if ret == "L":
            e = ("cons", "L", self.under(vs, lambda: self.expr("I", 2)), again)
        else:
            x = self.under(vs, lambda: self.expr("I", 1))
            e = again if self.p(0.3) else (("add", "I", x, again) if self.p(0.5) else ("sub", "I", again, x))
        self.fns.append((f, [(l, "L"), (a, "I")], ret, "list"))
        return [("fn", f, [(l, "L"), (a, "I")], ret, [("tick",), ("return", ("lcase", ret, ("var", "L", l), nil, h, t, self.cut(e)))])]

    def program(self):
        r = self.r
        tops = []
        for _ in range(r.randint(1, 3)):
            tops.append(self.let(0, t=r.choice("IIFSL"), mut=True))
        for _ in range(r.randint(1, 4)):
            tops += self.function()
        main = []
        k = len(self.env)
        for _ in range(r.randint(3, 6)):
            if self.extras and self.p(self.often):
                e = r.choice(self.extras)
                self.note("extra:" + e.__name__)
                main.append(e(self))
            elif self.p(0.35) and self.fns:
                f = r.choice(self.fns)
                c = self.call(f[2], 3)
                main.append(("print", c) if c and f[2] in "ISLFB" else self.stmt(2))
            else:
                main.append(self.stmt(3))
        main = [s for s in main if s[0] not in ("return", "break", "continue")]
        for v, t, _ in self.env[k:][:8]:
            main.append(("print", ("callc", "I", ("var", "C", v), ("int", "I", 3)) if t == "C" else ("var", t, v)))
        for v, t, _ in self.env[:k]:
            main.append(("print", ("var", t, v)))
        main = [("guard", [s]) if s[0] not in ("let", "letfn") else s for s in main]
        return {"seed": self.seed, "tops": tops, "main": main}


def trim(b):
    """b to its first statement that leaves it"""
    for i, s in enumerate(b):
        if s[0] in ("return", "raise", "break", "continue"):
            return b[:i + 1]
    return b


def shown(prog):
    """prog with each let whose name nothing reads followed by its print, where its type prints. Draws nothing: the program is
    otherwise the same"""
    nodes = []

    def all_of(x):
        if isinstance(x, tuple):
            nodes.append(x)
        for y in x.values() if isinstance(x, dict) else x if isinstance(x, (tuple, list)) else ():
            all_of(y)

    all_of(prog)
    read = {t[2] for t in nodes if len(t) == 3 and t[0] == "var"}

    def go(x):
        if isinstance(x, dict):
            return {k: go(v) for k, v in x.items()}
        if isinstance(x, tuple):
            return tuple(go(y) for y in x)
        if not isinstance(x, list):
            return x
        out = []
        for s in x:
            out.append(go(s))
            if isinstance(s, tuple) and len(s) == 4 and s[0] == "let" and s[1] not in read and s[2] in "IFBSLV":
                out.append(("print", ("var", s[2], s[1])))
        return out

    return go(prog)


def walk(x):
    """every tuple of a tree"""
    if isinstance(x, tuple):
        yield x
    if isinstance(x, (tuple, list)):
        for y in x:
            yield from walk(y)


def grows(e):
    return any(x and x[0] in ("mul", "shl", "sapp", "lapp", "cons", "vn") for x in walk(e))


def assigned(x):
    """the names a tree sets"""
    return {y[1] for y in walk(x) if y and y[0] == "set"}
