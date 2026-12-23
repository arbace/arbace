"""What the printers of the functional languages share (gen.py): statements as nested expressions.

A block is printed in a mode: None (a statement: its end the unit, a return, break or continue an escape), "fn" (the function's
value: a return in place) or ("loop", i, next) (a loop's turn in tail position: its end and a continue the next turn, a break the
unit). The escapes used are kept in self.esc, and the construct they leave catches them.
"""
import random

from tree import assigned

EXITS = ("return", "raise", "break", "continue")


def exits(b):
    return bool(b) and b[-1][0] in EXITS


class Fun:
    def __init__(self, prog):
        self.prog, self.seed = prog, prog["seed"]
        self.r = random.Random(f"print {prog.get('style', self.seed)}")
        self.mut = assigned([prog["tops"], prog["main"]])
        self.nested = self.r.random() < 0.4
        self.esc, self.loop, self.fn, self.rt = set(), [], None, None
        self.top = set()
        if not self.nested:
            for s in prog["tops"]:
                self.top |= {s[1]} if s[0] in ("let", "fn") else {f[1] for f in s[1]}

    def p(self, x):
        return self.r.random() < x

    def nm(self, v):
        return f"{v}_{self.seed}" if v in self.top else v

    def block(self, ss, mode=None):
        if not ss:
            return self.END(mode)
        s, rest = ss[0], ss[1:]
        k = s[0]
        if k == "let":
            return self.LET(s[1], s[2], self.expr(s[3]), self.block(rest, mode))
        if k == "letfn":
            return self.LETFN(s[1], s[2], self.function([(s[2], "I")], "I", s[3]), self.block(rest, mode))
        if k == "return":
            if mode == "fn":
                return self.TAIL(self.expr(s[1]))
            self.esc.add(self.fn)
            return self.ESCAPE(self.fn, self.expr(s[1]))
        if k == "raise":
            return self.RAISE(s[1], self.expr(s[2]))
        if k in ("break", "continue"):
            lp = self.loop[-1]
            if isinstance(mode, tuple) and mode[1] == lp:
                return self.UNIT if k == "break" else mode[2]
            self.esc.add(k + lp)
            return self.ESCAPE(k + lp, None)
        if k == "if":
            c, a, b = self.expr(s[1]), s[2], s[3]
            if mode is not None and (exits(a) or exits(b)):
                return self.IF(c, self.block(a if exits(a) else a + rest, mode), self.block(b if exits(b) else b + rest, mode))
            return self.SEQ(self.IF(c, self.block(a), self.block(b)), self.block(rest, mode))
        return self.SEQ(self.stmt(s), self.block(rest, mode))

    def END(self, mode):
        return mode[2] if isinstance(mode, tuple) else self.UNIT

    def TAIL(self, e):
        return e

    def function(self, ps, ret, body):
        """the body of a function, with its escape when a return leaves it from within"""
        keep = self.fn, self.rt, self.loop
        self.fn, self.loop = f"ret{len(self.esc)}_{ps[0][0] if ps else self.r.randrange(1000)}", []
        name = self.fn
        t = self.block(body, "fn")
        if name in self.esc:
            t = self.CATCH(name, ret, t)
        self.fn, self.rt, self.loop = keep
        return t

    def stmt(self, s):
        k = s[0]
        if k == "for":
            i, n, b = s[1:]
            self.loop.append(i)
            body = self.block(b, ("loop", i, self.NEXT(i))) if self.p(0.5) else None
            if body is None or "continue" + i in self.esc:  # (a continue from within a construct needs the turn's own escape)
                body = self.block(b)
                if "continue" + i in self.esc:
                    body = self.CATCH("continue" + i, None, body)
                body = self.SEQ(body, self.NEXT(i))
            self.loop.pop()
            t = self.FOR(i, n, body)
            return self.CATCH("break" + i, None, t) if "break" + i in self.esc else t
        if k == "try":
            return self.TRY(self.block(s[1]), s[2], s[3], self.block(s[4]))
        if k == "finally":
            return self.FINALLY(self.block(s[1]), self.block(s[2]))
        if k == "guard":
            return self.GUARD(self.block(s[1]))
        if k == "set":
            return self.SET(s[1], self.expr(s[3]))
        if k == "aset":
            return self.ASET(self.expr(s[1]), self.expr(s[2]), self.expr(s[3]))
        if k == "print":
            return self.PRINT(s[1][1], self.expr(s[1]))
        if k == "tick":
            return self.TICK
        if k == "raw":
            return self.raw(s[1])
        raise ValueError(k)

    def raw(self, parts):
        return "".join(x if isinstance(x, str) else self.nm(x[1]) if x[0] == "v" else self.expr(x[1]) if x[0] == "e" else
                       self.block(x[1]) for x in parts)

    def expr(self, e):
        k, a = e[0], e[2:]
        if k == "var":
            return self.VAR(a[0])
        if k == "raw":
            return self.raw(a[0])
        f = getattr(self, "e_" + k, None)
        if f:
            return f(e)
        return self.OP(k, [self.expr(x) if isinstance(x, tuple) else x for x in a])


def raw(*parts):
    """an extra's statement: text, ("e", expression), ("b", block), ("v", variable)"""
    return ("raw", list(parts))


def hole(g, t="I", d=2, vs=()):
    return ("e", g.under(list(vs), lambda: g.expr(t, d)))


def body(g, vs=(), d=1, n=1):
    keep = g.loops, g.ret
    g.loops, g.ret = 0, None
    b = g.under(list(vs), lambda: g.block(d, n))
    g.loops, g.ret = keep
    return ("b", b)
