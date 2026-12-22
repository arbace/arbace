# A StopIteration raised by Python code inside an iterator's step (a map's or filter's function, a source's __next__, a key
# function): who takes it for the end, and who lets it out. CPython's two ways to step an iterator: PyIter_Next (and FOR_ITER),
# which take a raised StopIteration for the end, and tp_iternext called bare, whose raised StopIteration goes on (next() shows it).
import csv
import functools
import io
import itertools as it
import math
import operator
from collections import OrderedDict


EXC = StopIteration


def stops(at):
    # at the at-th call an EXC with a value, else its argument
    n = 0

    def f(*xs):
        nonlocal n
        n += 1
        if n == at:
            raise EXC("stopped")
        return xs[0]
    return f


def m(xs=(1, 2, 3, 4), at=3):
    return map(stops(at), xs)


def row(name, f):
    try:
        print(name, repr(f()))
    except BaseException as e:
        print(name, "raised", type(e).__name__, e.args)


def loop(x):
    out = []
    for y in x:
        out.append(y)
    else:
        out.append("else")
    return out


def star(*xs):
    return xs


def unpack(n):
    if n == 2:
        a, b = m()
        return a, b
    if n == 3:
        a, b, c = m()
        return a, b, c
    a, *b = m()
    return a, b


def delegates():
    r = yield from m()
    yield ("result", r)


def generator():
    for x in m():
        yield x
    yield "after"


def pairs():
    return map(stops(3), [("a", 1), ("b", 2), ("c", 3)])


def twice(x):
    # an iterator asked twice for its next, the second after its end
    out = []
    for _ in range(5):
        try:
            out.append(next(x))
        except (StopIteration, ValueError) as e:
            out.append((type(e).__name__,) + e.args)
    return out


# those that take it for the end
for name, f in [
        ("list", lambda: list(m())), ("tuple", lambda: tuple(m())), ("set", lambda: set(m())), ("frozenset", lambda: frozenset(m())),
        ("dict", lambda: dict(pairs())), ("dict.update", lambda: (lambda d: (d.update(pairs()), d))({})),
        ("dict.fromkeys", lambda: dict.fromkeys(m())), ("OrderedDict", lambda: OrderedDict(pairs())),
        ("bytes", lambda: bytes(m())), ("bytearray", lambda: bytearray(m())),
        ("bytearray.extend", lambda: (lambda b: (b.extend(m()), b))(bytearray())),
        ("list.extend", lambda: (lambda b: (b.extend(m()), b))([])), ("list +=", lambda: operator.iadd([0], m())),
        ("list slice", lambda: (lambda b: (b.__setitem__(slice(0, 1), m()), b))([9, 9])),
        ("set.update", lambda: (lambda b: (b.update(m()), b))(set())), ("set.union", lambda: {0}.union(m())),
        ("set.issuperset", lambda: {1, 2}.issuperset(m())), ("set.intersection", lambda: {1, 4}.intersection(m())),
        ("sum", lambda: sum(m())), ("sum floats", lambda: sum(map(stops(3), [1.5, 2.5, 3.5]))), ("min", lambda: min(m())), ("max", lambda: max(m())),
        ("min none", lambda: min(m(at=1))), ("min default", lambda: min(m(at=1), default="none")),
        ("sorted", lambda: sorted(m((4, 3, 2, 1)))), ("any", lambda: any(m((0, 0, 1)))), ("all", lambda: all(m((1, 1, 0)))),
        ("join", lambda: ",".join(m("abcd"))), ("bytes.join", lambda: b",".join(m([b"a", b"b", b"c"]))),
        ("in", lambda: 4 in m()), ("operator.countOf", lambda: operator.countOf(m(), 1)), ("operator.indexOf", lambda: operator.indexOf(m(), 4)),
        ("star call", lambda: star(*m())), ("star call after", lambda: star(0, *m())), ("star list", lambda: [0, *m()]),
        ("star set", lambda: {*m()}), ("unpack 2", lambda: unpack(2)), ("unpack 3", lambda: unpack(3)), ("unpack star", lambda: unpack(1)),
        ("for", lambda: loop(m())), ("list comprehension", lambda: [x for x in m()]), ("generator expression", lambda: list(x for x in m())),
        ("generator", lambda: list(generator())), ("yield from", lambda: list(delegates())),
        ("reduce", lambda: functools.reduce(operator.add, m())), ("reduce none", lambda: functools.reduce(operator.add, m(at=1))),
        ("math.fsum", lambda: math.fsum(m())), ("math.prod", lambda: math.prod(m())), ("math.sumprod", lambda: math.sumprod(m(), [1, 2])),
        ("math.dist", lambda: math.dist(m(), [1.0, 2.0])),
        ("writelines", lambda: (lambda b: (b.writelines(m("abcd")), b.getvalue()))(io.StringIO())),
        ("BytesIO.writelines", lambda: (lambda b: (b.writelines(m([b"a", b"b", b"c"])), b.getvalue()))(io.BytesIO())),
        ("csv.reader", lambda: list(csv.reader(m(["a,b", "c,d", "e,f"])))),
        ("csv.writerow", lambda: (lambda b: (csv.writer(b).writerow(m()), b.getvalue()))(io.StringIO())),
        ("csv.writerows", lambda: (lambda b: (csv.writer(b).writerows(m([[1], [2], [3]])), b.getvalue()))(io.StringIO())),
        ("str.translate", lambda: "abc".translate({97: "x"})),
        ("sorted key", lambda: sorted([1, 2, 3], key=stops(3))), ("min key", lambda: min([1, 2, 3], key=stops(3))),
        ("list.sort key", lambda: [3, 2, 1].sort(key=stops(2)))]:
    row(name, f)

# through another iterator: what five next()s show, then what a loop over it makes; the same of a ValueError, which no one takes for
# the end but which ends some of them for good
THROUGH = [
        ("map", lambda: m()), ("map of map", lambda: map(str, m())), ("map of two", lambda: map(max, m(), [9, 9, 9])),
        ("filter", lambda: filter(stops(3), [1, 2, 3, 4])), ("filter none", lambda: filter(None, m())), ("filter source", lambda: filter(bool, m())),
        ("zip", lambda: zip(m(), "abcd")), ("zip second", lambda: zip("abcd", m())), ("zip strict", lambda: zip("abcd", m(), strict=True)),
        ("zip strict first", lambda: zip(m(), "ab", strict=True)), ("zip strict longer", lambda: zip(m(), "abcd", strict=True)),
        ("enumerate", lambda: enumerate(m())), ("reversed", lambda: reversed([1, 2])),
        ("iter sentinel", lambda: iter(lambda s=iter([1, 2]): next(s), 9)),
        ("generator expression over", lambda: (x for x in m())),
        ("accumulate", lambda: it.accumulate(m())), ("accumulate func", lambda: it.accumulate([1, 2, 3, 4], stops(2))),
        ("batched", lambda: it.batched(m(), 2)), ("batched in", lambda: it.batched(m(at=2), 2)), ("batched strict", lambda: it.batched(m(at=2), 2, strict=True)),
        ("chain", lambda: it.chain(m(), "ab")), ("chain.from_iterable", lambda: it.chain.from_iterable(m([[1], [2], [3]]))),
        ("compress", lambda: it.compress(m(), [1, 1, 1, 1])), ("compress selectors", lambda: it.compress("abcd", m())),
        ("cycle", lambda: it.cycle(m(at=2))), ("dropwhile", lambda: it.dropwhile(stops(2), [1, 2, 3])),
        ("dropwhile source", lambda: it.dropwhile(lambda x: x < 2, m())), ("filterfalse", lambda: it.filterfalse(lambda x: 0, m())),
        ("groupby", lambda: it.groupby(m())), ("groupby key", lambda: it.groupby([1, 1, 2, 3], stops(3))),
        ("islice", lambda: it.islice(m(), 1, 4)), ("pairwise", lambda: it.pairwise(m())), ("pairwise first", lambda: it.pairwise(m(at=1))),
        ("starmap", lambda: it.starmap(stops(2), [(1,), (2,), (3,)])), ("starmap source", lambda: it.starmap(max, m([(1, 2), (3, 4), (5, 6)]))),
        ("takewhile", lambda: it.takewhile(stops(2), [1, 2, 3])), ("takewhile source", lambda: it.takewhile(lambda x: 1, m())),
        ("tee", lambda: it.tee(m())[1]), ("zip_longest", lambda: it.zip_longest(m(), "abcd")), ("zip_longest second", lambda: it.zip_longest("abcd", m())),
        ("product", lambda: it.product(m(), "a")), ("permutations", lambda: it.permutations(m(), 2)), ("combinations", lambda: it.combinations(m(), 2))]


def shown(y):
    return tuple(map(shown, y)) if isinstance(y, tuple) else y if isinstance(y, (int, str, type(None))) else type(y).__name__


for EXC in (StopIteration, ValueError):
    for name, f in THROUGH:
        row(f"{EXC.__name__} next {name}", lambda: [shown(y) for y in twice(f())])
        row(f"{EXC.__name__} loop {name}", lambda: [shown(y) for y in it.islice(f(), 9)])
