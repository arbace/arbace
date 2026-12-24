/* A NaN constant's payload past the side effects before it, and through a cast from and to long double (c-real-2-1223's review): c2r printed `(tick (), __builtin_nan ("7"))` compared, negated, classified or converted as the constant alone, tick
   never called, and gave a kept one the default NaN's bits; `(double) __builtin_nanl ("0x8000")`, and in cgo -__builtin_nanl ("6") and
   (long double) __builtin_nanf ("9"), took the checker's NaN, which has no payload. cgo's sign of a long
   double was a comparison: __builtin_fabsl kept that of a NaN and of -0, __builtin_signbitl lost a NaN's. A program of bin/core-kernel cgo-sample and
   c2r-sample; Rust promises no payload of a NaN that `as` converts, and its optimizer drops it: a __builtin_nanf after an effect returned as
   a double is left out. c2r's faults nan-lit, nan-fold and const-effect and cgo's nan-fold and sign-cmp each break it. gcc 15.2.0, -O0 and -O2: the lines below.
   c2r-run: equal */
#include <stdio.h>
#include <string.h>
static int g; static int tick (void) { return ++g; }
static unsigned long bd (double d) { unsigned long u; memcpy (&u, &d, 8); return u; }
static unsigned bf (const float *f) { unsigned u; memcpy (&u, f, 4); return u; }
static void bl (const long double *l) { unsigned long u = 0; unsigned short s = 0; memcpy (&u, l, 8); memcpy (&s, (const char *) l + 8, 2); printf (" %x:%lx", s, u); }
/* the effects */
static double e1 (void) { return (tick (), __builtin_nan ("7")); }
static double e2 (void) { return -(tick (), __builtin_nan ("7")); }
static int e3 (void) { return (tick (), __builtin_nan ("7")) != 1.0; }
static int e4 (void) { return __builtin_isnan ((tick (), __builtin_nan ("7"))); }
static double e5 (void) { return (double) ({ g += 10; __builtin_nan ("9"); }); }
static int e6 (void) { return !!__builtin_signbit ((g++, -__builtin_nan ("7"))); }
static double e7 (void) { return (double) (g++, __builtin_nanl ("0x8000")); }
static int e8 (void) { return (g++, __builtin_nanl ("7")) == 1.0L; }
static double e9 (void) { double d; return -(d = (g++, __builtin_nan ("5"))); }
static int e10 (void) { int r = (_Bool) (g++, __builtin_nan ("5")); return r + ((g++, __builtin_nan ("5")) && 1) + !(g++, __builtin_nan ("5")); }
/* the casts */
static double c1 (void) { double d = (double) __builtin_nanl ("0x8000"); return d; }
static double c2 (void) { return -(double) __builtin_nanl ("0x8000"); }
static double c3 (void) { return (double) -__builtin_nanl ("0x8000"); }
static double c4 (void) { return (double) (long double) __builtin_nanf ("9"); }
static float c5 (void) { return (float) __builtin_nanl ("0x100000000000000"); }
static long double l1 (void) { return -__builtin_nanl ("6"); }
static long double l2 (void) { return (long double) __builtin_nanf ("9"); }
static long double l3 (void) { return -(long double) __builtin_nan ("9"); }
static long double l4 (void) { return - -__builtin_nanl ("6"); }
static long double l5 (void) { return (long double) __builtin_nan (""); }
static double c6 (void) { return (double) (0.0L * __builtin_infl ()) != 0; }
/* the sign of a long double */
static long double s1 (long double x) { return __builtin_fabsl (x); }
static int s2 (long double x) { return !!__builtin_signbitl (x); }

#define P(f) do { unsigned long v = (unsigned long) (f); printf (#f " %lx %d\n", v, g); } while (0)
int main (void) {
  P (bd (e1 ())); P (bd (e2 ())); P (e3 ()); P (e4 ()); P (bd (e5 ())); P (e6 ()); P (bd (e7 ())); P (e8 ()); P (bd (e9 ())); P (e10 ());
  float f = c5 ();
  printf ("%lx %lx %lx %lx %x %lx\n", bd (c1 ()), bd (c2 ()), bd (c3 ()), bd (c4 ()), bf (&f), bd (c6 ()));
  long double a = l1 (), b = l2 (), c = l3 (), d = l4 (), e = l5 ();
  bl (&a); bl (&b); bl (&c); bl (&d); bl (&e); printf ("\n");
  const long double v[] = {-0.0L, 0.0L, -1.5L, 2.5L, -__builtin_nanl ("12"), __builtin_nanl ("13"), -__builtin_infl (), __LDBL_DENORM_MIN__ * -1};
  for (int i = 0; i < 8; i++) { long double r = s1 (v[i]); bl (&r); printf (" %d%d", s2 (v[i]), s2 (r)); }
  printf ("\n");
  return 0;
}
