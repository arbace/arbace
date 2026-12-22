/* A constant beside effects, `(i++, 2.0L) * 3.0L`, printed as Rust: a fold of the constants loses the effects (doc/core/SPEC.md
   §14.15, the review's round; cgo's cgo-effects.c). A program of bin/core-kernel c2r-sample. C2R_FAULT const-effect breaks it. */
#include <stdio.h>
#include <string.h>

typedef _Complex double cd;
static int i;
static int in(void) { i += 10; return i; }

static int whole(void) { return (i++, 2) * 3 - -(i++, 2); }
static double floating(void) { return (in(), 2.0) * 3.0; }
static long double extended(void) { return (i++, 2.0L) * 3.0L; }
static long double negated(void) { return -(i++, 2.0L); }
static cd product(void) { return (i++, 2i) * (i++, 3i); }
static double real(void) { return __real__ (i++, 4i) + __imag__ (i++, 5i); }
static unsigned long text(void) { const char *s = (i++, "four"); return strlen(s) + strlen((i++, "six")); }

int main(void) {
  printf("whole %d", whole()); printf(" %d\n", i);
  printf("floating %g", floating()); printf(" %d\n", i);
  printf("extended %g", (double)extended()); printf(" %d\n", i);
  printf("negated %g", (double)negated()); printf(" %d\n", i);
  cd z = product();
  printf("product %g %g %d\n", __real__ z, __imag__ z, i);
  printf("real %g", real()); printf(" %d\n", i);
  printf("text %lu", text()); printf(" %d\n", i);
  return 0;
}
