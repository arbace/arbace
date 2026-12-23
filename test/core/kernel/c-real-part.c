/* GNU's __real__ and __imag__ of a real operand: itself, and 0 of its type with the operand evaluated (doc/core/SPEC.md §15.25;
   gcc 15.2's; a store to one is left out: ci refuses it by name). Control imag-effect. Arbace's own, EPL-1.0. */
#include <stdio.h>
static int n;
static int tick(int x) { n++; return x; }
static double dt(double x) { n += 10; return x; }
int main(void)
{
  int i = 3, v[3] = {1, 2, 3}, *p = v; double d = 2.5; float f = 1.5f; long double l = 4.25L; unsigned char c = 200;
  int a = __real__ i, b = __imag__ i, e = __real__ tick(7), h = __imag__ tick(8);
  double x = __real__ dt(1.25), y = __imag__ dt(2.0);
  printf("%d %d %d %d %g %g %d\n", a, b, e, h, x, y, n);
  int j = __imag__ *p++, m = __real__ *p++;
  printf("%d %d %d %d %d\n", j, m, (int)(p - v), i, v[2]);
  printf("%g %g %g %g %g %d %d\n", __real__ d + __imag__ d, (double) __real__ f, (double) __imag__ f, (double) __real__ l, (double) __imag__ l, __real__ c, __imag__ c);
  printf("%zu %zu %zu %d\n", sizeof __imag__ c, sizeof __real__ d, sizeof __imag__ f, (__imag__ tick(1), n));
  return 0;
}
