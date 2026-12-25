/* A NaN by its payload, in a function's body and in an initializer (c-real-1223; asked for op-fcv-1223's c-snan-conv.c):
   __builtin_nans and __builtin_nan of a string, of float, double and long double, each its exact bits; at one type copied, passed
   and returned with them, negated by the sign alone, compared and classified as constants, no flag raised. c2r refused each by
   name (core.builtin, "of a payload"); cgo's plain functions lost the payload in silence (qd, qf, ql). A signaling constant
   converted is op-fcv-1223's. A program of bin/core-kernel cgo-sample and c2r-sample, the fault nan-payload of each breaks it.
   gcc 15.2.0, -O0 and -O2: the lines below.
   C to Rust refuses it by name since fp-flags-1224, for its last line; c-nan-payload-c2r.c is it without that line.
   c2r-expect: main c2r-symbol fetestexcept, which asks for the floating exceptions */
#include <fenv.h>
#include <stdio.h>
#include <string.h>
static unsigned long bd (double d) { unsigned long u; memcpy (&u, &d, 8); return u; }
static unsigned bf (const float *f) { unsigned u; memcpy (&u, f, 4); return u; }
static void bl (const long double *l) { unsigned long u = 0; unsigned short s = 0; memcpy (&u, l, 8); memcpy (&s, (char *) l + 8, 2); printf (" %x:%lx", s, u); }
static double sd = __builtin_nans ("0x1234"), sq = __builtin_nan ("0x1234"), sw = __builtin_nanf ("0x1234"), sn = -__builtin_nan ("7");
static float sf = __builtin_nansf (""), sg = __builtin_nanf ("0x7"), sh = __builtin_nan ("0xfffffffffffff");
static const double tab[] = {__builtin_nans ("1"), 1.5, __builtin_nan ("010"), __builtin_nan ("")};
static double pass (double d) { return d; }
static double qd (void) { return __builtin_nan ("0x1234"); }
static float qf (void) { return __builtin_nanf ("0x1234"); }
static long double ql (void) { return __builtin_nanl ("0x1234"); }
static double pick (int c) { return c ? __builtin_nans ("0xabc") : 2.0; }

int main (void) {
  feclearexcept (FE_ALL_EXCEPT);
  double d = __builtin_nans ("0x1234"), e = __builtin_nan ("0x8000000000000"), g = __builtin_nans ("0x4000000000000");
  float f = __builtin_nansf ("0x1234"), h = __builtin_nanf ("255"), k; k = f;
  printf ("%lx %lx %lx %x %x %x\n", bd (d), bd (e), bd (g), bf (&f), bf (&h), bf (&k));
  printf ("%lx %lx %lx %lx %x %x %x\n", bd (sd), bd (sq), bd (sw), bd (sn), bf (&sf), bf (&sg), bf (&sh));
  printf ("%lx %lx %lx %lx %lx\n", bd (tab[0]), bd (tab[1]), bd (tab[2]), bd (tab[3]), bd (pass (__builtin_nans ("99"))));
  printf ("%lx %lx\n", bd (pick (1)), bd (pick (0)));
  k = __builtin_nan ("0x123456789abcd"); d = __builtin_nanf ("0x1234"); e = -__builtin_nans ("5"); g = -__builtin_nan ("5"); f = -__builtin_nansf ("5");
  printf ("%x %lx %lx %lx %x %lx\n", bf (&k), bd (d), bd (e), bd (g), bf (&f), bd ((double) (float) __builtin_nan ("0xfffffffffffff")));
  long double l = __builtin_nansl ("0x12345"), m = __builtin_nanl ("0x12345"), n = __builtin_nansl (""), o = __builtin_nanl ("");
  bl (&l); bl (&m); bl (&n); bl (&o); printf ("\n");
  h = qf (); l = ql ();
  printf ("%lx %lx %x", bd (qd ()), bd (-qd ()), bf (&h)); bl (&l); printf ("\n");
  printf ("%d %d %d %d\n", d != d, __builtin_isnan (__builtin_nans ("1")), __builtin_nan ("1") == 1.0, __builtin_nans ("3") < 1.0);
  printf ("%d %d %d %d %d\n", !!__builtin_signbit (-__builtin_nans ("3")), __builtin_isinf (__builtin_nansf ("1")), __builtin_isless (1.0, __builtin_nans ("1")),
          __builtin_isunordered (__builtin_nans ("1"), 2.0), __builtin_nans ("1") != __builtin_nans ("1"));
#ifndef NO_FLAGS
  printf ("%d\n", fetestexcept (FE_INVALID) != 0);
#endif
  return 0;
}
