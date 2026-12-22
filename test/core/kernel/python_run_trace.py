# Queue 795c (doc/core/SPEC.md §31, H2): a tracing tool set while the evaluator runs the module: the module's frame is handed to
# pyi's loop, and the frames started while it is set (f's, g's) run on pyi's loop without the evaluator; the row is refused
# fallback:trace. (The review's probe .tmp/r795/progs/trace1.py.)
import sys


def f(n):
    s = 0
    for i in range(n):
        s += i
    return s


def g():
    x = yield 1
    yield x


def tr(frame, event, arg):
    return tr


print(f(10))
sys.settrace(tr)
print(f(1000), f(2000), list(g()))
sys.settrace(None)
print(f(10))
