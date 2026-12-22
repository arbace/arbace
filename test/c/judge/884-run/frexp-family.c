/* Item 282 (the VM's c282): the frexp, ldexp and modf builtins' double, float and long double spellings, each a library
   call (musl's) or gcc's fold, on constants and on volatile operands (none folded): fractions, exponents, a subnormal, a
   signed zero, an overflow to infinity and modf's infinity. gcc -std=gnu23 -O0 frexp-family.c -lm && ./a.out */
#include <stdio.h>
int main (void) {
  int e = 0;
  volatile double vd = 0x1p-1074, v8 = 8.0;
  volatile float vf = 0x1p-149f;
  volatile long double vl = 10.0L;
  double ip; float ipf; long double ipl;
  double d = __builtin_frexp (v8, &e); printf ("frexp %g %d\n", d, e);
  d = __builtin_frexp (-3.0, &e); printf ("frexp %g %d\n", d, e);
  d = __builtin_frexp (vd, &e); printf ("frexp %g %d\n", d, e);
  float f = __builtin_frexpf (3.0f, &e); printf ("frexpf %g %d\n", (double) f, e);
  f = __builtin_frexpf (vf, &e); printf ("frexpf %g %d\n", (double) f, e);
  f = __builtin_frexpf (-0.0f, &e); printf ("frexpf %g %d\n", (double) f, e);
  long double l = __builtin_frexpl (vl, &e); printf ("frexpl %Lg %d\n", l, e);
  l = __builtin_frexpl (-0.375L, &e); printf ("frexpl %Lg %d\n", l, e);
  printf ("ldexp %g %g %g\n", __builtin_ldexp (0.75, 3), __builtin_ldexp (vd, 1074), __builtin_ldexp (v8, 1021));
  printf ("ldexpf %g %g\n", (double) __builtin_ldexpf (0.5f, 10), (double) __builtin_ldexpf (vf, 149));
  printf ("ldexpl %Lg %Lg\n", __builtin_ldexpl (0.625L, 4), __builtin_ldexpl (vl, -3));
  d = __builtin_modf (3.75, &ip); printf ("modf %g %g\n", d, ip);
  d = __builtin_modf (-v8 - 0.5, &ip); printf ("modf %g %g\n", d, ip);
  d = __builtin_modf (1.0 / (vd * 0.0 + 0.0 == 0.0 ? 0.0 : 1.0), &ip); printf ("modf %g %g\n", d, ip);
  f = __builtin_modff (5.25f, &ipf); printf ("modff %g %g\n", (double) f, (double) ipf);
  l = __builtin_modfl (-7.125L, &ipl); printf ("modfl %Lg %Lg\n", l, ipl);
  l = __builtin_modfl (vl + 0.5L, &ipl); printf ("modfl %Lg %Lg\n", l, ipl);
  return 0;
}
