# CR11's Python slice 2, queue 795 (doc/core/SPEC.md §31): the operations corepy runs itself (test/core/kernel/python-run-own.txt),
# each with its errors, run by the core's evaluator over pyi's machine and by pyi's loop (bin/core-kernel python-run-sample), whose
# outputs must be equal, and none of whose code objects may leave one of them to pyi's loop.


class Point:
    def __init__(self, x, y):
        self.x, self.y = x, y

    def __repr__(self):
        return f"Point({self.x!r}, {self.y!r})"

    def __format__(self, spec):
        return f"<{self.x:{spec}}|{self.y:>{spec}}>"


def fmt(name, v):
    return f"{name!r:>10}|{name!a}|{name!s}|{v:08.3f}|{v}|{v!r:^12}"


def shape(x):
    match x:
        case [_]:
            return "one"
        case [_, _, *rest]:
            return "many %d" % len(rest)
        case _:
            return "none"


def acc():
    total = 0
    while True:
        try:
            got = yield total
        except KeyError:
            total = -1
            continue
        if got is None:
            return total
        total += got


class Later:
    def __await__(self):
        v = yield "paused"
        return v * 2


async def twice():
    a = await Later()
    return a + 1


async def bad():
    return await 3


async def agen():
    yield 1
    yield 2


async def drain():
    out = []
    async for v in agen():
        out.append(v)
    return out


def run(coro, *sends):
    out = []
    try:
        out.append(coro.send(None))
        for s in sends:
            out.append(coro.send(s))
    except StopIteration as e:
        out.append(("returned", e.value))
    return out


print(fmt("caf\u00e9", 3.14159), fmt("x", -2.5))
print(f"{Point(1, 2)}", f"{Point(3, 4):3}", repr(Point("a", None)))
for spec in ("Q", "=s"):
    try:
        print(format(3.5, spec), f"{3.5:{spec}}")
    except ValueError as e:
        print("format error", e)
print([shape(v) for v in ([1], [1, 2, 3, 4], (5, 6), "ab", 7)])
head, *mid, tail = range(6)
*init, last = "xyz"
print(head, mid, tail, init, last)
for bad_value in ([1], 5):
    try:
        a, *b, c = bad_value
    except (ValueError, TypeError) as e:
        print("unpack", type(e).__name__, e)
g = acc()
next(g)
print(g.send(3), g.send(4), g.throw(KeyError("k")), g.send(10))
try:
    g.send(None)
except StopIteration as e:
    print("returned", e.value)
print(sum(x * x for x in range(100)), list(zip(*(iter("ab"), iter("cd")))))
print(run(twice(), 20))
try:
    bad().send(None)
except TypeError as e:
    print("await", e)
print(run(drain()))
