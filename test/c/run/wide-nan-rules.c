/* ci-run verdict: exit 0. A wide NaN operand of + - * / is the result, quieted, its sign and payload kept (queue 854,
   after-tag 149), with two NaN operands and signaling ones, in both of crt's software formats; wide-nan-prop.c holds
   840's one-operand cases.
   - long double (x87's 80 bits, gcc -O0's fadd/fsub/fmul/fdiv): Intel SDM vol. 1, Table 4-7: a QNaN and a value give the
     QNaN; an SNaN and a value the SNaN quieted (its quiet bit, 0x4000000000000000, set; FE_INVALID); an SNaN and a QNaN
     the QNaN; two QNaNs, or two SNaNs, the one of the larger significand (quieted). The rule is symmetric, so the
     operands' order in gcc's code does not matter (no case here has equal significands). fsub and fchs: a NaN operand
     keeps its sign through a subtraction; negation flips it. Two NaNs of equal significands and different signs (854's
     fix round, its review's F5): the SDM's table leaves the tie undefined, and gcc 15.2's libgcc/config/i386/sfp-machine.h
     (:27-29, on disk) says so ("the specs don't define the case where we have two NaNs with same mantissas, but different
     sign"); crt's qprop takes the positive one, a choice no source on disk confirms for the hardware, so no row here: an
     x87 run of the case is owed to the oracle tier.
   - _Float128 (libgcc's soft-fp, gcc 15.2's libgcc/soft-fp/op-common.h and config/i386/sfp-machine.h): a NaN operand is
     the result with its sign (_FP_SUB flips no NaN's sign); of two NaNs _FP_CHOOSENAN takes the larger fraction (a QNaN's
     quiet bit makes it the larger against an SNaN), equal fractions the first operand for + and *, the second for - and /;
     _FP_KEEPNANFRACP keeps the payload and sets the quiet bit (0x0000800000000000 of the high word); an invalid
     operation of no NaN operand gives _FP_NANFRAC_Q with _FP_NANSIGN_Q 1: 0xffff800000000000, negative.
   gcc 15.2's run is owed to the oracle tier (bin/ci record-ref --corpus ci-run --only wide-nan-rules.c). The program checks
   itself (abort on a difference), its output flushed before abort keeps every FAIL line. */
#include <fenv.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int fails;

static long double ld(unsigned long long m, unsigned se) {
  unsigned long long w[2] = {m, se};
  long double x = 0;
  memcpy(&x, w, 10);
  return x;
}
static void lbits(const char *what, long double x, unsigned long long wm, unsigned wse) {
  unsigned long long w[2] = {0, 0};
  memcpy(w, &x, 10);
  unsigned se = (unsigned)(w[1] & 0xffff);
  printf("%-14s %016llx %04x\n", what, w[0], se);
  if (w[0] != wm || se != wse) { printf("FAIL %s: want %016llx %04x\n", what, wm, wse); fails++; }
}
static _Float128 q(unsigned long long h, unsigned long long l) {
  unsigned long long w[2] = {l, h};
  _Float128 x;
  memcpy(&x, w, 16);
  return x;
}
static void qbits(const char *what, _Float128 x, unsigned long long wh, unsigned long long wl) {
  unsigned long long w[2];
  memcpy(w, &x, 16);
  printf("%-14s %016llx %016llx\n", what, w[1], w[0]);
  if (w[1] != wh || w[0] != wl) { printf("FAIL %s: want %016llx %016llx\n", what, wh, wl); fails++; }
}
static void flag(const char *what, int got, int want) {
  printf("%-14s %d\n", what, got);
  if (got != want) { printf("FAIL %s: want %d\n", what, want); fails++; }
}

int
main (void)
{
  /* long double: p a positive QNaN, n a negative QNaN of a larger significand, s a positive SNaN, sn a negative SNaN of
     a larger significand than s's */
  volatile long double p = ld(0xc000000000001234ULL, 0x7fff), n = ld(0xc000000000005678ULL, 0xffff),
                       s = ld(0xa000000000000042ULL, 0x7fff), sn = ld(0xa000000000009999ULL, 0xffff),
                       one = 1.0L, inf = __builtin_infl();
  lbits("p + n", p + n, 0xc000000000005678ULL, 0xffff);
  lbits("n + p", n + p, 0xc000000000005678ULL, 0xffff);
  lbits("p - n", p - n, 0xc000000000005678ULL, 0xffff);
  lbits("n - p", n - p, 0xc000000000005678ULL, 0xffff);
  lbits("p * n", p * n, 0xc000000000005678ULL, 0xffff);
  lbits("p / n", p / n, 0xc000000000005678ULL, 0xffff);
  lbits("one - n", one - n, 0xc000000000005678ULL, 0xffff);
  lbits("n / one", n / one, 0xc000000000005678ULL, 0xffff);
  lbits("s + p", s + p, 0xc000000000001234ULL, 0x7fff);
  lbits("n * s", n * s, 0xc000000000005678ULL, 0xffff);
  lbits("s + sn", s + sn, 0xe000000000009999ULL, 0xffff);
  lbits("sn - s", sn - s, 0xe000000000009999ULL, 0xffff);
  lbits("-p", -p, 0xc000000000001234ULL, 0xffff);
  lbits("inf - inf", inf - inf, 0xc000000000000000ULL, 0xffff);
  feclearexcept(FE_ALL_EXCEPT);
  lbits("s + one", s + one, 0xe000000000000042ULL, 0x7fff);
  flag("invalid s", !!fetestexcept(FE_INVALID), 1);
  feclearexcept(FE_ALL_EXCEPT);
  lbits("p + one", p + one, 0xc000000000001234ULL, 0x7fff);
  flag("invalid p", !!fetestexcept(FE_INVALID), 0);
  lbits("one * sn", one * sn, 0xe000000000009999ULL, 0xffff);

  /* _Float128: P a positive QNaN, N a negative QNaN of a larger fraction, Pn P's fraction negative, S a positive SNaN,
     SN a negative SNaN of a larger fraction than S's */
  volatile _Float128 P = q(0x7fff800000001234ULL, 0), N = q(0xffff800000005678ULL, 0), Pn = q(0xffff800000001234ULL, 0),
                     S = q(0x7fff000000000042ULL, 0), SN = q(0xffff000000009999ULL, 0), one128 = 1, zero128 = 0,
                     inf128 = __builtin_inff128();
  qbits("P + one", P + one128, 0x7fff800000001234ULL, 0);
  qbits("one - P", one128 - P, 0x7fff800000001234ULL, 0);
  qbits("one - N", one128 - N, 0xffff800000005678ULL, 0);
  qbits("N * one", N * one128, 0xffff800000005678ULL, 0);
  qbits("one / N", one128 / N, 0xffff800000005678ULL, 0);
  qbits("P + N", P + N, 0xffff800000005678ULL, 0);
  qbits("N - P", N - P, 0xffff800000005678ULL, 0);
  qbits("P * N", P * N, 0xffff800000005678ULL, 0);
  qbits("P / N", P / N, 0xffff800000005678ULL, 0);
  qbits("P + Pn", P + Pn, 0x7fff800000001234ULL, 0);
  qbits("P - Pn", P - Pn, 0xffff800000001234ULL, 0);
  qbits("Pn * P", Pn * P, 0xffff800000001234ULL, 0);
  qbits("P / Pn", P / Pn, 0xffff800000001234ULL, 0);
  qbits("S + P", S + P, 0x7fff800000001234ULL, 0);
  qbits("S + SN", S + SN, 0xffff800000009999ULL, 0);
  qbits("-P", -P, 0xffff800000001234ULL, 0);
  qbits("zero / zero", zero128 / zero128, 0xffff800000000000ULL, 0);
  qbits("inf - inf", inf128 - inf128, 0xffff800000000000ULL, 0);
  qbits("zero * inf", zero128 * inf128, 0xffff800000000000ULL, 0);
  feclearexcept(FE_ALL_EXCEPT);
  qbits("S + one", S + one128, 0x7fff800000000042ULL, 0);
  flag("invalid S", !!fetestexcept(FE_INVALID), 1);

  printf("wide-nan-rules: %d failing\n", fails);
  fflush(stdout);
  if (fails) abort();
  return 0;
}
