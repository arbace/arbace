/* A static object's initializer may call a library function gcc folds (6.6p10, "other forms of constant expressions"): sqrt (2.0) is
   a constant there. ci calls musl's when the program is loaded, so musl's own constants (sqrt's and pow's tables, floor's toint)
   must be there before: sqrt (2.0) / 2 was 0.5 and floor (2.5) 2.5, without a word, as the initializers' order fell (c-static-init-1223).
   Checks itself: 0, or the number of the first line that differs from the same call made at run time. */
#include <fenv.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
static int n;
#define SAME(x, y) { n++; double a = (x), b = (y); if (memcmp (&a, &b, 8)) return n; }
static const double half = sqrt (2.0) / 2, fl = floor (2.5), rn = round (2.5);
double ex = exp (1.0), si = sin (1.0), lg = log (10.0), pw = pow (2.0, 0.5), fa = fabs (-3.5), cs = copysign (3.0, -0.0);
static double bs = __builtin_sqrt (3.0), bf = __builtin_floor (-2.5), bc = __builtin_ceil (2.5), bt = __builtin_trunc (-2.5);
static float sf = sqrtf (2.0f), sn = __builtin_sinf (1.0f), ff = floorf (2.5f);
static long double sl = sqrtl (2.0L), tl = floorl (2.5L);
static double tab[4] = { sqrt (5.0), 1.0, [3] = floor (7.5) };
static struct { int k; double x[2]; struct { float f; } in; } st = { 3, { cos (1.0), atan (1.0) }, { sqrtf (7.0f) } };
static double cond = 1 ? sqrt (6.0) : 0.0, neg = -sqrt (11.0), sum = sqrt (2.0) + floor (3.5) * 2, nest = sqrt (floor (9.5));
static int cast = (int) sqrt (17.0), cut = (int) (floor (2.5) * 10);
static double *at = &tab[1];
static double *const lit = (double []) { sqrt (13.0), 2.0 };
constexpr double cx = 1.5;
static double ofcx = cx * 2;
/* a constexpr object whose value a call gives, before the copies of it and what is computed from it */
struct pair { double d; int k; };
constexpr struct pair c1 = { __builtin_sqrt (3.0), 3 };
constexpr double c2 = __builtin_exp (2.0);
static struct pair copy = c1;
static double less = c1.d - 1, twice = c2 * 2;
static double block (void) { static constexpr struct pair in = { __builtin_floor (4.5), 1 }; static struct pair on = in; return on.d + on.k; }
static double inner (void) { static double s = sqrt (19.0); static const double t[2] = { floor (4.5), exp (2.0) }; return s + t[0] * t[1]; }
static unsigned long len = strlen ("four"), blen = __builtin_strlen ("five5");
static int ab = abs (-7);
int main (void) {
  volatile double one = 1.0, two = 2.0; volatile float f2 = 2.0f, f1 = 1.0f; volatile long double l2 = 2.0L;
  n++; if (fetestexcept (FE_ALL_EXCEPT)) return n;
  SAME (half, sqrt (two) / 2) SAME (fl, 2.0) SAME (rn, 3.0)
  SAME (ex, exp (one)) SAME (si, sin (one)) SAME (lg, log (one * 10)) SAME (pw, pow (two, 0.5)) SAME (fa, 3.5) SAME (cs, -3.0)
  SAME (bs, sqrt (two + 1)) SAME (bf, -3.0) SAME (bc, 3.0) SAME (bt, -2.0)
  SAME (sf, sqrtf (f2)) SAME (sn, sinf (f1)) SAME (ff, 2.0) SAME (sl - sqrtl (l2), 0.0) SAME (tl, 2.0)
  SAME (tab[0], sqrt (two + 3)) SAME (tab[1], 1.0) SAME (tab[2], 0.0) SAME (tab[3], 7.0)
  SAME (st.k, 3.0) SAME (st.x[0], cos (one)) SAME (st.x[1], atan (one)) SAME (st.in.f, sqrtf (f2 + 5))
  SAME (cond, sqrt (two * 3)) SAME (neg, -sqrt (two + 9)) SAME (sum, sqrt (two) + 6) SAME (nest, 3.0) SAME (cast, 4.0) SAME (cut, 20.0)
  SAME (*at, 1.0) SAME (lit[0], sqrt (two + 11)) SAME (lit[1], 2.0) SAME (ofcx, 3.0) SAME (inner (), sqrt (two + 17) + 4 * exp (two))
  SAME (copy.d, sqrt (two + 1)) SAME (copy.k, 3.0) SAME (less, sqrt (two + 1) - 1) SAME (twice, exp (two) * 2) SAME (block (), 5.0)
  SAME (len, 4.0) SAME (blen, 5.0) SAME (ab, 7.0)
  return 0;
}
