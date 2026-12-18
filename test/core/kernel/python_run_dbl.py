# Queue 795c (doc/core/SPEC.md §30, L1): a generator resumed onto a second yield (x = yield (yield 1)) enters its frame at a
# yield's own instruction with nothing thrown: the evaluator's own yield, no yield-value:throw. (The review's probe
# .tmp/r795/progs/dbl.py.)
def dbl():
    x = yield (yield 1)
    yield x


def nested():
    print((yield), (yield))


out = list(dbl())
g = nested()
next(g)
g.send("a")
try:
    g.send("b")
except StopIteration:
    pass
for _ in range(1000):
    for v in dbl():
        pass
print(out)
