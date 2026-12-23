/* The comparison macros of 7.12.18 raise no FE_INVALID for a quiet NaN, where < <= > >= do (C's Annex F), and evaluate each operand
   once (op-fcv-1223: ci evaluated __builtin_islessgreater's twice; and an executable's < became the signaling comparison, comisd and
   fcmpe, so these look for a NaN first). Checks itself: 0, the number of the first line, or 100 or 110 and the calls made. */
#include <fenv.h>
/* gcc's builtins, not musl's macros, which look for a NaN themselves */
#define isless __builtin_isless
#define islessequal __builtin_islessequal
#define isgreater __builtin_isgreater
#define isgreaterequal __builtin_isgreaterequal
#define islessgreater __builtin_islessgreater
#define isunordered __builtin_isunordered
static int n, calls;
static double f(double x) { calls++; return x; }
#define Q(e, want) { n++; feclearexcept(FE_ALL_EXCEPT); int r = (e); if (r != want || fetestexcept(FE_INVALID)) return n; }
int main(void) {
  volatile double q = __builtin_nan(""), a = 1.0, b = 2.0; volatile float g = __builtin_nanf("");
  Q(isless(q, a), 0) Q(islessequal(q, a), 0) Q(isgreater(a, q), 0) Q(isgreaterequal(q, q), 0) Q(islessgreater(q, a), 0) Q(isunordered(q, a), 1)
  Q(isless(g, a), 0) Q(isless(a, b), 1) Q(isless(b, a), 0) Q(islessequal(a, a), 1) Q(isgreater(b, a), 1) Q(isgreaterequal(a, b), 0)
  Q(islessgreater(a, b), 1) Q(islessgreater(a, a), 0) Q(isunordered(a, b), 0) Q(q == a, 0) Q(q != a, 1)
  calls = 0; Q(islessgreater(f(b), f(a)), 1) if (calls != 2) return 100 + calls;
  calls = 0; Q(isless(f(b), f(a)), 0) if (calls != 2) return 110 + calls;
  return 0;
}
