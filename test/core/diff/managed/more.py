"""The second part of what only a language has (gen.py --more; doc/core/SPEC.md §32.60): each construct a text with holes.

In a text: $x a fresh name (the same in one text), § the program's number, ⟦?a¦b¦c⟧ one of the texts, ⟦T:x y.L⟧ an expression of the type
T that may read x (an int) and y (a list) beside the program's own variables, ⟦;:x⟧ a block, ⟦;loop:x⟧ one in a loop of the text's own,
⟦;fn:x⟧ one directly in a function of the text's own (Python declares what it assigns there); Haskell's ⟦p T:x⟧ is an expression that
binds nothing (pure), ⟦a T:x⟧ an action.
"""
import re


def choose(g, s, i):
    """the choice at i made: its texts may have holes and choices of their own"""
    d, j, cut = 1, i + 2, [i + 1]
    while d:
        d += {"⟦": 1, "⟧": -1}.get(s[j], 0)
        if d == 0 or s[j] == "¦" and d == 1:
            cut.append(j)
        j += 1
    k = g.r.randrange(len(cut) - 1)
    return s[:i] + s[cut[k] + 1:cut[k + 1]] + s[j:]


def make(p, name, texts):
    def x(g):
        s = g.r.choice(texts)
        g.note(f"text:{name}.{texts.index(s)}")
        while "⟦?" in s:
            s = choose(g, s, s.index("⟦?"))
        names = {}
        s = re.sub(r"\$([a-z]+)", lambda m: names.setdefault(m[1], None) or names.__setitem__(m[1], g.new(m[1])) or names[m[1]], s)
        out = []
        for i, t in enumerate(re.split(r"⟦([^⟦⟧]*)⟧", s.replace("§", str(g.seed)))):
            if i % 2 == 0:
                out.append(t)
                continue
            k, _, vs = t.partition(":")
            vs = [(v.partition(".")[0], v.partition(".")[2] or "I", False) for v in vs.split()]
            out.append(p.FILL(g, k, vs))
        return ("raw", out)
    x.__name__ = name
    return x


def load(p):
    """the printer's MORE: a name and its texts, in order"""
    return [make(p, "m_" + n, ts if isinstance(ts, list) else [ts]) for n, ts in p.MORE.items()]
