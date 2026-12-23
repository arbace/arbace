/* CR12's x87 routines under crt's floating state (queue 737, review 775's M5): a C program built with musl (bin/ci nodes,
   whose fesetround, feclearexcept and fetestexcept are crt's RoundMode and FFlags) into native-fenv.nodes, raised into
   native-fenv.core (arbace.kernel.cstruct/flat-text, unit name native-fenv). To build it again, or exe/qf.c or exe/sig.c, define
   fesetround as __fesetround: ci's fesetround refuses every mode but to nearest since c-left-3-1223 (CS34 (a)), and
   __fesetround turns crt's formats. long double's add, sub and mul under each rounding mode, FE_INEXACT read after each; its
   status hashes every value's bits and flag. bin/core-kernel native-sample
   judges it natively against the evaluator: the routines' rounding-mode test (emit --x87-any-mode leaves it out) and
   their FE_INEXACT (--x87-no-inexact) each a control the judge must reject. */
#include <fenv.h>
union L { long double l; struct { unsigned long long m; unsigned short se; } b; };
static const int modes[4] = { FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO };
static unsigned long long h = 1469598103934665603ull;
static void mix(long double v) {
  union L u; u.l = v;
  h = (h ^ u.b.m) * 1099511628211ull; h = (h ^ u.b.se) * 1099511628211ull;
  h = (h ^ (unsigned)fetestexcept(FE_INEXACT)) * 1099511628211ull;
}
int main(int argc, char **argv) {
  volatile long double a = 1.0L + argc, b = 3.0L, c = 0.1L;
  for (int m = 0; m < 4; m++) {
    fesetround(modes[m]);
    long double x = a, y = b;
    for (int i = 0; i < 20; i++) {
      feclearexcept(FE_ALL_EXCEPT); x = x + c; mix(x);
      feclearexcept(FE_ALL_EXCEPT); y = y * 1.1L; mix(y);
      feclearexcept(FE_ALL_EXCEPT); x = x - y / 7; mix(x);
      feclearexcept(FE_ALL_EXCEPT); mix(x * 2.0L);
    }
  }
  fesetround(FE_TONEAREST);
  return (int)(h % 251);
}
