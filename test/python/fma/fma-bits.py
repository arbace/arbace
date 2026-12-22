# Queue 675 (674-Q2 (a)): floating-point results whose last bit a fused multiply-add would change, printed in full
# (float.hex() and repr, which identify the binary64), so that a run of pyi on arm64, where Go fuses a*b + c unless the
# product is converted, shows a fused site as CPython's x86_64 build (gcc, -std=c11: no contraction) never computes it.
# Its output, CPython's (derived by fma-bits-derive.go.txt until the oracle tier records it): test/python/records/outcomes/fma/
# fma-bits.py.out; bin/pyi fma-check runs it compiled by pyi's AOT.
import ctypes
import os
import tempfile
import time

A = 1 + 2**-27


def show(label, x):
    print(label, x.hex(), repr(x))


def showc(label, z):
    show(label + ".real", z.real)
    show(label + ".imag", z.imag)


# the core's complex arithmetic (complexobject.c's _Py_c_prod, _Py_c_quot, _Py_c_pow and c_powu)
showc("mul (A+Aj)*(A+Aj)", complex(A, A) * complex(A, A))
showc("truediv (0.1+0.1j)/(0.7+0.6j)", complex(0.1, 0.1) / complex(0.7, 0.6))
showc("truediv (0.1+0.2j)/(0.7+0.6j)", complex(0.1, 0.2) / complex(0.7, 0.6))
showc("pow (A+Aj)**2", complex(A, A) ** 2)
showc("pow (0.1+0.1j)**(0.5+0.25j)", complex(0.1, 0.1) ** complex(0.5, 0.25))
showc("pow (0.1+0.1j)**(0.3+1.1j)", complex(0.1, 0.1) ** complex(0.3, 1.1))


# the same functions through the C API (ctypes.pythonapi: Py_complex by value)
class Py_complex(ctypes.Structure):
    _fields_ = [("real", ctypes.c_double), ("imag", ctypes.c_double)]


def capi(name):
    f = getattr(ctypes.pythonapi, name)
    f.restype = Py_complex
    f.argtypes = [Py_complex, Py_complex]
    return lambda a, b: f(Py_complex(a.real, a.imag), Py_complex(b.real, b.imag))


c_prod, c_quot, c_pow = capi("_Py_c_prod"), capi("_Py_c_quot"), capi("_Py_c_pow")
showc("_Py_c_prod (A+Aj)*(A+Aj)", c_prod(complex(A, A), complex(A, A)))
showc("_Py_c_quot (0.1+0.1j)/(0.7+0.6j)", c_quot(complex(0.1, 0.1), complex(0.7, 0.6)))
showc("_Py_c_quot (0.1+0.2j)/(0.7+0.6j)", c_quot(complex(0.1, 0.2), complex(0.7, 0.6)))
showc("_Py_c_pow (A+Aj)**2", c_pow(complex(A, A), complex(2, 0)))
showc("_Py_c_pow (0.1+0.1j)**(0.5+0.25j)", c_pow(complex(0.1, 0.1), complex(0.5, 0.25)))
showc("_Py_c_pow (0.1+0.1j)**(0.3+1.1j)", c_pow(complex(0.1, 0.1), complex(0.3, 1.1)))

# sec + 1e-9*nsec (posixmodule.c's fill_time and CONVERT_SEC_AND_NSEC_TO_DOUBLE): times set to the nanosecond
with tempfile.TemporaryDirectory() as d:
    p = os.path.join(d, "f")
    open(p, "w").close()
    os.utime(p, ns=(1_123_456_844, 1_123_456_852))
    st = os.stat(p)
    print("stat", st.st_atime_ns, st.st_mtime_ns)
    show("stat st_atime", st.st_atime)
    show("stat st_mtime", st.st_mtime)
# a timer's interval (build_itimerspec): its first expiry far off, so only the interval is printed
fd = os.timerfd_create(time.CLOCK_MONOTONIC)
os.timerfd_settime_ns(fd, initial=10**15, interval=1_123_456_911)
show("timerfd_gettime interval", os.timerfd_gettime(fd)[1])
os.close(fd)
