"""What the printers of the statement languages share (gen.py): a block is a list of lines."""
import random

from tree import assigned


class Stm:
    def __init__(self, prog):
        self.prog, self.seed = prog, prog["seed"]
        self.r = random.Random(f"print {prog.get('style', self.seed)}")
        self.mut = assigned([prog["tops"], prog["main"]])
        self.nested = self.r.random() < 0.4
        self.top = set()
        if not self.nested:
            for s in prog["tops"]:
                self.top |= {s[1]} if s[0] in ("let", "fn") else {f[1] for f in s[1]}

    def p(self, x):
        return self.r.random() < x

    def nm(self, v):
        return f"{v}_{self.seed}" if v in self.top else v

    def ind(self, lines):
        return ["  " + x for x in lines]

    def block(self, ss):
        out = []
        for s in ss:
            out += self.stmt(s)
        return out

    def raw(self, parts):
        out = ""
        for x in parts:
            if isinstance(x, str):
                out += x
            elif x[0] == "e":
                out += self.expr(x[1])
            else:  # a block on lines of its own, at the column of the line it stands in
                col = out[out.rfind("\n") + 1:]
                col = col[:len(col) - len(col.lstrip())]
                out += ("\n" + col).join(self.nonlocals(x[1]) + self.block(x[1]) if x[0] == "nb" else self.block(x[1]) or [self.PASS])
        return out

    def nonlocals(self, b):
        return []

    def expr(self, e):
        k, a = e[0], e[2:]
        if k == "var":
            return self.nm(a[0])
        f = getattr(self, "e_" + k, None)
        if f:
            return f(e)
        return self.OP(k, [self.expr(x) if isinstance(x, tuple) else x for x in a])


def raw(*parts):
    return ("raw", list(parts))


def hole(g, t="I", d=2, vs=()):
    return ("e", g.under([(v, "I", False) if isinstance(v, str) else v for v in vs], lambda: g.expr(t, d)))


def body(g, vs=(), d=1, n=1, ret=None, loops=0, fn=False):
    """a block in an extra's own construct; fn: directly in a function of the extra's, whose nonlocal declarations stand first"""
    keep = g.loops, g.ret
    g.loops, g.ret = loops, ret
    b = g.under([(v, "I", False) for v in vs], lambda: g.block(d, n))
    g.loops, g.ret = keep
    return ("nb" if fn else "b", b)
