# Queue 795c (doc/core/SPEC.md §30, M1): a program ending by os._exit, as Lib/test's driver does (test/python/libtest_run.py):
# the evaluator's count of its fallbacks to pyi is logged before the process ends. (The review's probe .tmp/r795/progs/osexit.py.)
import os
import sys


def f():
    return f"{1}{2}"


print(f())
sys.stdout.flush()
os._exit(0)
