# What a code object compiled through the core has to get right (doc/core/SPEC.md §32.20, §32.22): its handlers, its waits, its calls.
import signal, sys, traceback


class Bad(Exception):
    pass


class V:
    def __init__(self, n): self.n = n
    def __bool__(self):
        if self.n == 13: raise Bad("bool")
        return self.n > 0
    def __eq__(self, o): return V(self.n - o.n)
    def __lt__(self, o): return V(o.n - self.n)
    def add(self, a, b=0, *, c=0): return self.n + 10 * a + 100 * b + 1000 * c


log = []
def note(x):
    log.append(x)
    return x


def tried(n):                       # handlers in a loop, a value waiting under them, an exception's context
    out = []
    for i in range(n):
        try:
            if i % 3 == 0: raise Bad(i)
            if i % 3 == 1: [][i]
            out.append(i)
        except Bad as e:
            out.append(("bad", e.args))
        except IndexError as e:
            out.append(str(e))
        finally:
            out.append("f")
    return out


def finals(k):                      # a finally on each way out
    for i in range(3):
        try:
            if k == 0: return note("ret")
            if k == 1: break
            if k == 2 and i == 0: continue
            if k == 3: raise Bad("out")
        finally:
            note(("fin", k, i))
    return "end"


def nested():
    try:
        try:
            raise Bad(1)
        except Bad as e:
            raise ValueError(2) from e
    except ValueError as e:
        try: raise
        except ValueError as e2: return e2.__cause__.args, e2.__context__.args, e is e2


class M:
    def __init__(self, eat): self.eat = eat
    def __enter__(self): return note("in")
    def __exit__(self, t, v, tb): note(("out", t and t.__name__)); return self.eat


def withs():
    with M(True) as a, M(False):
        raise Bad(a)
    return "after"


def gen(n):                         # values waiting over a yield: the loop's iterator, a list's parts, a try around it
    total = 0
    for i in range(n):
        try:
            got = yield [i, (yield i * 10), total]
            total += got or 1
        except Bad as e:
            total += 100
            yield ("caught", e.args)
        finally:
            note(("g", i))
    return total


def deleg(n):
    r = yield from gen(n)
    yield ("r", r)


def drive():
    g = deleg(3)
    out = [next(g), g.send(5), g.send(7), g.throw(Bad("in")), next(g), next(g)]
    out += list(g)
    h = gen(5); next(h); h.close()
    return out


def deep(n): return 0 if n == 0 else 1 + deep(n - 1)            # past the bound of nested calls


def deeper(n, l):                   # the same with a method's pair, a loop and a tuple waiting
    for _ in (1,):
        if n: l.append((n, deeper(n - 1, l), _))
    return len(l)


def args(a, b=2, *c, d=4, **e): return a, b, c, d, sorted(e.items())


def calls():
    v = V(5)
    m = {"d": 7, "z": 8}
    return [v.add(note(1), note(2)), v.add(1, c=note(3), b=note(4)), args(note(6), *[note(7), 8, 9], **m), args(1, d=5, b=6),
            args(*(1, 2, 3)), [v.add(i, b=j) for i, j in ((1, 2), (3, 4))], f"{v.n:>4}|{v.n!r}", (lambda *p, q=1: (p, q))(1, 2, q=3)]


def tests():
    out = ["t" if V(1) else "f", "t" if not V(0) else "f", V(3) == V(3) and 1, 2 if V(1) < V(4) else 3, V(2) and V(0) or 9]
    try:
        while V(13): pass
    except Bad as e: out.append(e.args)
    return [x.n if isinstance(x, V) else x for x in out]


def where(): return sys._getframe(1).f_lineno - sys._getframe(1).f_code.co_firstlineno
def lines():
    a = where()
    b = [where(),
         where()]
    return a, b


def match(x):
    match x:
        case {"k": k, **r}: return "map", k, r
        case [a, *b, c]: return "seq", a, b, c
        case V(n=n) if n > 1: return "V", n
        case _: return "no"


def traced():                       # a tool set while the function runs, a value waiting
    seen = []
    def tr(f, e, a): seen.append((f.f_code.co_name, e)); return tr
    def on(): sys.settrace(tr); return 1
    def off(): sys.settrace(None); return 2
    def in_it(x): return x + 1
    r = [0, seen.append(on()), in_it(1), off()]
    return r, seen


def closes():
    try: yield 1
    finally: note(sys._getframe(1).f_lineno - sys._getframe(1).f_code.co_firstlineno)
def dropped():                      # a loop left closes its generator: the line its finally sees is the break's, the return's
    for v in closes():
        x = v
        break
    for v in closes():
        if x:
            return x


class Asks:
    def __bool__(self): return note(sys._getframe(1).f_lineno - sys._getframe(1).f_code.co_firstlineno) > 0
def asked(v):                       # a test's own line
    note(0)
    x = 1
    if v:
        x = 2
    while not v:
        pass
    return x


def interrupted():                  # a signal at a loop's turn that calls nothing
    def hit(s, f): raise Bad("signal")
    old = signal.signal(signal.SIGALRM, hit)
    signal.setitimer(signal.ITIMER_REAL, 0.05)
    try:
        while True: pass
    except Bad as e: return e.args
    finally: signal.signal(signal.SIGALRM, old)


events = []
def tracer(f, e, a): events.append((f.f_code.co_name, e, f.f_lineno - f.f_code.co_firstlineno)); return tracer
def watch(): sys.settrace(tracer); sys._getframe(1).f_trace = tracer; return 1
class Adds:
    def __add__(self, o): sys.settrace(tracer); sys._getframe(1).f_trace = tracer; return o
    def m(self, *a): return a
def straight():                     # a tool set by a call: the lines after it, no block between; a method's pair waiting
    r = Adds().m(0, watch())
    x = 1
    return r, x
def branch(a):                      # set inside an operator: seen at the next block
    if a + 1:
        x = 2
    return x
def seen(f, *a):
    r = f(*a); sys.settrace(None)
    out = events[:]; events.clear()
    return f.__name__, r, out


async def agen(n):
    for i in range(n): yield i
async def aall():
    return [x async for x in agen(4)] + [await one(5)]
async def one(x): return x
def run(c):
    try: c.send(None)
    except StopIteration as e: return e.value


def unbound(k):
    if k: x = 1
    return x


for f, a in ((tried, (7,)), (finals, (0,)), (finals, (1,)), (finals, (2,)), (nested, ()), (withs, ()), (drive, ()), (deep, (900,)), (calls, ()), (tests, ()),
             (lines, ()), (match, ({"k": 1, "j": 2},)), (match, ([1, 2, 3, 4],)), (match, (V(4),)), (match, (3,)), (traced, ()),
             (dropped, ()), (asked, (Asks(),)), (interrupted, ()), (seen, (straight,)), (seen, (branch, Adds()))):
    print(f.__name__, f(*a), log)
    log.clear()
l = []
print(deeper(300, l), len(l), l[:2], l[-1])
print(run(aall()))
for f, a in ((finals, (3,)), (unbound, (0,)), (deep, (10 ** 6,)), (args, ())):
    try: f(*a)
    except Exception as e: print("".join(traceback.format_exception(e)[-2:])[:300], len(traceback.extract_tb(e.__traceback__)), log)
def last(d):
    try: return d["no"]
    finally: note("last")
last({})
