# CR8 between managed worlds (doc/core/SPEC.md §36.25): the Python side of the program quintet, a module of defs run by pyi's loop
# (composed) or by corepy's evaluator from its lowered unit in quintet.core (core). Its IR is quintet.pyir. The names it imports
# from bound are its imports; the py_ functions are the others' imports from it.
from bound import hs_square, hs_turn, hs_new, hs_plus, drop_counter, hs_mix, hs_divmod, hs_counters, hs_counters_sum, hs_safe, hs_safe_sum, js_relay, scm_show


def py_call_hs(x):
    return hs_square(x) + 1


def py_relay(f, x):
    return js_relay(f, x)


def py_fail(s):
    raise ValueError(s)


def py_any(f, x):
    try:
        return f(x)
    except Exception:
        return -1


# a value of every type that crosses, given to Haskell's hs_turn and turned again (as scm_via)
def py_via(v):
    (n, b, d), (s, y), l, f = hs_turn(v)
    return (n - 1, not b, d * 2), (s + "p", y + b"\x04"), l[1:], lambda x: f(f(x))


# a resource of Python's, and Haskell's counter used by Python
class Slate:
    def __init__(self, n):
        self.n = n


def py_new(n):
    return Slate(n)


def py_plus(p, k):
    p.n += k
    return p.n


def py_free(p):
    scm_show("slate freed")
    p.n = -1


def py_count():
    c = hs_new(40)
    hs_plus(c, 2)
    r = hs_plus(c, 3)
    drop_counter(c)
    return r


def py_lent(c):
    return hs_plus(c, 5)


# the types of doc/core/SPEC.md §36.28, each through a function of Haskell's
def py_mix(v):
    w = hs_mix(v)
    w["n"] += 1
    return w


def py_div2(a, b):
    q, r = hs_divmod(a, b)
    return 10 * q + r, "p"


# Haskell's counters had in a list, lent back and dropped
def py_counters(n):
    try:
        cs = []
        for p in hs_counters(n):
            cs.append(p[0])
        s = hs_counters_sum(cs)
        for c in cs:
            drop_counter(c)
        return ("ok", s)
    except Exception as e:
        return ("err", str(e))


# the same in a record: an option, None or the handle; a result, a pair
def py_safe(n):
    v = hs_safe(n)
    s = hs_safe_sum(v)
    if v["first"] is not None:
        drop_counter(v["first"])
    if v["other"][0] == "ok":
        drop_counter(v["other"][1])
    return s
