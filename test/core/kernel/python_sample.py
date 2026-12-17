# CR11's Python sample (doc/core/SPEC.md §26, queue 710): compiled by pyi's compiler to python_sample.ir (bin/pyi ir), lowered
# to python_sample.core by arbace.kernel.python and judged by bin/core-kernel python-sample. One program touching the IR's
# control (jumps, loops, the exception table, with, generators, coroutines) and the operations the table maps.
from math import *
import functools as ft

counter = 0

def bump(n, step=1, *rest, scale=2, **kw):
    global counter
    counter += n * step * scale + len(rest) + len(kw)
    return counter

def outer(x):
    total = 0
    def inner(y):
        nonlocal total
        total += x + y
        return total
    return inner

class Point:
    """A point."""
    dims: int = 2
    def __init__(self, x, y):
        self.x, self.y = x, y
    def __repr__(self):
        return f"Point({self.x!r}, {self.y:>4})"
    def __add__(self, other):
        return Point(self.x + other.x, self.y + other.y)

def gen(n):
    for i in range(n):
        if i % 2:
            continue
        yield i
    yield from range(2)

async def agen():
    for i in range(3):
        yield i

class Ctx:
    def __enter__(self): return self
    def __exit__(self, *a): return False
    async def __aenter__(self): return self
    async def __aexit__(self, *a): return False

async def coro():
    acc = []
    async for v in agen():
        acc.append(v)
    async with Ctx() as c:
        acc.append(c is not None)
    return acc

def tries(v):
    try:
        r = 10 // v
    except ZeroDivisionError as e:
        r = -1
    except (TypeError, ValueError):
        r = -2
    else:
        r += 1
    finally:
        bump(1)
    with Ctx() as a, Ctx():
        r += 0
    while r > 100:
        r -= 7
        if r == 3:
            break
    else:
        r = r or 1
    return r

def shapes(s):
    match s:
        case Point(x=0, y=0):
            return "origin"
        case {"k": v, **rest}:
            return v
        case [a, *b] if a:
            return b
        case None | 0:
            return "none"
        case _:
            return "other"

def misc(*args):
    a, *b, c = range(5)
    d = {k: v for k, v in zip("ab", b)}
    s = {x for x in b if x is not None}
    l = [y * 2 for y in s if y not in d]
    g = sum(z for z in l)
    del d["a"]
    t = (a, c, g)[1:]
    if (n := len(t)) > 1 and not args:
        assert n, "never"
    f = lambda q, *, r=1: q ** r
    print(*t, sep=ft.reduce(lambda u, w: u + w, ["-"]), **{"end": "\n"})
    return f(n) if n else ~n

def groups():
    try:
        raise ExceptionGroup("eg", [ValueError(1), TypeError(2)])
    except* ValueError:
        pass
    except* TypeError as e:
        print(e)
    finally:
        pass

def early():
    try:
        return "try"
    finally:
        print("finally runs")

def typed[T](x: T) -> T:
    return x

def more(a, b, d):
    from os import path
    k = 1
    def h():
        nonlocal k
        del k
    p = Point(1, 2)
    del p.x
    xs = [*a, *b]
    ys = {*a, *b}
    zs = {**d, "z": 1}
    ts = (*a,)
    neg = [not v for v in xs]
    tpl = t"{k!r:>3} {path}"
    class Inner:
        m = k
        n = m
        del n
        def get(self): return k
    cells = [lambda: q for q in xs]
    return xs, ys, zs, ts, neg, tpl, h, Inner, cells

del counter
type Pair = tuple[int, int]
print(bump(1), outer(1)(2), Point(1, 2) + Point(3, 4), list(gen(5)), tries(0), shapes([1, 2]), misc(), groups(), early())
