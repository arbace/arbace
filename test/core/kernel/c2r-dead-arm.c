/* The arm of a constant condition's `?:` that is never evaluated and calls a C function of long double values: musl's isnan, isinf,
   isfinite, isnormal, signbit and fpclassify of a float or a double, whose last arm is __fpclassifyl (x) or __signbitl (x), and a
   program's own type-generic macro (c-ordinary-1224; refused c2r-wide before, the whole program). The operand of the arm taken is
   evaluated as C has it. gcc 15.2's answers.
   c2r-run: equal
   Arbace's own, EPL-1.0. */
#include <math.h>
#include <stdio.h>

#define ROOT(x) (sizeof (x) == sizeof (float) ? sqrtf (x) : sizeof (x) == sizeof (double) ? sqrt (x) : sqrtl (x))

static int calls;
static double next (double x) { calls++; return x; }

static const char *kind (double x) {
  switch (fpclassify (x)) {
    case FP_NAN: return "nan";
    case FP_INFINITE: return "inf";
    case FP_ZERO: return "zero";
    case FP_SUBNORMAL: return "subnormal";
    default: return "normal";
  }
}

int main (void) {
  double v[] = { 1, NAN, -INFINITY, -0.0, 5e-324 };
  for (int i = 0; i < 5; i++) {
    float f = v[i];
    printf ("%s %d%d%d%d%d %d%d%d\n", kind (v[i]), isnan (v[i]) != 0, isinf (v[i]) != 0, isfinite (v[i]) != 0, isnormal (v[i]) != 0,
            signbit (v[i]) != 0, isnan (f) != 0, isinf (f) != 0, signbit (f) != 0);
  }
  if (isnan (next (NAN)) && !isinf (next (2)) && isfinite (v[calls - 2])) puts ("each evaluated once");
  printf ("%d calls\n", calls);
  printf ("%.6f %.6f\n", (double) ROOT (2.0), (double) ROOT (2.0f));
  return 0;
}
