/* Item 454 widened (cr12-x87u-1222, BACKEND-PILOT.md §23.9): x86-64's long double arithmetic and narrowing on the three
   cases where crt and the x87 parted (main's cr12-x87-1222, CR12-P47): an unsupported operand the indefinite with
   FE_INVALID whatever the other; two NaNs of one significand and opposite signs the positive one; tininess after rounding
   (a result that rounds, at an unbounded exponent, to the smallest normal FE_INEXACT alone; narrowing alike).
   native-x87a.out is gcc 15.2's run at -O0 on x86-64 (the queue's data/x87a, answers-amd64.txt, its comment line left
   out). A C program built without musl (CI_NO_MUSL=1 bin/ci nodes) into native-x87a.nodes, raised into native-x87a.core
   (arbace.kernel.cstruct/flat-text, unit name native-x87a). The program as given: */
/* x87a: x86-64's long double arithmetic and narrowing on the cases where crt and the x87 part (cr12-x87-1222's finding,
   CR12-P47; after-tag 454's other half): unsupported operands, two NaNs of one significand and opposite signs, tininess.
   Lines: `OP IJ M` the result's significand, `opf IJ V` with V = flags << 16 | sign and exponent; `dbl`, `flt` I BITS and `cvf`
   I DDFF the flags of each. Flags: FE_INVALID 1, DIVBYZERO 4, OVERFLOW 8, UNDERFLOW 16, INEXACT 32 (the denormal-operand
   flag, 2, masked: C has no name for it). gcc: -DRV_GCC -lm; ci as is (CI_NO_MUSL=1). */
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
  b[k++] = ' '; b[k++] = "0123456789abcdef"[i >> 8 & 15]; b[k++] = "0123456789abcdef"[i >> 4 & 15]; b[k++] = "0123456789abcdef"[i & 15]; b[k++] = ' ';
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
  { 0x4000000000000123ul, 0x7fff },  /* 3: pseudo-NaN */
  { 0x4000000000000000ul, 0x3fff },  /* 4: unnormal */
  { 0x0000000000000000ul, 0x1234 },  /* 5: pseudo-zero */
  { 0x8000000000000000ul, 0x0000 },  /* 6: pseudo-denormal */
  { 0x0000000000000000ul, 0x0000 },  /* 7: +0 */
  { 0xc000000000000055ul, 0x7fff },  /* 8: quiet NaN */
  { 0xc000000000000055ul, 0xffff },  /* 9: the same significand, negative */
  { 0xa000000000000055ul, 0x7fff },  /* a: signaling NaN */
  { 0xa000000000000055ul, 0xffff },  /* b: the same significand, negative */
  { 0x8000000000000001ul, 0x0001 },  /* c: the smallest normal, one ulp up */
  { 0xfffffffffffffffeul, 0x3ffe },  /* d: 1 - 2^-63: c * d rounds up to the smallest normal */
  { 0xffffffffffffffffUL, 0x3ffe },  /* e: 1 - 2^-64 */
  { 0x8000000000000000ul, 0x0001 },  /* f: the smallest normal */
};
/* narrowing: values just below the smallest normal double and float, rounded up to it or not */
static volatile unsigned long vn[][2] = {
  { 0xfffffffffffffffful, 0x3c00 }, { 0xfffffffffffffc00ul, 0x3c00 }, { 0xfffffffffffff800ul, 0x3c00 }, { 0xfffffffffffffa00ul, 0x3c00 },
  { 0xfffffffffffffffful, 0x3f80 }, { 0xffffff8000000000ul, 0x3f80 }, { 0xffffff0000000000ul, 0x3f80 }, { 0xffffff4000000000ul, 0x3f80 },
};
static long double ld(volatile unsigned long (*t)[2], int i) { union L u; u.m[0] = t[i][0]; u.m[1] = t[i][1]; return u.l; }
static void out(const char *t, const char *tf, int ij, long double r, int f) {
  union L u; u.m[1] = 0; u.l = r; say(t, ij, u.m[0]); say(tf, ij, (unsigned long)(f & 61) << 16 | (u.m[1] & 0xffff));
}
int main(void) {
  int n = sizeof vm / sizeof vm[0];
  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++) {
      volatile long double a = ld(vm, i), b = ld(vm, j); volatile long double r; int f, ij = i * 16 + j;
      feclearexcept(63); r = a + b; f = fetestexcept(63); out("add", "adf", ij, r, f);
      feclearexcept(63); r = a - b; f = fetestexcept(63); out("sub", "sbf", ij, r, f);
      feclearexcept(63); r = a * b; f = fetestexcept(63); out("mul", "mlf", ij, r, f);
      feclearexcept(63); r = a / b; f = fetestexcept(63); out("div", "dvf", ij, r, f);
    }
  for (int i = 0; i < (int)(sizeof vn / sizeof vn[0]); i++) {
    volatile long double x = ld(vn, i); volatile double dd; volatile float gg; union D d; union F g;
    feclearexcept(63); dd = (double)x; int fd = fetestexcept(63) & 61;
    feclearexcept(63); gg = (float)x; int ff = fetestexcept(63) & 61;
    d.d = dd; g.f = gg; say("dbl", i, d.u); say("flt", i, g.u); say("cvf", i, (unsigned long)fd << 8 | ff);
  }
  return 0;
}
