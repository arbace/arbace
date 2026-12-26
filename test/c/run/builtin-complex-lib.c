/* ci-run verdict: exit 0. The library builtins that give or take a complex value (__builtin_conj, __builtin_cproj, __builtin_cabs,
   __builtin_csqrt and their float and long double spellings), called of a value known only at run time and with no <complex.h>: such a call's
   function has no declaration in the unit, so the link knows the result's registers by the call alone. ci refused each that gives a
   complex double or float ("an aggregate its unit does not describe"), 2026-12-25 to 26. */
#include <stdio.h>

static int bad;
#define OK(c) do { if (!(c)) { bad++; printf ("line %d: %s\n", __LINE__, #c); } } while (0)

int
main (void)
{
  volatile double re = 3, im = 4;
  double _Complex z = re + im * 1.0i, w = __builtin_conj (z);
  float _Complex f = z, g = __builtin_conjf (f);
  long double _Complex l = z, m = __builtin_conjl (l);
  OK (__real__ w == 3 && __imag__ w == -4);
  OK (__real__ g == 3 && __imag__ g == -4);
  OK (__real__ m == 3 && __imag__ m == -4);
  OK (__builtin_cabs (z) == 5 && __builtin_cabsf (f) == 5 && __builtin_cabsl (l) == 5);
  OK (__builtin_creal (w) == 3 && __builtin_cimag (w) == -4 && __builtin_crealf (g) == 3 && __builtin_cimagl (m) == -4);
  OK (__builtin_cproj (z) == z && __builtin_cprojf (f) == f && __builtin_cprojl (l) == l);
  OK (__builtin_conj (__builtin_conj (z)) == z && __builtin_conj (w) + w == 6);
  OK (__builtin_csqrt (z) == 2 + 1.0i && __builtin_csqrtf (f) == 2 + 1.0fi && __builtin_csqrtl (l) == 2 + 1.0Li);
  return bad;
}
