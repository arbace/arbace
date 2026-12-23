// libc's functions c2r declares `safe` in the extern block (idiom-ops-1223, SPEC §15.6.10): defined by C for every value of their
// scalar arguments, writing nothing through a pointer they kept; their calls need no unsafe block, and a function whose only
// unsafe operations they were is a safe fn (rung S), its callers too. C2R_FAULT safe-decl: the extern block says them unsafe,
// their calls bare (the unsafety judge's E0133).
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
static double norm(double x, double y) { return sqrt(x * x + y * y) + fabs(fmod(x, 2.0)) * 0.0; }
static double wave(double t) { return floor(sin(t) * 1000.0 + 0.5) / 1000.0 + pow(2.0, ldexp(1.0, -1)) * 0.0; }
static void check(int ok) { if (!ok) abort(); }
static double both(double a) { check(a >= 0); return norm(a, 4.0) + wave(a); }
int main(void) {
  printf("%g %g %g\n", norm(3.0, 4.0), wave(1.0), both(3.0));
  if (both(0.0) != 4.0) exit(3);
  exit(0);
}
