"""sum-1223: sum() to the last digit: CPython's compensated floats and complex numbers, and where it leaves them."""
import decimal
import fractions
import hashlib
import math
import random
import statistics

inf, nan, F = float("inf"), float("nan"), fractions.Fraction


class Float(float):
    pass


class Adds(float):
    def __radd__(self, other):
        return ("radd", other)


class Int(int):
    def __float__(self):
        return 99.0

    def __index__(self):
        return 98


class Complex(complex):
    pass


class Str(str):
    pass


rows = [
    ([0.1] * 10,), ([0.1] * 10, 0.0), ([0.1] * 10, 1), ([0.1] * 10, -1.0), (iter([0.1] * 10),), ((0.1 for _ in range(10)),),
    ([1.0, 10E100, 1.0, -10E100],), ([1.0, 10**100, 1.0, -10**100],), ([1, 1e100, 1, -1e100],), ([1e100, 1, -1e100, 1],),
    # ints, bools, their subclasses, past a machine word
    ([1, True, False, 2],), ([], False), ([True], True), ([2**63 - 1, 1],), ([2**63 - 1, 1, 0.1, 0.2, 0.3],), ([-2**63, -1],),
    ([0.1, 0.2], 2**70), ([2**64, 0.1, 0.2, 0.3],), ([Int(5), Int(6)],), ([0.5, Int(5)],), ([0.1, 0.2, True, 0.3],), ([0.1, 2**60 + 1, 0.2],),
    # a float's subclass ends the compensation
    ([0.1] * 5 + [Float(0.1)] + [0.1] * 4,), ([Float(0.1)] * 10,), ([0.1] * 10, Float(0.0)), ([0.1, Adds(0.1)],), ([1e100, 1.0, Float(-1e100), 1.0],),
    # zeros, infinities, NaN, overflow
    ([-0.0],), ([-0.0], -0.0), ([], -0.0), ([-0.0, 0.0], -0.0), ([1e-320, -1e-320],), ([inf, 1.0, inf],), ([inf, -inf],), ([1.0, inf, 1.0],), ([nan, 1.0],),
    ([1e308, 1e308],), ([1e308, 1e308, -1e308],), ([1e308, 1e308, -inf],), ([5e-324] * 3,), ([1.7e308, -1.7e308, 1e-300],),
    # complex numbers, with floats, ints and subclasses among them
    ([1.0, 10E100, 1.0, -10E100, 2j],), ([2 + 1j, 10E100j, 1j, -10E100j],), ([1j, 1, 10E100j, 1j, 1.0, -10E100j],), ([2j, 1., 10E100, 1., -10E100],),
    ([2j, 1.0, 10**100, 1.0, -10**100],), ([0.1j] * 10,), ([0.1j] * 10 + [F(1, 10)],), ([1j] + [Float(0.1)] * 10,), ([1j, True, Int(7), 0.1, 0.2],),
    ([0.1j] * 5 + [Complex(0.1j)] + [0.1j] * 4,), ([0.1] * 10, 0j), ([complex(-0.0, -0.0)], complex(-0.0, -0.0)), ([complex(inf, 1), complex(-inf, 1)],), ([1, 2j],),
    # other objects, and numbers after them
    ([F(1, 10)] * 3 + [0.1] * 7,), ([0.1] * 3 + [F(1, 10)] + [0.1] * 6,), ([decimal.Decimal("0.1")] * 10,), ([[1], [2]], []), ([(1,), (2,)], ()),
    # what is refused, and which error comes first
    (["a"],), ([], ""), ([], b""), ([], bytearray()), ([], Str("")), (5, ""), (5,), ([1.0, 10**1000],), ([1j, 10**1000],), ([1, "a"],), ([0.5, None],), ([1j, []],)]
for args in rows:
    try:
        got = sum(*args)
    except Exception as e:
        got = "%s: %s" % (type(e).__name__, e)
    print(type(got).__name__, repr(got))
print(sum([0.1] * 3, start=0.3), sum(range(10), start=0.5), sum({0.1: 1, 0.2: 2, 0.3: 3}), sum(map(math.sin, range(50))))


def fails():
    yield 0.1
    raise KeyError("in the iterator")


try:
    sum(fails())
except KeyError as e:
    print(e)

# drawn: every sum's repr, and its kin's (fsum, sumprod, hypot, dist, fmean, round)
r = random.Random(1223)
draw = [lambda: r.uniform(-1, 1), lambda: r.uniform(-1, 1) * 10.0 ** r.randint(-20, 20), lambda: r.randint(-9, 9), lambda: r.getrandbits(80) - 2**79,
        lambda: r.random() < 0.5, lambda: Float(r.random()), lambda: complex(r.gauss(0, 1), r.gauss(0, 1e9)), lambda: round(r.uniform(0, 100), 2)]
for n, kinds in enumerate([(0,), (7,), (1,), (0, 2), (1, 3), (0, 1, 2, 3, 4), (0, 5), (6,), (0, 6), (1, 2, 4, 5, 6)]):
    h = hashlib.sha256()
    for i in range(200):
        xs = [draw[r.choice(kinds)]() for _ in range(r.randint(0, 40))]
        s = sum(xs, *r.choice([(), (0.0,), (r.random(),), (3,)]))
        h.update(repr(s).encode())
        if i < 4:
            print(n, s)
    print(n, h.hexdigest()[:16])
h = {k: hashlib.sha256() for k in ("fsum", "sumprod", "hypot", "dist", "fmean", "mean", "stdev", "round")}
for i in range(300):
    xs = [draw[r.choice((0, 1, 7))]() for _ in range(r.randint(2, 20))]
    ys = [draw[r.choice((0, 1, 2, 7))]() for _ in xs]
    for k, v in dict(fsum=math.fsum(xs), sumprod=math.sumprod(xs, ys), hypot=math.hypot(*xs), dist=math.dist(xs, ys), fmean=(statistics.fmean(xs), statistics.fmean(xs, [abs(y) + 1 for y in ys])),
                     mean=statistics.mean(xs), stdev=(statistics.stdev(xs), statistics.pvariance(xs)), round=[round(x, d) for x in xs for d in (-2, 0, 1, 2, 5, 17)]).items():
        h[k].update(repr(v).encode())
print({k: v.hexdigest()[:16] for k, v in h.items()})
print([round(x, 2) for x in (2.675, 1.005, 0.125, 0.375, 2.5, -0.125, 1e22, 5e-324)], [round(x) for x in (0.5, 1.5, 2.5, -0.5, 2.5000000000000004)], round(125, -1), round(135, -1))
