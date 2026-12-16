/* K2's c2r, builtins (arbace.kernel.c2r; doc/core/SPEC.md §15.3): __builtin_add_overflow, __builtin_sub_overflow and
   __builtin_mul_overflow with C's rule for mixed types (the infinitely precise result, its wrap stored, the flag when it does
   not fit: gcc's "Integer Overflow Builtins", ci's builder's overflow-call), in i128 and, for two unsigned 64-bit factors, in
   u128; __builtin_X that is the library's X (strncpy, memcpy, strlen: musl's, as ci's builder calls them); float constants at
   FLT_MAX, rounded once to f32 with no range check (pr39228). Arbace's own, EPL-1.0. */
#include <stdio.h>

static int note(int x) { printf("note %d\n", x); return x; }
static float fhalf(float x) { return x / 2; }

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

  char dst[8], src[8] = "abcdef";
  __builtin_memcpy(dst, src, 8);
  __builtin_strncpy(dst, "xy", 4);
  printf("lib %s %s %d %d\n", dst, dst + 4, (int) __builtin_strlen(dst), (int) __builtin_strlen(src));

  float fm = __FLT_MAX__;
  double dm = (double) __FLT_MAX__ / 2;
  printf("flt %a %a %a\n", (double) fm, dm, (double) fhalf(__FLT_MAX__));
  return 0;
}
