/* Named limits of the executables against gcc 15.2 on x86-64 (doc/core/SPEC.md §12.4, op-corners-1223): each line where C's Annex F
   or gcc's code answers otherwise than ours, pinned so that a cure or a drift shows. limits.gcc: gcc's -O0 answers; limits.out: amd64's;
   limits-arm64.out: arm64's. lt, le, gt, ge: FE_INVALID of an ordered
   comparison with a quiet NaN, raised by the executables (comisd, fcmpe) as by gcc, by ci and the evaluator not; eq raises none
   anywhere. snan-eq, snan-lt: of a signaling NaN every comparison raises it, in the executables as in gcc's; in ci's none. copy: FE_INVALID of a float's copy that is a signaling NaN (gcc's movss raises none; the look for a NaN
   before a slot's double is made is a comparison, which does). The rest: the default NaN's sign, the machine's (arm64's is positive). */
#include <stdio.h>
#include <string.h>
#include <fenv.h>
#include <math.h>
static void p(const char *n, double d) { unsigned long u; memcpy(&u, &d, 8); printf("%s %016lx\n", n, u); }
#define T(n, o) { feclearexcept(FE_ALL_EXCEPT); volatile int r = x o y; printf(n " %d invalid %d\n", r, !!fetestexcept(FE_INVALID)); }
int main(void) {
  volatile double x = __builtin_nan(""), y = 1.0, z = 0.0, i = __builtin_inf();
  T("lt", <) T("le", <=) T("gt", >) T("ge", >=) T("eq", ==)
  { volatile float f, g; unsigned s = 0x7fa12345, r; memcpy((void *)&f, &s, 4); feclearexcept(FE_ALL_EXCEPT); g = f;
    int e = !!fetestexcept(FE_INVALID); memcpy(&r, (void *)&g, 4); printf("copy %08x invalid %d\n", r, e); }
  { unsigned long s = 0x7ff4000000000001; memcpy((void *)&x, &s, 8); T("snan-eq", ==) T("snan-lt", <) x = __builtin_nan(""); }
  p("0/0", z / z); p("inf-inf", i - i); p("0*inf", z * i); p("sqrt", sqrt(-y)); p("nan+1", x + y);
  return 29;
}
