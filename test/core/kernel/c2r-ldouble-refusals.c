/* What c2r still refuses of long double (queue 818, 818-D1), each function classed c2r-wide by its construct: a long double
   through a C function's `...` (printf's %Lf: x87's in memory, no Rust type's; D1's option (f), a C shim, not built), a C
   function's long double parameter or result (musl's sqrtl), and _Float128 (binary128: no soft float in c2r_rt yet). A long
   double converted to a 128-bit integer left it at queue 864 (c2r-ldouble-int128.c).
   The address of such a C function (c-ordinary-1224: it was taken, and the call through it gave a wrong value without a word).
   Each function's reason is pinned (c2r-sample reads these lines, 818's review M2):
   c2r-expect: lf c2r-wide a long double through a C function's ...
   c2r-expect: root c2r-wide a long double or complex value to or from the C function sqrtl
   c2r-expect: pointed c2r-wide the address of the C function cbrtl
   c2r-expect: quad c2r-wide type float128 */
#include <math.h>
#include <stdio.h>

static void lf(long double x) { printf("%.3Lf\n", x); }
static long double root(long double x) { return sqrtl(x); }
static long double pointed(long double x) { long double (*g)(long double) = cbrtl; return g(x); }
static _Float128 quad(_Float128 x) { return x * 2; }

int main(void) {
  lf(1.5L);
  printf("%.3f %.3f %.3f\n", (double)root(2.25L), (double)quad(1.25), (double)pointed(27));
  return 0;
}
