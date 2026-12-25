/* Complex values of double and float parts to and from C functions: musl's cabs, csqrt, cexp, cpow and their float ones, and a
   unit's own beside them (c-ordinary-1224; refused c2r-wide before). The psABI passes such a value as a structure of its two
   parts, which is c2r's type of it. gcc 15.2's answers.
   c2r-run: equal
   Arbace's own, EPL-1.0. */
#include <complex.h>
#include <stdio.h>

static double complex poly (double a, double complex z, double b) { return a * z * z + b; }

static void put (const char *s, double complex z) { printf ("%s %.4f %.4f\n", s, creal (z), cimag (z)); }

int main (void) {
  double complex z = 3 + 4 * I;
  float complex f = 1.5f - 2.0f * I;
  printf ("%.4f %.4f\n", cabs (z), carg (z));
  printf ("%.4f %.4f\n", cabsf (f), cargf (f));
  put ("sqrt", csqrt (z));
  put ("sqrtf", csqrtf (f));
  put ("exp", cexp (I * 3.14159265358979323846));
  put ("pow", cpow (z, 2 - I));
  put ("poly", poly (2, csqrt (-1.0), 0.5));
  for (int i = 0; i < 3; i++) z = csqrt (z) / (1 + i);
  put ("last", conj (z));
  double complex (*g) (double complex) = csin;
  put ("sin", g (0.5 + 0.25 * I));
  return 0;
}
