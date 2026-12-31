/* ci-run verdict: exit 0. FE_UNDERFLOW of binary128's results and narrowings on x86-64: libgcc's soft-fp detects tininess after
   rounding there, so a result that rounds up to the least normal number raises FE_INEXACT alone; one that stays below it, or that
   reaches it only by the subnormals' coarser step, both. crt raised FE_UNDERFLOW for the first kind too, until small-c-1231. */
#include <fenv.h>
#include <stdio.h>
#include <string.h>
typedef __float128 Q;
#define ONES 0xffffffffffffffffULL
static Q bits(unsigned long long h, unsigned long long l) { unsigned long long w[2] = { l, h }; Q x; memcpy(&x, w, 16); return x; }
static int bad;
static void show(const char *name, int want) {
  int e = fetestexcept(FE_UNDERFLOW | FE_INEXACT);
  printf("%s %d%s\n", name, e, e == want ? "" : " (gcc 15.2's differs)");
  bad += e != want;
  feclearexcept(FE_ALL_EXCEPT);
}
#define T(name, type, e, want) do { volatile type r = (e); (void)r; show(name, want); } while (0)
int main(void) {
  volatile Q min = bits(0x0001000000000000ULL, 0), next = bits(0x0001000000000000ULL, 1), below = bits(0x0000ffffffffffffULL, ONES);
  volatile Q up = bits(0x3fff000000000000ULL, 1), down = bits(0x3ffeffffffffffffULL, ONES), down2 = bits(0x3ffeffffffffffffULL, ONES - 1), two = 2, three = 3;
  volatile Q d = bits(0x3c00ffffffffffffULL, ONES), f = bits(0x3f80ffffffffffffULL, ONES), h = bits(0x3ff0ffffffffffffULL, ONES);
  volatile Q ds = bits(0x3bcd000000000000ULL, 1), fs = bits(0x3f69000000000000ULL, 1), hs = bits(0x3fe7000000000000ULL, 1);
  feclearexcept(FE_ALL_EXCEPT);
  T("below * up", Q, below * up, FE_INEXACT);
  T("next * down2", Q, next * down2, FE_INEXACT);
  T("min * down", Q, min * down, FE_UNDERFLOW | FE_INEXACT);
  T("below / down", Q, below / down, FE_UNDERFLOW | FE_INEXACT);
  T("min / 3", Q, min / three, FE_UNDERFLOW | FE_INEXACT);
  T("min / 2", Q, min / two, 0);
  T("double, up to normal", double, d, FE_INEXACT);
  T("float, up to normal", float, f, FE_INEXACT);
  T("_Float16, up to normal", _Float16, h, FE_INEXACT);
  T("double, subnormal", double, ds, FE_UNDERFLOW | FE_INEXACT);
  T("float, subnormal", float, fs, FE_UNDERFLOW | FE_INEXACT);
  T("_Float16, subnormal", _Float16, hs, FE_UNDERFLOW | FE_INEXACT);
  printf("%d differ\n", bad);
  return bad != 0;
}
