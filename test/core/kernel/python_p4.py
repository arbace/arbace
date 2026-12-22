# CR11-P13's probe (doc/core/SPEC.md §26.9, queue 717): python_p4.ir is this program's IR with g's code object written by hand:
# its call of f, under a handler of depth 2, pops f below that depth and raises; the core's meaning hands the handler the
# piece's entry stack ("entry" and f, then the exception: g returns "entry"), pyi's loop the stack the call left (one value:
# the handler's two pops and its return run off the stack, a SystemError). bin/core-kernel python-run-sample runs it.
def f():
    raise ValueError("boom")


def g():
    return f()


try:
    print("g returned", g())
except Exception as e:
    print("g raised", type(e).__name__, e)
