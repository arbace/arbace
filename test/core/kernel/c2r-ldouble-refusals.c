/* What c2r still refuses of long double (queue 818, 818-D1), each function classed c2r-wide by its construct: a long double
   through a C function's `...` (printf's %Lf: x87's in memory, no Rust type's), a C function's long double parameter or
   result (musl's sqrtl), a long double converted to a 128-bit integer, and _Float128 (binary128: no soft float in c2r_rt yet).
   Each function's reason is pinned (c2r-sample reads these lines, 818's review M2):
   c2r-expect: lf c2r-wide a long double through a C function's ...
   c2r-expect: root c2r-wide a long double or complex value to or from the C function sqrtl
   c2r-expect: wide c2r-wide a long double converted to a 128-bit integer
   c2r-expect: quad c2r-wide type float128 */
#include <math.h>
#include <stdio.h>

static void lf(long double x) { printf("%.3Lf\n", x); }
static long double root(long double x) { return sqrtl(x); }
static __int128 wide(long double x) { return (__int128)x; }
static _Float128 quad(_Float128 x) { return x * 2; }

int main(void) {
  lf(1.5L);
  printf("%.3f %lld %.3f\n", (double)root(2.25L), (long long)wide(1e20L), (double)quad(1.25));
  return 0;
}
