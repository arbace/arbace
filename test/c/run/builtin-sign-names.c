/* ci-run verdict: exit 0. gcc's sign builtins of the _FloatN and decimal types (queue 854, after-tag 151): ci's checker
   took each as an undeclared builtin and the run faulted on "undefined function" at its first call. gcc's are bit
   operations on every value (gcc 15.2's builtins.def: copysignf128, fabsf32, fabsf64, fabsf32x of the _FloatN types,
   signbitf128 and signbitd32/64/128 of their operand's sign bit): copysign takes the magnitude's bits with the sign's
   sign bit, a NaN's payload kept; fabs clears the sign bit (of -0 and of a negative NaN too). _Float32 is float,
   _Float64 and _Float32x double on x86-64. gcc 15.2's run is owed to the oracle tier (bin/ci record-ref --corpus ci-run
   --only builtin-sign-names.c). The program checks itself (abort on a difference), its output flushed before abort keeps
   every FAIL line. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int fails;

static _Float128 q(unsigned long long h, unsigned long long l) {
  unsigned long long w[2] = {l, h};
  _Float128 x;
  memcpy(&x, w, 16);
  return x;
}
static void qbits(const char *what, _Float128 x, unsigned long long wh, unsigned long long wl) {
  unsigned long long w[2];
  memcpy(w, &x, 16);
  printf("%-26s %016llx %016llx\n", what, w[1], w[0]);
  if (w[1] != wh || w[0] != wl) { printf("FAIL %s: want %016llx %016llx\n", what, wh, wl); fails++; }
}
static void dbits(const char *what, double x, unsigned long long want) {
  unsigned long long b;
  memcpy(&b, &x, 8);
  printf("%-26s %016llx\n", what, b);
  if (b != want) { printf("FAIL %s: want %016llx\n", what, want); fails++; }
}
static void fbits(const char *what, float x, unsigned want) {
  unsigned b;
  memcpy(&b, &x, 4);
  printf("%-26s %08x\n", what, b);
  if (b != want) { printf("FAIL %s: want %08x\n", what, want); fails++; }
}
static void flag(const char *what, int got, int want) {
  printf("%-26s %d\n", what, got);
  if (got != want) { printf("FAIL %s: want %d\n", what, want); fails++; }
}

int
main (void)
{
  volatile _Float128 one = 1, mone = -1, two = 2, mtwo = -2, mzero = -(_Float128) 0, zero = 0,
                     nanp = q(0x7fff800000001234ULL, 0), nann = q(0xffff800000005678ULL, 0);
  qbits("copysignf128 (1, 2)", __builtin_copysignf128 (one, two), 0x3fff000000000000ULL, 0);
  qbits("copysignf128 (1, -2)", __builtin_copysignf128 (one, mtwo), 0xbfff000000000000ULL, 0);
  qbits("copysignf128 (-1, 2)", __builtin_copysignf128 (mone, two), 0x3fff000000000000ULL, 0);
  qbits("copysignf128 (-1, -2)", __builtin_copysignf128 (mone, mtwo), 0xbfff000000000000ULL, 0);
  qbits("copysignf128 (1, -0)", __builtin_copysignf128 (one, mzero), 0xbfff000000000000ULL, 0);
  qbits("copysignf128 (nan, -1)", __builtin_copysignf128 (nanp, mone), 0xffff800000001234ULL, 0);
  qbits("copysignf128 (-nan, 1)", __builtin_copysignf128 (nann, one), 0x7fff800000005678ULL, 0);
  qbits("copysignf128 (2, -nan)", __builtin_copysignf128 (two, nann), 0xc000000000000000ULL, 0);
  qbits("copysignf128 (int, dbl)", __builtin_copysignf128 (3, -0.0), 0xc000800000000000ULL, 0);
  flag("signbitf128 (-1)", !!__builtin_signbitf128 (mone), 1);
  flag("signbitf128 (1)", !!__builtin_signbitf128 (one), 0);
  flag("signbitf128 (-0)", !!__builtin_signbitf128 (mzero), 1);
  flag("signbitf128 (0)", !!__builtin_signbitf128 (zero), 0);
  flag("signbitf128 (-nan)", !!__builtin_signbitf128 (nann), 1);
  flag("signbitf128 (nan)", !!__builtin_signbitf128 (nanp), 0);
  flag("signbitf128 (-3.0)", !!__builtin_signbitf128 (-3.0), 1);

  volatile _Decimal32 d32n = -1.5DF, d32p = 2.5DF;
  volatile _Decimal64 d64n = -0.0DD, d64p = 7.0DD;
  volatile _Decimal128 d128n = -3.25DL, d128p = 0.0DL;
  flag("signbitd32 (-1.5)", !!__builtin_signbitd32 (d32n), 1);
  flag("signbitd32 (2.5)", !!__builtin_signbitd32 (d32p), 0);
  flag("signbitd64 (-0)", !!__builtin_signbitd64 (d64n), 1);
  flag("signbitd64 (7)", !!__builtin_signbitd64 (d64p), 0);
  flag("signbitd128 (-3.25)", !!__builtin_signbitd128 (d128n), 1);
  flag("signbitd128 (0)", !!__builtin_signbitd128 (d128p), 0);

  volatile float fm = -1.5f, fnan;
  volatile double dm = -2.0, dz = -0.0, dnan;
  unsigned nf = 0xffc01234U;
  unsigned long long nd = 0xfff8000000005678ULL;
  memcpy((void *) &fnan, &nf, 4);
  memcpy((void *) &dnan, &nd, 8);
  fbits("fabsf32 (-1.5)", __builtin_fabsf32 (fm), 0x3fc00000U);
  fbits("fabsf32 (-nan)", __builtin_fabsf32 (fnan), 0x7fc01234U);
  dbits("fabsf64 (-2)", __builtin_fabsf64 (dm), 0x4000000000000000ULL);
  dbits("fabsf64 (-0)", __builtin_fabsf64 (dz), 0);
  dbits("fabsf64 (-nan)", __builtin_fabsf64 (dnan), 0x7ff8000000005678ULL);
  dbits("fabsf32x (-2)", __builtin_fabsf32x (dm), 0x4000000000000000ULL);
  dbits("fabsf32x (-0)", __builtin_fabsf32x (dz), 0);
  flag("sizeof fabsf32 (1)", (int) sizeof (__builtin_fabsf32 (1)), 4);
  flag("sizeof fabsf64 (1)", (int) sizeof (__builtin_fabsf64 (1)), 8);

  /* 854's fix round (F3): the wide and decimal fabs of an operand of another type, converted to the builtin's type as gcc
     converts a prototyped builtin's argument (builtins.def's fabsf128, fabsf64x, fabsd32, fabsd64, fabsd128, fabsd64x) */
  volatile double dh = -1.5;
  qbits("fabsf128 (dbl -1.5)", __builtin_fabsf128 (dh), 0x3fff800000000000ULL, 0);
  qbits("fabsf128 (dbl -0)", __builtin_fabsf128 (dz), 0, 0);
  qbits("fabsf128 (int -3)", __builtin_fabsf128 (-3), 0x4000800000000000ULL, 0);
  flag("sizeof fabsf128 (1.0)", (int) sizeof (__builtin_fabsf128 (1.0)), 16);
  flag("fabsf64x (dbl -2) == 2", __builtin_fabsf64x (dm) == 2.0L, 1);
  flag("signbitl fabsf64x (dbl -0)", !!__builtin_signbitl (__builtin_fabsf64x (dz)), 0);
  flag("sizeof fabsf64x (1.0)", (int) sizeof (__builtin_fabsf64x (1.0)), 16);
  flag("fabsd32 (dbl -2) == 2", __builtin_fabsd32 (dm) == 2.0DF, 1);
  flag("fabsd64 (dbl -2) == 2", __builtin_fabsd64 (dm) == 2.0DD, 1);
  flag("fabsd128 (dbl -2) == 2", __builtin_fabsd128 (dm) == 2.0DL, 1);
  flag("fabsd64x (int -7) == 7", __builtin_fabsd64x (-7) == 7.0DL, 1);
  flag("signbitd64 fabsd64 (dbl -0)", !!__builtin_signbitd64 (__builtin_fabsd64 (dz)), 0);
  flag("sizeof fabsd32 (1.0)", (int) sizeof (__builtin_fabsd32 (1.0)), 4);
  flag("sizeof fabsd64 (1.0)", (int) sizeof (__builtin_fabsd64 (1.0)), 8);
  flag("sizeof fabsd128 (1.0)", (int) sizeof (__builtin_fabsd128 (1.0)), 16);

  printf("builtin-sign-names: %d failing\n", fails);
  fflush(stdout);
  if (fails) abort();
  return 0;
}
