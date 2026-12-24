"""gen.py's printer for Python 3.14."""
from stmbase import Stm, body, hole, raw
from tree import walk

PRELUDE = r'''# made by test/core/diff/managed/gen.py: %s
from functools import reduce
class E1(Exception):
  def __init__(self, v): self.v = v
class E2(Exception):
  def __init__(self, v): self.v = v
class Fuel(BaseException): pass
class VA:
  def __init__(self, x): self.x = x
class VB:
  def __init__(self, x, s): self.x = x; self.s = s
class VN:
  def __init__(self, l, r): self.l = l; self.r = r
fuel = lines = 0
nan = float("nan")
inf = float("inf")
def tick():
  global fuel
  fuel -= 1
  if fuel < 0: raise Fuel
def show(x):
  if isinstance(x, VA): return "(A " + show(x.x) + ")"
  if isinstance(x, VB): return "(B " + show(x.x) + " " + repr(x.s) + ")"
  if isinstance(x, VN): return "(N " + show(x.l) + " " + show(x.r) + ")"
  return repr(x)
def out(id, x):
  global lines
  lines += 1
  if lines < 120: print(id, show(x))
def cut_i(x): return x if -10**30 < x < 10**30 else x %% 2305843009213693951
def cut_l(l): return l[:9]
def cut_s(s): return s[:24]
def cut_v(v, n=4):
  if isinstance(v, VN): return VN(cut_v(v.l, n - 1), cut_v(v.r, n - 1)) if n else VA(0)
  return VB(v.x, v.s[:24]) if isinstance(v, VB) else v
def ftoi(x): return int(x) if -1e25 < x < 1e25 else 0
def fsqrt(x): return x ** 0.5 if x >= 0 else nan
def fold(f, i, l):
  for x in l: i = f(i, x)
  return i
def vmatch(v, a, b, n):
  if isinstance(v, VA): return a(v.x)
  if isinstance(v, VB): return b(v.x, v.s)
  return n(v.l, v.r)
def caught(e): return type(e).__name__ + (" " + repr(e.v) if isinstance(e, (E1, E2)) else "")
def program(id, f):
  global fuel, lines
  fuel = 3000; lines = 0
  try:
    f()
    print(id, "end")
  except BaseException as e: print(id, "ended", caught(e))
'''
BIN = {"add": "+", "sub": "-", "mul": "*", "quo": "//", "rem": "%", "and": "&", "or": "|", "xor": "^", "lt": "<", "le": "<=", "gt": ">", "eq": "==",
       "ne": "!=", "fless": "<", "fle": "<=", "feq": "==", "fne": "!=", "seq": "==", "and2": "and", "or2": "or", "sapp": "+", "lapp": "+",
       "fadd": "+", "fsub": "-", "fmul": "*", "fdiv": "/"}
UN = {"neg": "(-{})", "fneg": "(-{})", "not": "(not {})", "itof": "float({})", "ftoi": "ftoi({})", "itos": "str({})", "rev": "{}[::-1]", "fabs": "abs({})",
      "fsqrt": "fsqrt({})", "va": "VA({})"}


def file(texts, seeds):
    return PRELUDE % f"seeds {seeds[0]} to {seeds[-1]}" + "\n".join(texts)


def sets(b, own):
    """the names a block sets and those it declares, without its closures' (what they set is theirs)"""
    out = set()
    if isinstance(b, tuple) and b and b[0] == "letfn":
        own.add(b[1])
        return out
    if isinstance(b, tuple) and b and b[0] == "set":
        out.add(b[1])
    if isinstance(b, tuple) and b and b[0] == "nb":
        return out
    if isinstance(b, tuple) and b and b[0] == "let":
        own.add(b[1])
    if isinstance(b, (tuple, list)):
        for x in b:
            out |= sets(x, own)
    return out


class Printer(Stm):
    PASS = "pass"

    def text(self):
        p, s = self.prog, self.seed
        tops = []
        for x in p["tops"]:
            tops += self.stmt(x)
        b = self.block(p["main"])
        g = self.nonlocals(p["main"])
        if self.nested:
            return "\n".join([f"def p{s}():"] + self.ind(tops + b) + [f"program({s}, p{s})", ""])
        return "\n".join(tops + [f"def p{s}():"] + self.ind(g + b) + [f"program({s}, p{s})", ""])

    def nonlocals(self, b, ps=()):
        own = set(ps)
        ss = sorted(sets(b, own) - own)
        gl, nl = [self.nm(v) for v in ss if v in self.top], [v for v in ss if v not in self.top]
        return (["global " + ", ".join(gl)] if gl else []) + (["nonlocal " + ", ".join(nl)] if nl else [])

    def fn(self, name, ps, b):
        return [f"def {name}({', '.join(ps)}):"] + self.ind(self.nonlocals(b, ps) + (self.block(b) or ["pass"]))

    def sub(self, b):
        return self.ind(self.block(b) or ["pass"])

    def stmt(self, s):
        k = s[0]
        e = self.expr
        if k == "let":
            return [f"{self.nm(s[1])} = {e(s[3])}"]
        if k == "letfn":
            return self.fn(s[1], [s[2]], s[3])
        if k == "fn":
            return self.fn(self.nm(s[1]), [q for q, _ in s[2]], s[4])
        if k == "fns":
            return sum((self.stmt(f) for f in s[1]), [])
        if k == "return":
            return [f"return {e(s[1])}"]
        if k == "raise":
            return [f"raise {s[1]}({e(s[2])})"]
        if k in ("break", "continue"):
            return [k]
        if k == "if":
            return [f"if {e(s[1])}:"] + self.sub(s[2]) + (["else:"] + self.sub(s[3]) if s[3] else [])
        if k == "for":
            i, n, b = s[1:]
            if self.p(0.7):
                return [f"for {i} in range({n}):"] + self.ind(["tick()"]) + self.sub(b)
            return [f"{i} = -1", f"while {i} < {n - 1}:"] + self.ind([f"{i} += 1", "tick()"]) + self.sub(b)
        if k == "try":
            c = {"E1": "E1", "E2": "E2", "any": self.r.choice(["Exception", "(E1, E2, ZeroDivisionError, IndexError, OverflowError, ValueError)"])}[s[2]]
            bind = [] if s[2] == "any" else [f"{s[3]} = x{s[3]}.v"]
            tail = ["else:"] + self.ind([f"out({self.seed}, 'else')"]) if self.p(0.1) else []
            return ["try:"] + self.sub(s[1]) + [f"except {c}{f' as x{s[3]}' if bind else ''}:"] + self.ind(bind) + self.sub(s[4]) + tail
        if k == "finally":
            return ["try:"] + self.sub(s[1]) + ["finally:"] + self.sub(s[2])
        if k == "guard":
            return ["try:"] + self.sub(s[1]) + ["except BaseException as x:"] + self.ind([f"out({self.seed}, 'caught ' + caught(x))"])
        if k == "set":
            v, x = self.nm(s[1]), e(s[3])
            if s[3][0] in ("add", "sub", "mul", "sapp", "fadd", "fmul") and s[3][2] == ("var", s[2], s[1]):
                return [f"{v} {BIN[s[3][0]]}= {e(s[3][3])}"]
            return [f"{v} = {x}"]
        if k == "aset":
            return [f"{e(s[1])}[{e(s[2])}] = {e(s[3])}"]
        if k == "print":
            return [f"out({self.seed}, {e(s[1])})"]
        if k == "tick":
            return ["tick()"]
        return self.raw(s[1]).split("\n")

    def OP(self, k, a):
        if k in BIN:
            return f"({a[0]} {BIN[k]} {a[1]})"
        if k in UN:
            return UN[k].format(a[0])
        if k == "callc":
            return f"{a[0]}({a[1]})"
        if k in ("min", "max"):
            return f"{k}({a[0]}, {a[1]})"
        if k == "ifx":
            return f"({a[1]} if {a[0]} else {a[2]})"
        if k == "aget":
            return f"{a[0]}[{a[1]}]"
        if k == "mkarr":
            return f"([{a[1]}] * {a[0]})"
        if k == "cons":
            return f"[{a[0]}, *{a[1]}]" if self.p(0.5) else f"([{a[0]}] + {a[1]})"
        return f"{k.upper()}({a[0]}, {a[1]})"

    def e_int(self, e):
        return f"({e[2]})" if e[2] < 0 else str(e[2])

    def e_flt(self, e):
        return {"nan": "nan", "inf": "inf", "-inf": "(-inf)"}.get(e[2], f"({e[2]})" if e[2][0] == "-" else e[2])

    def e_bool(self, e):
        return str(e[2])

    def e_str(self, e):
        return repr(e[2])

    def e_list(self, e):
        return "[" + ", ".join(self.expr(x) for x in e[2]) + "]"

    e_arr = e_list

    def e_shl(self, e):
        return f"({self.expr(e[2])} << {e[3]})"

    def e_shr(self, e):
        return f"({self.expr(e[2])} >> {e[3]})"

    def e_len(self, e):
        return f"len({self.expr(e[2])})"

    def e_ix(self, e):
        return f"({self.expr(e[2])} % len({self.expr(e[3])}))"

    def e_cut(self, e):
        return f"cut_{e[1].lower()}({self.expr(e[2])})"

    def e_lam(self, e):
        return f"(lambda {e[2]}: {self.expr(e[3])})"

    def e_fold(self, e):
        _, _, x, a, b, i, l = e
        i, l, b = self.expr(i), self.expr(l), self.expr(b)
        return f"reduce(lambda {a}, {x}: {b}, {l}, {i})" if self.p(0.4) else f"fold(lambda {a}, {x}: {b}, {i}, {l})"

    def e_map(self, e):
        if self.p(0.6):
            return f"[{self.expr(e[3])} for {e[2]} in {self.expr(e[4])}]"
        return f"list(map(lambda {e[2]}: {self.expr(e[3])}, {self.expr(e[4])}))"

    def e_filter(self, e):
        return f"[{e[2]} for {e[2]} in {self.expr(e[4])} if {self.expr(e[3])}]"

    def e_call(self, e):
        return f"{self.nm(e[2])}({', '.join(self.expr(x) for x in e[3])})"

    def e_match(self, e):
        _, _, v, a, x, b, c, y, l, r, z = e
        return f"vmatch({self.expr(v)}, lambda {a}: {self.expr(x)}, lambda {b}, {c}: {self.expr(y)}, lambda {l}, {r}: {self.expr(z)})"

    def e_lcase(self, e):
        _, _, l, n, h, t, c = e
        l = self.expr(l)
        return f"({self.expr(n)} if not {l} else (lambda {h}, {t}: {self.expr(c)})({l}[0], {l}[1:]))"


# -- what only Python has
def x_generator(g):
    x, y = g.new("x"), g.new("y")
    q = g.r.randint(1, 5)
    return raw(f"def gen({x}):\n  ", body(g, [x], fn=True), f"\n  try:\n    for {y} in range(4):\n      got = yield ", hole(g, vs=[x, y]), f"\n      if got: out({g.seed}, ('got', got))\n      ",
               body(g, [x, y], loops=1), "\n  except E1 as e:\n    yield e.v\n  finally:\n    out(", str(g.seed), f", 'closing')\n  return {x} + 1\n"
               f"def deleg():\n  r = yield from gen(", hole(g), f")\n  out({g.seed}, r)\n  yield r\nit = {g.r.choice(['gen(5)', 'deleg()'])}\nout({g.seed}, next(it))\nout({g.seed}, it.send({q}))\n"
               f"out({g.seed}, {g.r.choice(['it.throw(E1(9))', 'list(it)', 'it.send(None)', 'it.close()', 'next(it, 77)'])})\nout({g.seed}, [z for z in it])")


def x_genexp(g):
    x, y = g.new("x"), g.new("y")
    return raw(f"out({g.seed}, sum({y} * 2 for {x} in ", hole(g, "L"), f" for {y} in (", hole(g, vs=[x]), f", {x}) if ", hole(g, "B", vs=[x, y]), f"))\nout({g.seed}, {{{x}: ", hole(g, vs=[x]), f" for {x} in ", hole(g, "L"),
               f"}})\nout({g.seed}, any(", hole(g, "B", vs=[x]), f" for {x} in ", hole(g, "L"), f"))\nout({g.seed}, [(w := {x} + 1, w * 2) for {x} in range(3)])")


def x_bigint(g):
    a, b = g.new("a"), g.new("b")
    return raw(f"{a}, {b} = ", hole(g), ", ", hole(g), f"\nout({g.seed}, ({a} ** ({b} % 7), ({a} << ({b} & 127)) >> 3, {a}.bit_length(), hex({a}), -{a} // 3, -{a} % 3, {a} % -7, ~{b}))\n"
               f"out({g.seed}, divmod({a}, {b}) if {b} else 0)\nout({g.seed}, (float({a}), {a} == float({a}), {a} < float({b}), hash({a}) == hash(float({a})), round({a}, -2), int(str({b}), 10)))\n"
               f"out({g.seed}, pow({a}, 13, 1000007))\nout({g.seed}, {a} / {b})\nout({g.seed}, f'{{{a}:>12d}}|{{{b}:x}}|{{{a}:+,}}|{{{b} / 3:.3f}}|{{{a} * 1.0:g}}')")


def x_slices(g):
    a, i, j = g.new("a"), g.new("i"), g.new("j")
    k = g.r.choice([-2, -1, 1, 2, 3])
    return raw(f"{a} = ", hole(g, "L"), f" + [1, 2, 3, 4]\n{i}, {j} = ", hole(g), " % 7 - 3, ", hole(g), f" % 9 - 3\nout({g.seed}, ({a}[{i}:{j}], {a}[::{k}], {a}[{i}::{k}], 'abcdef'[{i}:{j}:{k}], {a}[-1:{i}:-1]))\n"
               f"{a}[{i}:{j}] = ", hole(g, "L"), f"\nout({g.seed}, {a})\ndel {a}[{g.r.randint(0, 3)}::2]\n{a}.insert({i}, 5)\nout({g.seed}, ({a}, {a}.index(5), 5 in {a}, {a} * 2 > {a}, {a}.pop({i})))\nh, *t = {a}\nout({g.seed}, (h, t))")


def x_try_return(g):
    a, i = g.new("a"), g.new("i")
    return raw(f"def f({a}):\n  ", body(g, [a], fn=True), f"\n  for {i} in range(3):\n    try:\n      try:\n        if ", hole(g, "B", vs=[a, i]), f": return {a}\n        ", body(g, [a, i], ret="I", loops=1),
               f"\n      finally:\n        out({g.seed}, 'inner')\n        ", g.r.choice(["pass", f"if {i}: continue", f"if {a} > 3: return -1", f"if {i} > 1: break"]), "\n    except E1 as e:\n      ", g.r.choice(["continue", "raise E2('x') from e", "return e.v"]),
               f"\n    finally:\n      {a} += 1\n      ", g.r.choice(["pass", "pass", "return 5" if g.p(0.3) else "pass"]), f"\n  else:\n    return {a} * 2\n  return ", hole(g, vs=[a]), f"\nout({g.seed}, f(", hole(g), f"))\nout({g.seed}, f(3))")


def x_kwargs(g):
    a, b, c = g.new("a"), g.new("b"), g.new("c")
    return raw(f"def f({a}, {b}=", hole(g), f", *args, {c}=[], **kw):\n  {c}.append({a})\n  return ({a} - {b}, args, list({c}), kw)\nout({g.seed}, f(1))\nout({g.seed}, f(", hole(g), f", {c}=[0], z=", hole(g), f"))\nout({g.seed}, f(*", hole(g, "L"),
               f", **{{'y': 1, 'x': ", hole(g), f"}}))\nout({g.seed}, f({b}=4, {a}=", hole(g), f"))\nlf = lambda {a}, /, *, {b}=2: {a} * {b}\nout({g.seed}, lf(3, {b}=5) + lf(2))\nlf({a}=1)")


def x_class(g):
    a, b = g.new("a"), g.new("b")
    return raw(f"class B:\n  n = 0\n  def __init__(self, x): self._x = x; B.n += 1\n  @property\n  def x(self): return self._x\n  @x.setter\n  def x(self, {a}): self._x = ", hole(g, vs=[a]),
               f"\n  def __add__(self, o): return type(self)(self.x + (o.x if isinstance(o, B) else o))\n  def __radd__(self, o): return self + (o * 2)\n  def __eq__(self, o): return self.x == o.x\n  def __getattr__(self, k): return k + '?'\n"
               f"  def __call__(self, {a}, {b}=1): return ", hole(g, vs=[a, b]), f"\nclass D(B):\n  def __init__(self, x): super().__init__(x + 1); self.y = x\n  def __len__(self): return 3\n  def __getitem__(self, i):\n    if i > 2: raise IndexError\n    return self.x + i\n"
               f"{a} = B(", hole(g), f")\n{b} = D(", hole(g), f")\n{a}.x = 5\n{a} += 1\n{b}.x += 2\nout({g.seed}, ({a}.x, {b}.x, {b}.y, ({a} + {b}).x, (3 + {b}).x, {a} == {b}, {a} != {b}, {a}.zz, {a}(1), {b}(2, {b}=3), list({b}), bool({b}), B.n))")


def x_with(g):
    a = g.new("a")
    return raw(f"class C:\n  def __init__(self, s): self.s = s\n  def __enter__(self): out({g.seed}, 'enter'); return self.s\n  def __exit__(self, t, v, tb):\n    out({g.seed}, ('exit', t and t.__name__))\n    return self.s\nfor {a} in range(3):\n  with C({a} % 2 == 0) as c, C(False) as d:\n    ",
               body(g, [a], loops=1), f"\n    if {a} == {g.r.randint(0, 3)}: ", g.r.choice(["break", "continue", "raise E1(1)", "1 // 0"]), f"\n    out({g.seed}, c)\nout({g.seed}, {a})")


def x_match(g):
    a, b = g.new("a"), g.new("b")
    return raw(f"def f(o):\n  match o:\n    case 0 | -1: return 'zero'\n    case int({a}) if ", hole(g, "B", vs=[a]), f": return {a} + 1\n    case [{a}, {b}]: return ", hole(g, vs=[a, b]), f"\n    case [{a}, *r]: return ({a}, r)\n    case {{'k': {a}, **r}}: return ({a}, r)\n"
               f"    case VB(x={a}, s='a'): return {a}\n    case str() as s: return s + '!'\n    case _: return None\nout({g.seed}, [f(o) for o in (", hole(g), ", ", hole(g, "L"), f", [1, 2], [], {{'k': 3, 'z': 4}}, ", hole(g, "V"), ", ", hole(g, "S"), ", 1.5)])")


def x_late(g):
    a, i = g.new("a"), g.new("i")
    return raw(f"fs = []\nfor {i} in range(3):\n  {a} = ", hole(g, vs=[i]), f"\n  fs.append(lambda: {a} + {i})\n  fs.append(lambda {a}={a}: {a} - {i})\nout({g.seed}, [f() for f in fs])\ndef cnt():\n  n = 0\n  def inc(k=1):\n    nonlocal n\n    n += k\n    return n\n  return inc, lambda: n\n"
               f"inc, get = cnt()\ninc(); inc(", hole(g), f")\nout({g.seed}, get())\ndef bad():\n  out({g.seed}, zz)\n  zz = 1\ntry: bad()\nexcept UnboundLocalError as e: out({g.seed}, str(e))\ndel {a}\ntry: out({g.seed}, {a})\nexcept NameError as e: out({g.seed}, type(e).__name__)")


def x_strings(g):
    a, b = g.new("a"), g.new("b")
    return raw(f"{a}, {b} = ", hole(g, "S"), ", ", hole(g, "F"), f"\nout({g.seed}, ({a}.upper(), {a}.split('a'), 'z'.join([{a}, 'q']), {a} * 2, {a} < 'b', {a}.find('a'), '%s-%r-%d' % ({a}, {a}, 7), {a}[::-1], {a} in 'xyz'))\n"
               f"out({g.seed}, (repr({b}), {b} == {b}, {b} != {b}, [{b}] == [{b}], {b} // 2.0, {b} % 3.0, str({b} * 0.0), {b} < 1, max({b}, 0), abs({b})))\nout({g.seed}, (round({b}), int({b})))")


def x_except(g):
    a = g.new("a")
    return raw("def f(n):\n  try:\n    if n == 0: ", g.r.choice(["1 // 0", "[][1]", "raise E1(2)", "{}['k']", "int('x')", "None + 1"]), "\n    return f(n - 1)\n  except (E1, KeyError) as e:\n    raise ValueError(n) from e\n  except ZeroDivisionError:\n    raise\n  finally:\n    ",
               body(g, fn=False) if False else f"out({g.seed}, n)", f"\ntry:\n  f({g.r.randint(0, 3)})\nexcept Exception as {a}:\n  out({g.seed}, (type({a}).__name__, str({a}), type({a}.__cause__).__name__, type({a}.__context__).__name__))\n  ", body(g))


EXTRAS = [x_generator, x_genexp, x_bigint, x_slices, x_try_return, x_kwargs, x_class, x_with, x_match, x_late, x_strings, x_except]
