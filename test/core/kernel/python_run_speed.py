# CR11's Python slice 2 speed program (doc/core/SPEC.md §26.9, queue 717; CR11-16's factor 3): run by the core's evaluator and by
# pyi's loop (bin/core-kernel python-run-sample), interleaved, the least of 5 runs each. Calls, loops, arithmetic, the containers.


def fib(n):
    return n if n < 2 else fib(n - 1) + fib(n - 2)


def sieve(n):
    flags = [True] * (n + 1)
    flags[0] = flags[1] = False
    i = 2
    while i * i <= n:
        if flags[i]:
            for j in range(i * i, n + 1, i):
                flags[j] = False
        i += 1
    return sum(1 for f in flags if f)


def words(n):
    counts = {}
    for i in range(n):
        w = "w%d" % (i % 97)
        counts[w] = counts.get(w, 0) + 1
    return max(counts.values())


def gen_sum(n):
    def squares(k):
        for i in range(k):
            yield i * i
    total = 0
    for v in squares(n):
        total += v
    return total


class Vec:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def add(self, o):
        return Vec(self.x + o.x, self.y + o.y)


def vecs(n):
    v = Vec(0, 0)
    for i in range(n):
        v = v.add(Vec(i, -i))
    return v.x, v.y


def guarded(n):
    caught = 0
    for i in range(n):
        try:
            if i % 7 == 0:
                raise ValueError(i)
        except ValueError:
            caught += 1
    return caught


print(fib(22), sieve(200000), words(100000), gen_sum(100000), vecs(100000), guarded(100000))
