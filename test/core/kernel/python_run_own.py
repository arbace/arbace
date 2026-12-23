# CR11's Python slice 2, queue 795 (doc/core/SPEC.md §31): the operations corepy runs itself (test/core/kernel/python-run-own.txt),
# each with its errors, run by the core's evaluator over pyi's machine and by pyi's loop (bin/core-kernel python-run-sample), whose
# outputs must be equal, and none of whose code objects may leave one of them to pyi's loop. Every instruction of the
# list but print-expr and exit-init-check, which no module compiled whole holds (python_run_ir.ir has them), is below.
# py-own-f-1222: where pyi itself was not CPython 3.14.10, the program checks CPython's answer (expect) and ends with status 1
# when one differs (python-run-sample requires status 0).
from __future__ import annotations

import collections.abc as abc
from collections import OrderedDict as Ordered, deque
from string import *

flag: int = 1
cpython_differs = []


def expect(what, got, want):
    """CPython 3.14.10's answer want for what, by reading its source (py-own-f-1222): a difference kept for the end"""
    if got != want:
        cpython_differs.append((what, got, want))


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


# py-own-1222: the instructions whose work pyi exports
class Seq:
    """a receiver that is no generator: its StopIteration's value is the delegation's"""

    def __init__(self, n):
        self.n = n

    def __iter__(self):
        return self

    def __next__(self):
        self.n -= 1
        if self.n < 0:
            raise StopIteration("seq done")
        return self.n


def inner(log):
    try:
        got = yield "in"
        log.append(got)
        yield got
    except KeyError as e:
        log.append(repr(e))
        yield "caught"
    finally:
        log.append("closed")
    return "inner value"


def outer(log):
    a = yield from inner(log)
    b = yield from Seq(2)
    c = yield from [7]
    return a, b, c


def chain(n):
    if n == 0:
        return (yield "deep")
    return (yield from chain(n - 1)) + 1


def end(g):
    try:
        while True:
            print("more", next(g))
    except StopIteration as e:
        return e.value


log = []
g = outer(log)
print(next(g), g.send("sent"), end(g), log)
log = []
g = outer(log)
print(next(g), g.throw(KeyError("k")))
g.close()
print(log)
g = outer(log)
next(g)
try:
    g.throw(ValueError("through"))
except ValueError as e:
    print("raised", e, e.__traceback__.tb_next is not None)
g = chain(50)
print(next(g))
try:
    g.send(1)
except StopIteration as e:
    print("chain", e.value)


class NoThrow:
    """a receiver without throw: an exception thrown in is raised at the yield-from (py-own-f-1222, the review's F2)"""

    def __iter__(self):
        return self

    def __next__(self):
        return "nt"


def thrown_end():
    r = yield from NoThrow()
    return r


g = thrown_end()
next(g)
stop = StopIteration(1)
stop.value = 99
try:
    g.throw(stop)
except StopIteration as e:
    print("thrown end", e.value)
    # CLEANUP_THROW (Python/bytecodes.c): the value is the exception's value member, not its first argument
    expect("a StopIteration thrown into a yield-from", e.value, 99)


def closing(log):
    """a generator a for loop leaves at its first item (py-own-f-1222, the mc-python review's first item)"""
    try:
        yield 1
        yield 2
    except GeneratorExit:
        log.append("GeneratorExit")
        raise
    finally:
        log.append("finally")


def take_first(log):
    for x in closing(log):
        log.append(("got", x))
        break
    log.append("after break")
    return log


def return_first(log):
    for x in closing(log):
        return x, list(log)


# CPython closes the loop's generator when break pops it (POP_TOP, its last reference) and when return pops it (POP_ITER after
# the value is made), before the next statement: its GeneratorExit and finally run there
print(take_first([]))
expect("break out of a loop over a generator", take_first([]), [("got", 1), "GeneratorExit", "finally", "after break"])
log = []
got = return_first(log)
print(got, log)
expect("return out of a loop over a generator", (got, log), ((1, []), ["GeneratorExit", "finally"]))


def spread_first(log):
    """a generator called through call-ex (f(*args)) in a for loop left by break (py-own-f-1222, the review's O1, its q5)"""
    args = ("q5",)
    for x in tagged(log, *args):
        break
    log.append("q5 after break")
    return log


def tagged(log, tag):
    try:
        yield 1
        yield 2
    finally:
        log.append((tag, "finally"))


# CPython 3.14.10 at its pin: [('q5', 'finally'), 'q5 after break']
print(spread_first([]))
expect("break out of a loop over gen(*args)", spread_first([]), [("q5", "finally"), "q5 after break"])


class SkipsStop(StopIteration):
    """__init__ not the base's: StopIteration_init never sets value (py-own-f-1222, the review's O2, its q6)"""

    def __init__(self, *a):
        pass


class SkipsExit(SystemExit):
    def __init__(self, *a):
        pass


# CPython 3.14.10 at its pin: None None (5,): BaseException_new leaves value and code NULL, read None
print("q6", SkipsStop(5).value, SkipsExit(3).code, SkipsStop(5).args)
expect("an exception's members its skipped __init__ sets", (SkipsStop(5).value, SkipsExit(3).code, SkipsStop(5).args),
       (None, None, (5,)))


def wrong():
    yield from twice()


for f in (wrong, lambda: (yield from 5)):
    try:
        next(f())
    except TypeError as e:
        print("yield from", e)


class Rec:
    __match_args__ = ("x", "y")

    def __init__(self, x, y):
        self.x, self.y = x, y


class Twice:
    __match_args__ = ("x", "x")
    x = 1


class Maps:
    """a mapping that is no dict"""

    def __init__(self, d):
        self.d = d

    def get(self, k, missing):
        return self.d.get(k, missing)

    def keys(self):
        return self.d.keys()

    def __getitem__(self, k):
        return self.d[k]

    def __len__(self):
        return len(self.d)


def register():
    from collections.abc import Mapping
    Mapping.register(Maps)


def match(x):
    match x:
        case {"a": 1, "b": b, **rest}:
            return "map", b, rest
        case {"a": _}:
            return "a"
        case Rec(1, y=[y, *_]):
            return "rec", y
        case Rec(x, y):
            return "rec2", x, y
        case int(n) | str(n):
            return "self", n
        case deque():
            return "deque"
        case (a, b):
            return "two", a, b
        case {}:
            return "empty"
    return None


register()
print([match(v) for v in ({"a": 1, "b": 2, "c": 3}, {"a": 5}, Rec(1, [4, 5]), Rec(2, 3), 6, "s", deque([1]), (1, 2), "", b"xy",
                          range(2), {}, Maps({"a": 1, "b": 9, "z": 0}), 2.5)])


class NoLen:
    """a registered mapping without __len__ (py-own-f-1222, the mc-python review's second item)"""

    def get(self, k, missing):
        return {"a": 1}.get(k, missing)

    def keys(self):
        return ["a"]

    def __getitem__(self, k):
        return {"a": 1}[k]


abc.Mapping.register(NoLen)


def no_len(x):
    out = []
    for kind in ("keys", "empty", "rest"):
        try:
            match kind, x:
                case "keys", {"a": 1}:
                    out.append("keys matched")
                case "empty", {}:
                    out.append("empty matched")
                case "rest", {**rest}:
                    out.append(("rest matched", rest))
        except TypeError as e:
            out.append((kind, str(e)))
    return out


# codegen_pattern_mapping (Python/codegen.c): a pattern with keys checks len(subject) >= their count first (GET_LEN), so a
# mapping without __len__ is the TypeError; {} and {**rest} check no length
print(no_len(NoLen()))
expect("a mapping pattern on a mapping without __len__", no_len(NoLen()),
       [("keys", "object of type 'NoLen' has no len()"), "empty matched", ("rest matched", {"a": 1})])


def bad_match(kind, x):
    if kind == 0:
        match x:
            case Rec(1, 2, 3):
                pass
    elif kind == 1:
        match x:
            case Twice(1, 1):
                pass
    elif kind == 2:
        match x:
            case Point(1):
                pass
    else:
        Key = 3
        match x:
            case Key():
                pass


for i, v in enumerate((Rec(1, 2), Twice(), Point(1, 2), 1)):
    try:
        bad_match(i, v)
    except TypeError as e:
        print("match", e)


class Ctx:
    def __init__(self, name, swallow=False):
        self.name, self.swallow = name, swallow

    def __enter__(self):
        return self.name

    def __exit__(self, t, v, tb):
        print("exit", self.name, t and t.__name__, v, tb is not None)
        return self.swallow

    async def __aenter__(self):
        return "a" + await Later2(self.name)

    async def __aexit__(self, t, v, tb):
        await Later2("exit")
        return self.__exit__(t, v, tb)


class Later2:
    def __init__(self, v):
        self.v = v

    def __await__(self):
        got = yield self.v
        return got or self.v


class NoExit:
    def __enter__(self):
        return 1


class BadEnter:
    def __aenter__(self):
        return 4

    def __aexit__(self, *a):
        return 4


with Ctx("p") as p, Ctx("q", True) as q:
    print(p, q)
    raise KeyError("in with")
for cm in (NoExit(), Ctx("r").__aenter__, 3):
    try:
        with cm:
            print("not here")
    except TypeError as e:
        print("with", e)


async def awith(cm, fail):
    async with cm as v:
        print("async with", v)
        if fail:
            raise ValueError("in async with")
    return "after"


def drive(coro):
    out = []
    while True:
        try:
            out.append(coro.send(None))
        except StopIteration as e:
            return out, e.value
        except Exception as e:
            return out, type(e).__name__, str(e), type(e.__cause__).__name__


print(drive(awith(Ctx("s"), False)), drive(awith(Ctx("t", True), True)), drive(awith(Ctx("u"), True)))
print(drive(awith(NoExit(), False)), drive(awith(BadEnter(), False)))


class Count:
    def __init__(self, n, fail=None):
        self.n, self.fail = n, fail

    def __aiter__(self):
        return self

    async def __anext__(self):
        self.n -= 1
        if self.n < 0:
            raise self.fail or StopAsyncIteration
        return await Later2(self.n)


class BadNext:
    def __aiter__(self):
        return self

    def __anext__(self):
        return 5


class BadIter:
    def __aiter__(self):
        return 5


async def total(it):
    n = 0
    async for v in it:
        n += v
    else:
        n += 100
    return n


print([drive(total(x)) for x in (Count(3), Count(2, KeyError("anext")), BadNext(), BadIter(), 6)])


async def echo():
    got = None
    while True:
        try:
            got = yield got
        except LookupError as e:
            got = "echo " + type(e).__name__


async def talk():
    e = echo()
    out = [await e.asend(None), await e.asend(3), await e.athrow(KeyError("x")), await e.asend(4)]
    await e.aclose()
    return out


print(drive(talk()))


def group(*excs):
    out = []
    try:
        try:
            raise ExceptionGroup("g", [*excs])
        except* ValueError as eg:
            out.append(len(eg.exceptions))
        except* KeyError as eg:
            raise
        except* OSError as eg:
            raise RuntimeError("new") from None
    except BaseException as e:
        out.append((type(e).__name__, [type(x).__name__ for x in e.exceptions]))
    return out


print(group(ValueError(1), ValueError(2)), group(ValueError(1), KeyError(2)), group(KeyError(2), OSError(3), TypeError(4)))
try:
    try:
        raise ValueError("bare")
    except* ValueError as eg:
        print(repr(eg), eg.__traceback__ is not None)
    try:
        raise ValueError("bare")
    except* ExceptionGroup:
        pass
except TypeError as e:
    print("except*", e)

print(abc.__name__, Ordered.__name__, digits, flag, __annotations__)
for source in ("import nowhere.at.all", "from string import nothing"):
    try:
        exec(source)
    except ImportError as e:
        print(type(e).__name__, e)
try:
    import nowhere
except ModuleNotFoundError as e:
    print(e)
try:
    from string import nothing
except ImportError as e:
    print(str(e).split(" (")[0])


def scoped(hidden):
    class Holder:
        inside = int
        seen: hidden = 1
        type A = inside
        type B = digits
        type C = hidden
        type D = missing
    out = [Holder.A.__value__, Holder.B.__value__, Holder.C.__value__, Holder.__annotations__]
    try:
        Holder.D.__value__
    except NameError as e:
        out.append(str(e))
    return out


print(scoped("free"))


def show(*args, **kw):
    return args, kw


some, named = [1, 2], {"k": 3}
print(show(*some, 0, *"ab"), show(*some, **named), show(**named, **{"m": 1}), show(*(1, 2), z=0, **named), show(**Maps({"v": 1})))
for bad_call in (lambda: show(*5), lambda: show(**named, **named), lambda: show(**5), lambda: show(**{1: 2}), lambda: [*5],
                 lambda: {**5}, lambda: {*5}, lambda: {*[[]]}):
    try:
        bad_call()
    except TypeError as e:
        print("call", e)
print([*some, *"ab"], sorted({*some, *(5, 6)}), {**named, "n": 1, **{"o": 2}})


def generic[T: int, *Ts, **P, U: (int, str) = str](x):
    return [p.__name__ for p in generic.__type_params__]


class Box[T]:
    pass


type Pair[A] = tuple[A, A]
print(generic(1), Box[int], Box.__type_params__, Pair, Pair.__value__)
try:
    assert flag == 2, "asserted"
except AssertionError as e:
    print("assert", e)
name, width = "ada", 8
t = t"hello {name!r:>{width}} and {width}{name:x}"
print(t.strings, t.values, [(i.expression, i.conversion, i.format_spec) for i in t.interpolations], t"".strings)
box = Box()
box.a = 1
del box.a
for value in (box, 5):
    try:
        del value.a
    except AttributeError as e:
        print("del", e)

# files dropped without close() (pyi-drop-1223): the runtime writes them when somebody looks, whichever side runs the program
# (what is dropped above goes first: a coroutine's "never awaited" names the place its finalizer runs at)
import gc
import os
import tempfile

gc.collect()

path = os.path.join(tempfile.gettempdir(), "python_run_own.%d" % os.getpid())


def written():
    with open(path) as f:
        return f.read()


def effect():
    open(path, "w").write("in a function")


open(path, "w").write("temporary")
expect("a dropped temporary's bytes", written(), "temporary")
effect()
expect("a dropped file's bytes after the function", written(), "in a function")
[open(path, "w").write(c) for c in "c"]
expect("a dropped file's bytes after the comprehension", os.path.getsize(path), 1)
held = open(path, "w")
held.write("held")
expect("a held file's bytes", written(), "")
held = None
expect("its bytes when it is let go", written(), "held")
os.unlink(path)

# sum() to its last digit, and where a subclass ends the compensation (sum-1223)
expect("a sum of floats", sum([0.1] * 10), 1.0)
expect("a sum of floats and complex numbers", sum([1j, 1, 10E100j, 1j, 1.0, -10E100j]), 2 + 2j)
expect("a sum with a float's subclass", sum([0.1] * 5 + [type("Own", (float,), {})(0.1)] + [0.1] * 4), 0.9999999999999999)

if cpython_differs:
    for what, got, want in cpython_differs:
        print("not CPython's answer:", what, "is", repr(got), "where CPython gives", repr(want))
    raise SystemExit(1)
