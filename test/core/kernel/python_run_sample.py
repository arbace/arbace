# CR11's Python slice 2 sample (doc/core/SPEC.md §26.9, queue 717): run by the core's evaluator over pyi's machine and by pyi's
# loop (bin/core-kernel python-run-sample), whose outputs must be equal, and whose unit the controls of
# test/core/kernel/python-run-controls.txt change. Each part prints what it computes: calls, closures, classes, the exception table
# (try, except, finally, with, raise from, exception groups), generators (send, throw, close, yield from), comprehensions, match.


def safe_div(a, b):
    try:
        return a // b
    except ZeroDivisionError:
        return "div0"
    finally:
        log.append("safe_div %d %d" % (a, b))


log = []


def counter(start):
    n = start

    def step(k=1):
        nonlocal n
        n += k
        return n
    return step


class Shape:
    sides = 0

    def __init__(self, name):
        self.name = name

    def describe(self):
        return f"{self.name} with {self.sides} sides"


class Square(Shape):
    sides = 4

    def __init__(self, side):
        super().__init__("square")
        self.side = side

    @property
    def area(self):
        return self.side * self.side


class Managed:
    def __init__(self, tag):
        self.tag = tag

    def __enter__(self):
        log.append("enter " + self.tag)
        return self

    def __exit__(self, et, ev, tb):
        log.append("exit %s %s" % (self.tag, et.__name__ if et else None))
        return et is KeyError


def gen(n):
    total = 0
    for i in range(n):
        got = yield i * 10
        if got is not None:
            total += got
    return total


def relay(n):
    r = yield from gen(n)
    yield "relay done %d" % r


def guarded():
    try:
        yield 1
        yield 2
    except ValueError as e:
        yield "caught %s" % e
    finally:
        log.append("guarded closed")


def classify(x):
    match x:
        case 0:
            return "zero"
        case [a, b]:
            return "pair %r %r" % (a, b)
        case {"k": v}:
            return "map %r" % (v,)
        case Square(side=s):
            return "square %d" % s
        case str() as s if len(s) > 3:
            return "long " + s
        case _:
            return "other"


def chained(x):
    try:
        try:
            raise KeyError(x)
        except KeyError as e:
            raise ValueError("bad %s" % x) from e
    except ValueError as e:
        return "%s <- %r" % (e, e.__cause__)


def groups():
    out = []
    try:
        raise ExceptionGroup("g", [ValueError(1), TypeError(2), KeyError(3)])
    except* ValueError as eg:
        out.append("V%d" % len(eg.exceptions))
    except* (TypeError, KeyError) as eg:
        out.append("TK%d" % len(eg.exceptions))
    return out


def loops():
    found = []
    for i in range(10):
        if i % 3 == 0:
            continue
        if i > 7:
            break
        found.append(i)
    else:
        found.append("no break")
    k = 0
    while k < 5:
        k += 2
    else:
        found.append("while %d" % k)
    return found


def unpack(*args, sep="-", **kw):
    first, *mid, last = args
    return sep.join(map(str, [first, len(mid), last])) + str(sorted(kw.items()))


print(safe_div(7, 2), safe_div(1, 0))
c = counter(10)
print(c(), c(5), c())
sq = Square(3)
print(sq.describe(), sq.area, isinstance(sq, Shape))
with Managed("a"):
    log.append("body a")
try:
    with Managed("b"):
        raise IndexError("b")
except IndexError as e:
    print("escaped", repr(e))
with Managed("c"):
    raise KeyError("swallowed")
g = gen(4)
print(next(g), g.send(5), g.send(7), next(g))
try:
    next(g)
except StopIteration as e:
    print("gen returned", e.value)
print(list(relay(3)))
h = guarded()
print(next(h), h.throw(ValueError("v")))
h.close()
print([classify(x) for x in (0, [1, 2], {"k": 9}, sq, "hello", "hi", 3.5)])
print(chained(4))
print(groups())
print(loops())
print(unpack(1, 2, 3, 4, sep="+", z=1, a=2))
print({k: v * v for k, v in zip("abc", range(3))}, {x % 4 for x in range(10)})
print(sorted(["pear", "fig", "apple"], key=lambda s: (len(s), s)), 2 ** 100, -7 // 2, 7 % -3, 1 < 2 < 3 > 2)
print(" ".join(log))
