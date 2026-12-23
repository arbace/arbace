#!/usr/bin/env python3
"""A generated Scheme program with every operand bound before its call, left to right (managed-diff record; doc/core/SPEC.md §32.60).

R6RS and R7RS leave the operands' order open and Chez takes another than si, whose order the roads are held to (MD-1): the host is
given this program, so what it prints is the definition's answer under si's order. Only the forms the generator writes are known; a
use of a macro the program itself makes, and what a quasiquote holds, stay as written.

Usage: python3 -I order_scheme.py FILE > OUT
"""
import re
import sys

sys.setrecursionlimit(100000)
TOKEN = re.compile(r"""\s+|;[^\n]*|("(?:\\.|[^"\\])*")|(#?\(|#vu8\(|\[)|([)\]])|(#'|'|`|,@|,)|(#\\(?:[a-z]+|.)|[^\s()\[\]"';]+)""", re.S)
KEEP = {"define-syntax", "import", "define-record-type", "quote", "syntax-rules", "library", "define-condition-type"}
BODY = {"begin", "if", "when", "unless", "and", "or"}
count, macros = 0, set()


def parse(s):
    """atoms are strings, a list ("L", its opening, items), a quotation ("Q", its mark, the datum)"""
    st, marks, pos = [[]], [[]], 0

    def add(x):
        while marks[-1]:
            x = ("Q", marks[-1].pop(), x)
        st[-1].append(x)

    while pos < len(s):
        m = TOKEN.match(s, pos)
        assert m, s[pos:pos + 40]
        pos = m.end()
        if m[2]:
            st.append([m[2]])
            marks.append([])
        elif m[3]:
            x = st.pop()
            marks.pop()
            add(("L", x[0], x[1:]))
        elif m[4]:
            marks[-1].append(m[4])
        elif m[1] or m[5]:
            add(m[1] or m[5])
    return st[0]


def text(x):
    if isinstance(x, str):
        return x
    if x[0] == "Q":
        return x[1] + text(x[2])
    return x[1] + " ".join(map(text, x[2])) + ("]" if x[1] == "[" else ")")


def lst(*a):
    return ("L", "(", list(a))


def fresh():
    global count
    count += 1
    return f"%t{count}"


def simple(x):
    """no order to see: a literal, a quotation, a closure (a variable is read in its turn: an operand before it may set it)"""
    if isinstance(x, str):
        return x[0] in '"#+-0123456789.'
    return x[0] == "Q" or x[1] != "(" or bool(x[2]) and x[2][0] in ("lambda", "case-lambda")


def binds(bs):
    ts = [fresh() for _ in bs[2]]
    return lst(*[lst(t, form(b[2][1])) for t, b in zip(ts, bs[2])]), lst(*[lst(b[2][0], t) for t, b in zip(ts, bs[2])])


def forms(xs):
    return [form(x) for x in xs]


def clause(c):
    return lst(*[y if y in ("else", "=>") else form(y) for y in c[2]])


def form(x):
    if isinstance(x, str) or x[0] == "Q" or x[1] != "(" or not x[2]:
        return x
    h, *a = x[2]
    if isinstance(h, str):
        if h in KEEP or h in macros:
            return x
        if h in BODY:
            return lst(h, *forms(a))
        if h in ("lambda", "define"):
            return lst(h, a[0], *forms(a[1:]))
        if h == "set!":
            return lst(h, a[0], form(a[1]))
        if h in ("let-syntax", "letrec-syntax"):
            macros.update(b[2][0] for b in a[0][2])
            return lst(h, a[0], *forms(a[1:]))
        if h == "case-lambda":
            return lst(h, *[lst(c[2][0], *forms(c[2][1:])) for c in a])
        if h in ("let*", "letrec", "letrec*", "let*-values", "let-values"):
            return lst(h, lst(*[lst(b[2][0], form(b[2][1])) for b in a[0][2]]), *forms(a[1:]))
        if h == "let":
            name = [a.pop(0)] if isinstance(a[0], str) else []
            ts, bs = binds(a[0])
            return lst("let*", ts, lst("let", *name, bs, *forms(a[1:])))
        if h == "do":
            return lst(h, lst(*[lst(b[2][0], *forms(b[2][1:])) for b in a[0][2]]), lst(*forms(a[1][2])), *forms(a[2:]))
        if h == "cond":
            return lst(h, *map(clause, a))
        if h == "case":
            return lst(h, form(a[0]), *[lst(c[2][0], *forms(c[2][1:])) for c in a[1:]])
        if h == "guard":
            return lst(h, lst(a[0][2][0], *map(clause, a[0][2][1:])), *forms(a[1:]))
    if len(a) < 2:
        return lst(form(h), *forms(a))
    bs, out = [], []
    for y in a:
        if simple(y):
            out.append(form(y))
        else:
            t = fresh()
            bs.append(lst(t, form(y)))
            out.append(t)
    return lst("let*", lst(*bs), lst(form(h), *out)) if bs else lst(form(h), *out)


if __name__ == "__main__":
    print("\n".join(text(form(x)) for x in parse(open(sys.argv[1]).read())))
