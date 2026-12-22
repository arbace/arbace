/* ci-run verdict: exit 0. A NaN converted between long double and _Float128 keeps its sign and payload, quieted (queue
   854, after-tag 150; f128-nan-to-ld.c holds 840's quiet positive and negative cases with signbit). gcc 15.2's libgcc
   (soft-fp/op-common.h): __trunctfxf2 (FP_TRUNC) shifts binary128's 112-bit fraction right by 49 to x87's 63 bits and
   sets the quiet bit (_FP_SETQNAN_SEMIRAW), FE_INVALID for a signaling one; __extendxftf2 (FP_EXTEND) shifts x87's 63
   fraction bits left by 49 and sets the quiet bit (_FP_SETQNAN); x87's integer bit is set on every NaN. The values,
   worked from those shifts:
   - long double 0xc000000000001234 0x7fff -> _Float128 0x7fff800000000000 0x2468000000000000;
   - long double SNaN 0xa000000000000042 0xffff -> _Float128 0xffffc00000000000 0x0084000000000000, FE_INVALID;
   - _Float128 SNaN 0x7fff000000000042 0x0123456789abcdef -> long double 0xc000000000210091 0x7fff, FE_INVALID;
   - _Float128 SNaN 0x7fff000000000000 0x0000000000000001 (its payload below the 63 bits kept) -> 0xc000000000000000
     0x7fff, still a NaN by its quiet bit, positive.
   gcc 15.2's run is owed to the oracle tier (bin/ci record-ref --corpus ci-run --only wide-nan-conv.c). The program checks
   itself (abort on a difference), its output flushed before abort keeps every FAIL line. */
#include <fenv.h>
#include <math.h>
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
  volatile long double p = ld(0xc000000000001234ULL, 0x7fff), sn = ld(0xa000000000000042ULL, 0xffff);
  volatile _Float128 S = q(0x7fff000000000042ULL, 0x0123456789abcdefULL), S1 = q(0x7fff000000000000ULL, 1);
  _Float128 r;
  long double l;

  feclearexcept(FE_ALL_EXCEPT);
  r = p;
  qbits("(f128) p", r, 0x7fff800000000000ULL, 0x2468000000000000ULL);
  flag("invalid p", !!fetestexcept(FE_INVALID), 0);
  r = sn;
  qbits("(f128) sn", r, 0xffffc00000000000ULL, 0x0084000000000000ULL);
  flag("invalid sn", !!fetestexcept(FE_INVALID), 1);
  flag("signbit sn", !!signbit((long double) r), 1);

  feclearexcept(FE_ALL_EXCEPT);
  l = S;
  lbits("(ld) S", l, 0xc000000000210091ULL, 0x7fff);
  flag("invalid S", !!fetestexcept(FE_INVALID), 1);
  flag("signbit S", !!signbit(l), 0);
  l = S1;
  lbits("(ld) S1", l, 0xc000000000000000ULL, 0x7fff);
  flag("isnan S1", !!isnan(l), 1);

  printf("wide-nan-conv: %d failing\n", fails);
  fflush(stdout);
  if (fails) abort();
  return 0;
}
