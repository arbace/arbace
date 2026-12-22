/* x87 encodings the 387 and later do not support, compared and converted: queue data/rv12 x87u.c, its answers gcc 15.2.0's on
   x86-64 (native-x87u.out; cr12-x87-1222, doc/core/BACKEND-PILOT.md §24). Built as native-ldconv is. */
#ifdef RV_GCC
#include <fenv.h>
#include <unistd.h>
static long __syscall3(long n, long a, long b, long c) { (void)n; return write((int)a, (void *)b, (unsigned long)c); }
#else
long __syscall3(long, long, long, long);
int feclearexcept(int);
int fetestexcept(int);
#endif
static void say(const char *tag, int i, unsigned long v) {
  char b[64]; int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' '; b[k++] = "0123456789abcdef"[i >> 4]; b[k++] = "0123456789abcdef"[i & 15]; b[k++] = ' ';
  for (int s = 60; s >= 0; s -= 4) b[k++] = "0123456789abcdef"[(v >> s) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
union L { long double l; unsigned long m[2]; };
union D { double d; unsigned long u; };
union F { float f; unsigned u; };
static volatile unsigned long vm[][2] = {
  { 0x8000000000000000ul, 0x3fff },  /* 0: 1.0 */
  { 0x8000000000000000ul, 0x7fff },  /* 1: +inf */
  { 0x0000000000000000ul, 0x7fff },  /* 2: pseudo-infinity */
  { 0x4000000000000123ul, 0x7fff },  /* 3: pseudo-NaN (integer bit 0, quiet bit 1) */
  { 0x0000000000000001ul, 0x7fff },  /* 4: pseudo-NaN (integer bit 0, quiet bit 0) */
  { 0x4000000000000000ul, 0x3fff },  /* 5: unnormal (0.5's significand at 1.0's exponent) */
  { 0x0000000000000000ul, 0x1234 },  /* 6: pseudo-zero */
  { 0x8000000000000000ul, 0x0000 },  /* 7: pseudo-denormal (2^-16382) */
  { 0x0000000000000000ul, 0x0000 },  /* 8: +0 */
  { 0xc000000000000000ul, 0x7fff },  /* 9: quiet NaN */
};
static long double ld(int i) { union L u; u.m[0] = vm[i][0]; u.m[1] = vm[i][1]; return u.l; }
int main(void) {
  int n = sizeof vm / sizeof vm[0];
  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++) {
      long double a = ld(i), b = ld(j);
      unsigned r = 0, f = 0;
      feclearexcept(63); r |= a == b; f |= fetestexcept(1);
      feclearexcept(63); r |= (a != b) << 1; f |= fetestexcept(1) << 1;
      feclearexcept(63); r |= (a < b) << 2; f |= fetestexcept(1) << 2;
      feclearexcept(63); r |= (a > b) << 3; f |= fetestexcept(1) << 3;
      say("cmp", i * 16 + j, (unsigned long)r << 8 | f);
    }
  for (int i = 0; i < n; i++) {
    long double x = ld(i);
    union D d; union F g;
    feclearexcept(63); d.d = (double)x; int fd = fetestexcept(33);
    feclearexcept(63); g.f = (float)x; int ff = fetestexcept(33);
    say("dbl", i, d.u); say("flt", i, g.u); say("flags", i, (unsigned long)fd << 8 | ff);
  }
  return 0;
}
