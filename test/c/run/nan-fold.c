/* ci-run verdict: exit 0. NaN-making expressions folded and not folded, in code and in constant initializers, as gcc 15.2
   -O0 makes them on x86-64 (queue 673: ci's checker folded them with the tools' host's arithmetic, so its output was the
   host's: 0.0/0.0 in a function was 7ff8... on arm64, fff8... on amd64). In code gcc's default -ftrapping-math folds no
   invalid operation (fold-const.cc's const_binop returns no constant for a NaN result of non-NaN operands, nor for a
   division by zero), so SSE computes it at run time: the default NaN, sign set (Intel's SDM vol. 1, Table 4-7), x87's
   indefinite for long double, libgcc's soft-fp's negative default NaN for _Float128 (config/i386/sfp-machine.h's
   _FP_NANSIGN_Q 1). A NaN operand folds, in code as in an initializer: const_binop returns the first NaN operand quieted, its
   sign and payload kept. In a constant initializer (a file-scope, static or constexpr object's, a file-scope compound
   literal's) c_fully_fold folds with trapping math off (START_FOLD_INIT): real.cc's canonical NaN, payload zero, its sign
   do_divide's and do_multiply's a.sign ^ b.sign, do_add's inf-inf positive. A comparison with a NaN is unordered. x87's and
   _Float128's NaN operands propagate (SDM Table 4-7's x87 column; soft-fp's _FP_CHOOSENAN): one NaN quieted, two the larger
   significand's, the quiet one over a signaling one, a _Float128 tie the first for + and the second for -; long double and
   _Float128 convert a NaN keeping its payload's top bits (__extendxftf2, __trunctfxf2). Checks itself against those bits,
   worked out by hand from GCC's fold-const.cc, real.cc and libgcc's soft-fp (gcc-15.2.0's sources) and the SDM (derived:
   gcc 15.2's run on x86-64 is to confirm them, bin/ci record-ref --corpus ci-run --only on the main host); a difference
   returns 1. Its output, derived the same way:
     0/0            fff8000000000000
     -0/0           fff8000000000000
     inf-inf        fff8000000000000
     0*inf          fff8000000000000
     inf/inf        fff8000000000000
     auto 0/0       fff8000000000000
     2*-nan         fff8000000000000
     0f/0f          ffc00000
     (float)(0/0)   ffc00000
     nan==nan       0
     nan!=nan       1
     cx             fff8000000000000
     cx+1           fff8000000000000
     cxf            7fc00000
     0L/0L          ffffc000000000000000
     0q/0q          ffff8000000000000000000000000000
     s 0/0          7ff8000000000000
     s -0/0         fff8000000000000
     s 0/-0         fff8000000000000
     s -0/-0        7ff8000000000000
     s inf-inf      7ff8000000000000
     s -inf+inf     7ff8000000000000
     s 0*-inf       fff8000000000000
     s -inf/inf     fff8000000000000
     s (0/0)+1      7ff8000000000000
     s 1-(-0/0)     fff8000000000000
     s -(0/0)       fff8000000000000
     s (-0/0)*-2    fff8000000000000
     s block        7ff8000000000000
     s complit[0]   7ff8000000000000
     s complit[1]   fff8000000000000
     s 0f/0f        7fc00000
     s -0f/0f       ffc00000
     s inff-inff    7fc00000
     s (float)0/0   7fc00000
     s (float)-0/0  ffc00000
     s 0L/0L        7fffc000000000000000
     s -0L/0L       ffffc000000000000000
     s 0q/0q        7fff8000000000000000000000000000
     s -0q/0q       ffff8000000000000000000000000000
     s nan==nan     0
     s nan!=nan     1
     s nan<1        0
     s nan>=nan     0
     ln1+1          ffffc000000000000123
     1-ln1          ffffc000000000000123
     ln1+ln2        7fffc000000000000456
     ln2*ln1        7fffc000000000000456
     ls+1           7fffc000000000000789
     ln1+ls         ffffc000000000000123
     ls/ln1         ffffc000000000000123
     q1+1           ffff8000000000000000000000000123
     1-q1           ffff8000000000000000000000000123
     q1+q2          7fff8000000000000000000000000456
     q2/q1          7fff8000000000000000000000000456
     qs*1           7fff8000000000000000000000000789
     q1+qs          ffff8000000000000000000000000123
     qa+qb          7fff8000000000000000000000000abc
     qa-qb          ffff8000000000000000000000000abc
     zq/zq          ffff8000000000000000000000000000
     infq-infq      ffff8000000000000000000000000000
     (ld)q3         7fffc91a2b3c4855e6f7
     (f128)ln1      ffff8000000000000246000000000000 */
#include <stdio.h>
#include <string.h>

static int bad;

static unsigned long db(double v) { unsigned long u; memcpy(&u, &v, 8); return u; }
static unsigned fb(float v) { unsigned u; memcpy(&u, &v, 4); return u; }

static void d(const char *what, double v, unsigned long want) {
  printf("%-14s %016lx\n", what, db(v));
  if (db(v) != want) bad = 1;
}

static void f(const char *what, float v, unsigned want) {
  printf("%-14s %08x\n", what, fb(v));
  if (fb(v) != want) bad = 1;
}

static void i(const char *what, int v, int want) {
  printf("%-14s %d\n", what, v);
  if (v != want) bad = 1;
}

/* long double: x87's sign and exponent (16 bits), then its 64-bit significand */
static void l(const char *what, long double v, unsigned se, unsigned long m) {
  unsigned char b[16];
  unsigned long vm;
  unsigned short vse;
  memset(b, 0, sizeof b);
  memcpy(b, &v, 10);
  memcpy(&vm, b, 8);
  memcpy(&vse, b + 8, 2);
  printf("%-14s %04x%016lx\n", what, vse, vm);
  if (vse != se || vm != m) bad = 1;
}

static long double bl(unsigned se, unsigned long m) {
  unsigned char b[16];
  unsigned short s = se;
  long double v;
  memset(b, 0, sizeof b);
  memcpy(b, &m, 8);
  memcpy(b + 8, &s, 2);
  memcpy(&v, b, sizeof v);
  return v;
}

/* _Float128: its high and low 64 bits */
static void q(const char *what, _Float128 v, unsigned long hi, unsigned long lo) {
  unsigned long u[2];
  memcpy(u, &v, 16);
  printf("%-14s %016lx%016lx\n", what, u[1], u[0]);
  if (u[1] != hi || u[0] != lo) bad = 1;
}

static _Float128 bq(unsigned long hi, unsigned long lo) {
  unsigned long u[2] = {lo, hi};
  _Float128 v;
  memcpy(&v, u, 16);
  return v;
}

/* constant initializers: folded with trapping math off */
static double s1 = 0.0 / 0.0, s2 = -0.0 / 0.0, s3 = 0.0 / -0.0, s4 = -0.0 / -0.0;
static double s5 = __builtin_inf() - __builtin_inf(), s6 = -__builtin_inf() + __builtin_inf();
static double s7 = 0.0 * -__builtin_inf(), s8 = -__builtin_inf() / __builtin_inf();
static double s9 = (0.0 / 0.0) + 1.0, s10 = 1.0 - (-0.0 / 0.0), s11 = -(0.0 / 0.0), s12 = (-0.0 / 0.0) * -2.0;
static double *cl = (double[]){0.0 / 0.0, -0.0 / 0.0};
static float sf1 = 0.0f / 0.0f, sf2 = -0.0f / 0.0f, sf3 = __builtin_inff() - __builtin_inff();
static float sf4 = (float)(0.0 / 0.0), sf5 = (float)(-0.0 / 0.0);
static long double sl1 = 0.0L / 0.0L, sl2 = -0.0L / 0.0L;
static _Float128 sq1 = 0.0f128 / 0.0f128, sq2 = -0.0f128 / 0.0f128;
static int c1 = 0.0 / 0.0 == 0.0 / 0.0, c2 = 0.0 / 0.0 != 0.0 / 0.0, c3 = 0.0 / 0.0 < 1.0, c4 = 0.0 / 0.0 >= 0.0 / 0.0;

int main(void) {
  /* in code: no invalid operation folded, SSE's default NaN at run time */
  d("0/0", 0.0 / 0.0, 0xfff8000000000000ul);
  d("-0/0", -0.0 / 0.0, 0xfff8000000000000ul);
  d("inf-inf", __builtin_inf() - __builtin_inf(), 0xfff8000000000000ul);
  d("0*inf", 0.0 * __builtin_inf(), 0xfff8000000000000ul);
  d("inf/inf", __builtin_inf() / __builtin_inf(), 0xfff8000000000000ul);
  double a = 0.0 / 0.0;
  d("auto 0/0", a, 0xfff8000000000000ul);
  d("2*-nan", 2.0 * -__builtin_nan(""), 0xfff8000000000000ul);
  f("0f/0f", 0.0f / 0.0f, 0xffc00000u);
  f("(float)(0/0)", (float)(0.0 / 0.0), 0xffc00000u);
  i("nan==nan", 0.0 / 0.0 == 0.0 / 0.0, 0);
  i("nan!=nan", 0.0 / 0.0 != 0.0 / 0.0, 1);
  /* constexpr: a constant initializer; its NaN an operand folded in code */
  constexpr double cx = -0.0 / 0.0;
  constexpr float cxf = 0.0f / 0.0f;
  d("cx", cx, 0xfff8000000000000ul);
  d("cx+1", cx + 1.0, 0xfff8000000000000ul);
  f("cxf", cxf, 0x7fc00000u);
  l("0L/0L", 0.0L / 0.0L, 0xffff, 0xc000000000000000ul);
  q("0q/0q", 0.0f128 / 0.0f128, 0xffff800000000000ul, 0);
  /* static storage: folded by real.cc's rules */
  static double bs = 0.0 / 0.0;
  d("s 0/0", s1, 0x7ff8000000000000ul);
  d("s -0/0", s2, 0xfff8000000000000ul);
  d("s 0/-0", s3, 0xfff8000000000000ul);
  d("s -0/-0", s4, 0x7ff8000000000000ul);
  d("s inf-inf", s5, 0x7ff8000000000000ul);
  d("s -inf+inf", s6, 0x7ff8000000000000ul);
  d("s 0*-inf", s7, 0xfff8000000000000ul);
  d("s -inf/inf", s8, 0xfff8000000000000ul);
  d("s (0/0)+1", s9, 0x7ff8000000000000ul);
  d("s 1-(-0/0)", s10, 0xfff8000000000000ul);
  d("s -(0/0)", s11, 0xfff8000000000000ul);
  d("s (-0/0)*-2", s12, 0xfff8000000000000ul);
  d("s block", bs, 0x7ff8000000000000ul);
  d("s complit[0]", cl[0], 0x7ff8000000000000ul);
  d("s complit[1]", cl[1], 0xfff8000000000000ul);
  f("s 0f/0f", sf1, 0x7fc00000u);
  f("s -0f/0f", sf2, 0xffc00000u);
  f("s inff-inff", sf3, 0x7fc00000u);
  f("s (float)0/0", sf4, 0x7fc00000u);
  f("s (float)-0/0", sf5, 0xffc00000u);
  l("s 0L/0L", sl1, 0x7fff, 0xc000000000000000ul);
  l("s -0L/0L", sl2, 0xffff, 0xc000000000000000ul);
  q("s 0q/0q", sq1, 0x7fff800000000000ul, 0);
  q("s -0q/0q", sq2, 0xffff800000000000ul, 0);
  i("s nan==nan", c1, 0);
  i("s nan!=nan", c2, 1);
  i("s nan<1", c3, 0);
  i("s nan>=nan", c4, 0);
  /* x87's NaN operands: the SDM's x87 column */
  volatile long double one = 1.0L;
  volatile long double ln1 = bl(0xffff, 0xc000000000000123ul), ln2 = bl(0x7fff, 0xc000000000000456ul);
  volatile long double ls = bl(0x7fff, 0x8000000000000789ul);
  l("ln1+1", ln1 + one, 0xffff, 0xc000000000000123ul);
  l("1-ln1", one - ln1, 0xffff, 0xc000000000000123ul);
  l("ln1+ln2", ln1 + ln2, 0x7fff, 0xc000000000000456ul);
  l("ln2*ln1", ln2 * ln1, 0x7fff, 0xc000000000000456ul);
  l("ls+1", ls + one, 0x7fff, 0xc000000000000789ul);
  l("ln1+ls", ln1 + ls, 0xffff, 0xc000000000000123ul);
  l("ls/ln1", ls / ln1, 0xffff, 0xc000000000000123ul);
  /* _Float128's: libgcc's soft-fp */
  volatile _Float128 qone = 1, zq = 0, infq = __builtin_inff128();
  volatile _Float128 q1 = bq(0xffff800000000000ul, 0x123), q2 = bq(0x7fff800000000000ul, 0x456);
  volatile _Float128 qs = bq(0x7fff000000000000ul, 0x789);
  volatile _Float128 qa = bq(0x7fff800000000000ul, 0xabc), qb = bq(0xffff800000000000ul, 0xabc);
  volatile _Float128 q3 = bq(0x7fff9234567890abul, 0xcdef000000000000ul);
  q("q1+1", q1 + qone, 0xffff800000000000ul, 0x123);
  q("1-q1", qone - q1, 0xffff800000000000ul, 0x123);
  q("q1+q2", q1 + q2, 0x7fff800000000000ul, 0x456);
  q("q2/q1", q2 / q1, 0x7fff800000000000ul, 0x456);
  q("qs*1", qs * qone, 0x7fff800000000000ul, 0x789);
  q("q1+qs", q1 + qs, 0xffff800000000000ul, 0x123);
  q("qa+qb", qa + qb, 0x7fff800000000000ul, 0xabc);
  q("qa-qb", qa - qb, 0xffff800000000000ul, 0xabc);
  q("zq/zq", zq / zq, 0xffff800000000000ul, 0);
  q("infq-infq", infq - infq, 0xffff800000000000ul, 0);
  l("(ld)q3", (long double)q3, 0x7fff, 0xc91a2b3c4855e6f7ul);
  q("(f128)ln1", (_Float128)ln1, 0xffff800000000000ul, 0x0246000000000000ul);
  return bad;
}
