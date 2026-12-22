# CR8 between managed worlds (doc/core/SPEC.md §36.16): the Python side of the program quartet, a module of defs run by pyi's loop
# (composed) or by corepy's evaluator from its lowered unit in quartet.core (core). Its IR is quartet.pyir. Scheme's side calls
# py_main, which runs the rows, and at the end py_finish. The names it imports from bound are its imports; the py_ functions are
# the others' imports from it (py_inc C's export). It imports built-in modules only (CR8-P18).
import _interpreters
import _thread
import atexit
import gc
import sys
from bound import (scm_show, scm_upcase, scm_scale, scm_same_list, scm_apply, scm_relay, scm_fail, scm_tally_add, scm_lend, scm_home,
                   scm_escape, scm_down, scm_call_py, scm_wrap, scm_add,
                   ml_join, ml_succ, ml_big, ml_half, ml_twice, ml_not, ml_echo, ml_twice_bytes, ml_sum, ml_sum2, ml_map, ml_each,
                   ml_adder, ml_same, ml_apply, ml_call_py, ml_div, ml_guard, ml_any, ml_box, ml_unbox, drop_box, ml_hold, ml_held,
                   drop_holder, ml_exit,
                   js_early, js_len, js_echo, js_grin, js_big, js_relay, js_fail, js_call_py, js_any,
                   c_twice, ForeignError, ForeignExit, Handle)


# a row's text through Scheme's display: one output stream for every world
def show(x):
    scm_show(x if type(x) is str else repr(x))


# f's value, or what it raised: another world's error by its world and text, Python's own by its name and text
def caught(f, *args):
    try:
        return repr(f(*args))
    except ForeignError as e:
        return "caught " + e.world + "'s: " + str(e)
    except Exception as e:
        return "raised " + type(e).__name__ + ": " + str(e)


# the others' imports from Python; a call into this module by its name while it still runs, before the name is bound and after
early = [caught(ml_call_py, 5)]


def py_square(x):
    return x * x


early.append(caught(ml_call_py, 5))


def py_inc(x):
    if x < 0:
        raise ValueError(f"negative {x}")
    return x + 1


def py_apply(f, x):
    return f(x)


def py_map(f, l):
    return [f(x) for x in l]


def py_down(n):
    return 0 if n == 0 else scm_down(n - 1) + 1


kept = None


def py_hold_tally(t):
    global kept
    kept = t
    scm_tally_add(t, 1)
    raise RuntimeError("after one")


def py_rethrow(f):
    try:
        return f(0)
    except ForeignError:
        raise


class Int(int):
    pass


class Real(float):
    pass


class Items(list):
    def __iter__(self):
        raise RuntimeError("iterated")


class Lies(list):
    size = 0

    def __len__(self):
        return self.size


class Times:
    def __init__(self, k):
        self.k = k

    def m(self, x):
        return x * self.k


class Shown:
    def __repr__(self):
        show("shown while the boundary reads an error")
        return "f"


class Told(Exception):
    def __str__(self):
        return "asked"


class Reply:
    def __await__(self):
        return (yield "a reply")


# an own handle of OCaml's tied to an object of Python's: its __del__ drops it (CR8-P14)
class Box:
    def __init__(self, n):
        self.h = ml_box(n)

    def __del__(self):
        drop_box(self.h)


async def later(x):
    return x + 1


async def fails(x):
    raise TypeError("late")


async def waits(x):
    try:
        await Reply()
    finally:
        show("the coroutine's finally")


async def fails_closed(x):
    try:
        await Reply()
    finally:
        raise ValueError("in close")


async def tells(x):
    show(f"told {x}")


def counts(x):
    yield x


def boxed():
    b = Box(4)
    show(ml_unbox(b.h))
    del b
    gc.collect()


# scm_show called by another thread of Python's, started here, under the frames below; what it raised there
def other_thread(x):
    said = []
    done = _thread.allocate_lock()
    done.acquire()

    def run():
        try:
            scm_show("shown by another thread")
        except ForeignError as e:
            said.append(str(e))
        done.release()

    _thread.start_new_thread(run, ())
    done.acquire()
    head, _, tail = said[0].partition(" (thread ")
    show("in a thread: " + head + tail[tail.index(")") + 1:])
    return x


def py_main():
    # values: copies, each side's encoding (CR8-P1 to CR8-P6)
    show((early, js_early()))
    show(ml_join(", ", ["a", "λ", ""]))
    show(scm_scale(3, [("x", 1), ("é", -2)]))
    show(ml_succ(41))
    show(ml_succ(Int(41)))
    show(ml_big())
    show(caught(js_big))
    show(caught(ml_succ, 2 ** 62))
    show(caught(ml_succ, 2 ** 63))
    show((scm_add(2 ** 63 - 1, 0), scm_add(-2 ** 63, 0)))
    show(caught(scm_add, -2 ** 63 - 1, 0))
    show(caught(scm_add, 2 ** 63 - 1, 1))
    show(caught(scm_add, -2 ** 63, -1))
    show(caught(ml_succ, True))
    show(caught(ml_succ, 1.0))
    show(caught(ml_succ, None))
    show(ml_half(3))
    show((ml_twice(1.5), ml_twice(Real(1.5))))
    show(caught(ml_twice, 3))
    show(ml_not(True))
    show(caught(ml_not, 1))
    show(scm_upcase("λx"))
    show(caught(scm_upcase, "a\ud800"))
    show(ml_echo("a\ud800b") == "a\ud800b" == js_echo("a\ud800b"))
    show(caught(ml_echo, "x\ud83d\ude00"))
    grin = js_grin()
    show(f"{len(grin)} {ord(grin):x} {js_len(grin)}")
    show(ml_twice_bytes(bytearray(b"\x01\xff")))
    show(ml_sum(Items([1, 2, 3])))
    more, less = Lies([1, 2, 3]), Lies([1, 2, 3])
    more.size = 2 ** 40
    show((ml_sum(more), ml_sum(less)))
    show(caught(ml_sum, (1, 2)))
    show(caught(ml_sum, counts(1)))
    show(caught(ml_sum, {1: 2}))
    show(caught(scm_scale, 3, [["x", 1]]))
    show(caught(scm_scale, 3, [("x",)]))
    a = [1]
    a.append(a)
    show(caught(ml_sum, a))
    b = [[1]]
    b.append(b)
    show(caught(ml_sum2, b))
    show(ml_sum2([c := [1, 2], c]))

    # functions by reference, both ways (CR8-P7)
    show(ml_map(lambda x: x * x, [1, 2, 3]))
    c = [1, 2]
    d = scm_same_list(c)
    d[0] = 9
    show((c, d, c is d))
    add5 = ml_adder(5)
    show(add5(10))
    show(ml_map(add5, [1, 2]))
    show(ml_same(py_square) is py_square)
    show(ml_map(Times(3).m, [1, 2]))
    show(ml_map(abs, [-1, 2]))
    show(caught(add5, 1, 2))
    show(caught(ml_succ, 1, 2))
    show(caught(lambda: add5(x=1)))
    show(caught(lambda: ml_succ(n=1)))
    show(caught(ml_apply, lambda: 1, 1))
    show(caught(ml_apply, 5, 1))
    show(caught(ml_each, add5, [1]))
    show(scm_apply(add5, 1))
    show((scm_call_py(4), ml_call_py(5), js_call_py(6)))

    # coroutines and generators (CR8-P11)
    show(ml_apply(later, 1))
    show(caught(ml_apply, fails, 1))
    show(caught(ml_apply, waits, 1))
    show(caught(ml_apply, fails_closed, 1))
    ml_each(tells, [1, 2])
    show(caught(ml_apply, counts, 1))

    # errors (CR8-P8)
    boom = ValueError("boom")

    def throws(x):
        raise boom
    try:
        js_relay(throws, 1)
    except ValueError as e:
        show(e is boom)
    show(ml_guard(throws, 1))

    def tells_not(x):
        raise Told("why")
    show(ml_guard(tells_not, 1))

    for e, field in [(OSError(2, "gone", "f"), "filename"), (OSError(2, "gone", "f", None, "g"), "filename2"),
                     (SyntaxError("odd"), "msg"), (UnicodeDecodeError("utf-8", b"x", 0, 1, "bad"), "reason"),
                     (UnicodeEncodeError("utf-8", "x", 0, 1, "bad"), "encoding"), (UnicodeTranslateError("x", 0, 1, "bad"), "reason")]:
        def raises(x):
            raise e
        setattr(e, field, Shown())
        ml_guard(raises, 1)
    show(caught(scm_fail, "no luck"))
    show(caught(js_fail, "late"))
    show(caught(ml_div, 1, 0))
    show((issubclass(ForeignError, Exception), issubclass(ForeignExit, Exception)))
    show(scm_home())
    show(caught(ForeignError, "x"))
    show(caught(Handle))

    # a borrow of Scheme's held by a callback when an error passes: dead after; an own handle dropped by a __del__
    show(scm_lend())
    show(caught(scm_tally_add, kept, 5))
    boxed()

    # refusals: an escape of Scheme's through Python's frames, the depth limit through Python, another thread (CR8-P11 to CR8-P13)
    show(caught(scm_escape))
    show(caught(scm_down, 100000))
    show(scm_down(3))
    show(scm_apply(other_thread, 8))

    # C: Python calls C, which calls Python; an error under C's frames refused at the export
    show(c_twice(5))
    show(caught(c_twice, -1))


# Python's end of the program under OCaml's, JavaScript's and Python's own frames, whose catch-alls do not stop it (CR8-P9, CR8-P10)
def py_quit(x):
    try:
        sys.exit(x)
    finally:
        show("the finally of the exit's own frames")


def py_finish(n):
    try:
        ml_any(lambda x: js_any(py_quit, x), n)
    except BaseException as e:
        show(f"overruled: {type(e).__name__} {e.code}")
    return 0


# for the runtime's controls (tools/boundrun)
def py_make_cycle():
    other = None

    def mine(x):
        return 0 if x == 0 else other(x - 1)
    other = scm_wrap(mine)
    return mine


def py_make_held():
    other = None

    def mine(x):
        return other if x == 0 else ml_held(other, x - 1)
    other = ml_hold(mine)
    return mine


def py_drop_held(f):
    drop_holder(f(0))


def py_thread():
    return other_thread(1)


def py_call_py(x):
    return ml_call_py(x)


def py_adder(n):
    return ml_adder(n)


def py_exit_twice(x):
    try:
        ml_exit(x)
    except ForeignExit:
        ml_exit(x + 1)


# another world's end caught here, then a call into Python that ends well: the first call still ends as the end says
def py_exit_then_call(x):
    try:
        ml_exit(x)
    except ForeignExit:
        ml_call_py(1)
    return 0


class Said:
    text = ""

    def write(self, s):
        self.text += s


def py_exit_with(x):
    sys.stderr = said = Said()
    late.append(said)
    sys.exit(x)


def py_said():
    sys.stderr = sys.__stderr__
    return late.pop().text


def imports_bound():
    import bound


def py_sub():
    return _interpreters.exec(_interpreters.create(), imports_bound).formatted


def py_exit_via(x):
    try:
        ml_exit(x)
    except Exception:
        show("not here: an end is no Exception")
    except BaseException as e:
        show(f"overruled: {type(e).__name__}: {e}")
    finally:
        show("the finally of a frame under OCaml's exit")
    return 0


late = []


def py_at_end():
    atexit.register(lambda: late.append(caught(scm_show, "after the end")))
    return 0


# for the check's controls (arbace.kernel.bound): the counts a def takes by position
def py_default(x, y=0):
    return x + y


def py_rest(x, *more):
    return x + len(more)


def py_keyword(x, *, j=1, k):
    return x + j + k


def py_optional(x, *, k=len("abc")):
    return x + k


if sys.byteorder == "little":
    def py_either(x):
        return x
else:
    def py_either(x, y):
        return x + y


def py_makes():
    global py_made

    def py_made(x):
        return x
