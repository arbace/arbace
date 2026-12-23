/* Named limits of the executables against gcc 15.2 on x86-64 (doc/core/SPEC.md §12.4, op-corners-1223): each line where C's Annex F
   or gcc's code answers otherwise than ours, pinned so that a cure or a drift shows. limits.gcc: gcc's -O0 answers; limits.out: amd64's;
   limits-arm64.out: arm64's. lt, le, gt, ge: FE_INVALID of an ordered comparison with a quiet NaN (gcc's comisd raises it, ucomisd
   and fcmp do not); eq raises none anywhere. The rest: the default NaN's sign, the machine's (arm64's is positive). */
#include <stdio.h>
#include <string.h>
#include <fenv.h>
#include <math.h>
static void p(const char *n, double d) { unsigned long u; memcpy(&u, &d, 8); printf("%s %016lx\n", n, u); }
#define T(n, o) { feclearexcept(FE_ALL_EXCEPT); volatile int r = x o y; printf(n " %d invalid %d\n", r, !!fetestexcept(FE_INVALID)); }
int main(void) {
  volatile double x = __builtin_nan(""), y = 1.0, z = 0.0, i = __builtin_inf();
  T("lt", <) T("le", <=) T("gt", >) T("ge", >=) T("eq", ==)
  p("0/0", z / z); p("inf-inf", i - i); p("0*inf", z * i); p("sqrt", sqrt(-y)); p("nan+1", x + y);
  return 29;
}
