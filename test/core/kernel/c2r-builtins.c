/* K2's c2r, builtins (arbace.kernel.c2r; doc/core/SPEC.md §15.3): __builtin_add_overflow, __builtin_sub_overflow and
   __builtin_mul_overflow with C's rule for mixed types (the infinitely precise result, its wrap stored, the flag when it does
   not fit: gcc's "Integer Overflow Builtins", ci's builder's overflow-call), in i128 (a 64-bit unsigned times a signed factor
   too) and, for two unsigned 64-bit factors, in u128; __builtin_X that is the library's X (strncpy, memcpy, strlen: musl's, as ci's builder calls them); float constants at
   FLT_MAX, rounded once to f32 with no range check (pr39228); the classifications and quiet comparisons as ci's natives (each
   operand as a double), __builtin_prefetch's arguments evaluated for their effects alone, NaN and infinity constants
   by their bits, __builtin_unreachable as abort. A float's sign read from its own bits (item 481's last commit, main's
   re-check R1: the `sgnf` line; widened first, a negative NaN constant's sign is lost at rustc -O, 0 where gcc prints 1,
   control signbitf-wide, which rust-front's run does not see: the oracle tier's c2r-rustc at -O does). Arbace's own,
   EPL-1.0. */
#include <stdio.h>

static int note(int x) { printf("note %d\n", x); return x; }
static float fhalf(float x) { return x / 2; }
static double zero(void) { return 0.0; }

int main(void) {
  int i; unsigned u; long l; unsigned long ul; unsigned char uc; signed char sc; long long ll;
  int o1 = __builtin_add_overflow(2147483647, 1, &i);
  int o2 = __builtin_add_overflow(-5, 3, &u);
  int o3 = __builtin_sub_overflow(3u, 5u, &l);
  int o4 = __builtin_mul_overflow(0xffffffffffffffffUL, 2UL, &ul);
  int o5 = __builtin_mul_overflow(0x100000000UL, 0x100000000UL, &ul);
  int o6 = __builtin_add_overflow(200, 55, &uc);
  int o7 = __builtin_add_overflow(200, 56, &uc);
  int o8 = __builtin_mul_overflow(-16, 8, &sc);
  int o9 = __builtin_mul_overflow(-16, 9, &sc);
  int o10 = __builtin_mul_overflow(0x7fffffffffffffffLL, note(2), &ll);
  printf("ovf %d %d %d %u %d %ld\n", o1, i, o2, u, o3, l);
  printf("ovf %d %d %lu %d %u %d %u %d %d %d %d %d %lld\n", o4, o5, ul, o6, uc, o7, uc, o8, sc, o9, sc, o10, ll);
  int o11 = __builtin_mul_overflow(0xffffffffffffffffUL, -1L, &ll);
  int o12 = __builtin_mul_overflow(3UL, -2, &l);
  int o13 = __builtin_mul_overflow(0x8000000000000000UL, -1LL, &ul);
  int o14 = __builtin_mul_overflow(-3, 0x5555555555555556UL, &ul);
  printf("ovf %d %lld %d %ld %d %lu %d %lu\n", o11, ll, o12, l, o13, ul, o14, ul);

  char dst[8], src[8] = "abcdef";
  __builtin_memcpy(dst, src, 8);
  __builtin_strncpy(dst, "xy", 4);
  printf("lib %s %s %d %d\n", dst, dst + 4, (int) __builtin_strlen(dst), (int) __builtin_strlen(src));

  float fm = __FLT_MAX__;
  double dm = (double) __FLT_MAX__ / 2;
  printf("flt %a %a %a\n", (double) fm, dm, (double) fhalf(__FLT_MAX__));

  double nan = zero() / zero(), inf = 1.0 / zero();
  float fn = (float) nan, fi = (float) -inf;
  printf("cls %d %d %d %d %d %d %d %d\n", __builtin_isnan(nan), __builtin_isnan(fm), __builtin_isinf(-inf), __builtin_isinf(fi),
         __builtin_isfinite(fn), __builtin_isfinite(fm), __builtin_isnormal(zero() + 1e-310), __builtin_isnormal(-dm));
  printf("sgn %d %d %d\n", __builtin_signbit(-zero()), __builtin_signbit(fi), __builtin_signbit(dm));
  printf("sgnf %d %d %d\n", !!__builtin_signbitf(-__builtin_nanf("")), !!__builtin_signbit(-__builtin_nanf("")), !!__builtin_signbitf(fi));
  printf("cmp %d %d %d %d %d %d %d\n", __builtin_isunordered(nan, dm), __builtin_isunordered(fm, i), __builtin_isgreater(dm, fm),
         __builtin_isgreaterequal(nan, nan), __builtin_isless(i, dm), __builtin_islessequal(fn, dm), __builtin_islessgreater(fm, dm));
  __builtin_prefetch(&dst[note(5)]);
  printf("const %d %d %d\n", __builtin_isnan(0.0 / 0.0), __builtin_isinf(-1.0f / 0.0f), 1.0 / 0.0 > 1e308);
  if (i == 12345) __builtin_unreachable();
  return 0;
}
