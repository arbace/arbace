/* Item 465 (review of cr12-entry-1222 and cr12-x87-1222, finding M1; cr12-x87u-1222): x87's unsupported encodings and
   their neighbours converted to integers, (unsigned long), (long), (unsigned int), (int), (short), (unsigned char).
   native-x87fix.out is gcc 15.2's run at -O0 on x86-64 (the queue's data/rv-cr12e, answers-amd64.txt, its cvt lines): every
   unsupported encoding (both pseudo-infinities, the pseudo-NaNs, the unnormals, the pseudo-zero) the integer indefinite at
   every width (8000000000000000, 80000000, 8000; unsigned int's and unsigned char's low bits 0), a pseudo-denormal 0. crt's
   Fist and FistU64 give it since item 454 (qun reads each as the indefinite NaN); arm64's template (gen-x87-fix) since
   item 465 (an unnormal and a pseudo-zero were converted as values; control --ldfix-unsup-value). Before item 454 crt gave a
   positive pseudo-infinity's (unsigned long) 0, the +infinity's path. The inv lines (FE_INVALID after each conversion) are
   printed for gcc alone (-DRV_GCC): ci raises no FE_INVALID for a floating value's conversion to an integer, of any of the
   three types (an item for main). A C program built without musl (CI_NO_MUSL=1 bin/ci nodes) into native-x87fix.nodes,
   raised into native-x87fix.core (arbace.kernel.cstruct/flat-text, unit name native-x87fix). The program as given: */
/* For main (review of cr12-x87-1222, finding M1): x87's unsupported encodings and their neighbours converted to integers by
   gcc 15.2 -O0 on x86-64: (unsigned long), (long), (unsigned int), (int), (short), (unsigned char). The amd64 template
   x87-to-int! (cr12-x87-1222) gives a positive pseudo-infinity's (unsigned long) as 0; crt's FistU64 after item 454
   (c2f64b631) reads it as the indefinite NaN and gives 0x8000000000000000; gcc's sequence (w >= 2^63 ? ... : fistp(w), an
   unordered compare taking the second) should give the latter. Build for gcc with -DRV_GCC; for ci as is (the form of
   data/rv12/x87u.c). Lines: `cvt I K BITS` (K: 0 ulong, 1 long, 2 uint, 3 int, 4 short, 5 uchar), `inv I K F` (FE_INVALID). */
#ifdef RV_GCC
#include <fenv.h>
#include <unistd.h>
static long __syscall3(long n, long a, long b, long c) { (void)n; return write((int)a, (void *)b, (unsigned long)c); }
#else
long __syscall3(long, long, long, long);
int feclearexcept(int);
int fetestexcept(int);
#endif
static void say(const char *tag, int i, int k, unsigned long v) {
  char b[64]; int n = 0;
  while (*tag) b[n++] = *tag++;
  b[n++] = ' '; b[n++] = "0123456789abcdef"[i >> 4]; b[n++] = "0123456789abcdef"[i & 15]; b[n++] = ' ';
  b[n++] = "0123456789abcdef"[k & 15]; b[n++] = ' ';
  for (int s = 60; s >= 0; s -= 4) b[n++] = "0123456789abcdef"[(v >> s) & 15];
  b[n++] = '\n';
  __syscall3(1, 1, (long)b, n);
}
union L { long double l; unsigned long m[2]; };
static volatile unsigned long vm[][2] = {
  { 0x8000000000000000ul, 0x3fff },  /* 0: 1.0 */
  { 0x8000000000000000ul, 0x7fff },  /* 1: +inf */
  { 0x0000000000000000ul, 0x7fff },  /* 2: +pseudo-infinity */
  { 0x0000000000000000ul, 0xffff },  /* 3: -pseudo-infinity */
  { 0x4000000000000123ul, 0x7fff },  /* 4: pseudo-NaN (quiet bit 1) */
  { 0x0000000000000001ul, 0x7fff },  /* 5: pseudo-NaN (quiet bit 0) */
  { 0x4000000000000000ul, 0x3fff },  /* 6: unnormal (0.5's significand at 1.0's exponent) */
  { 0x4000000000000000ul, 0x403e },  /* 7: unnormal at 2^63's exponent */
  { 0x0000000000000000ul, 0x1234 },  /* 8: pseudo-zero */
  { 0x8000000000000000ul, 0x0000 },  /* 9: pseudo-denormal */
  { 0xc000000000000000ul, 0x7fff },  /* 10: quiet NaN */
  { 0x8000000000000001ul, 0x403e },  /* 11: 2^63 + 1 */
  { 0x8000000000000000ul, 0x403f },  /* 12: 2^64 */
  { 0x8000000000000000ul, 0xbffe },  /* 13: -0.5 */
};
static long double ld(int i) { union L u; u.m[0] = vm[i][0]; u.m[1] = vm[i][1]; return u.l; }
int main(void) {
  int n = sizeof vm / sizeof vm[0];
  for (int i = 0; i < n; i++) {
    long double x = ld(i);
    unsigned long r[6]; int f[6];
    feclearexcept(63); r[0] = (unsigned long)x; f[0] = fetestexcept(1);
    feclearexcept(63); r[1] = (unsigned long)(long)x; f[1] = fetestexcept(1);
    feclearexcept(63); r[2] = (unsigned int)x; f[2] = fetestexcept(1);
    feclearexcept(63); r[3] = (unsigned int)(int)x; f[3] = fetestexcept(1);
    feclearexcept(63); r[4] = (unsigned short)(short)x; f[4] = fetestexcept(1);
    feclearexcept(63); r[5] = (unsigned char)x; f[5] = fetestexcept(1);
    for (int k = 0; k < 6; k++) {
      say("cvt", i, k, r[k]);
#ifdef RV_GCC
      say("inv", i, k, (unsigned long)f[k]);
#else
      (void)f;
#endif
    }
  }
  return 0;
}
