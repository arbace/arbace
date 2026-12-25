// c-va-align-cx-1224: a class with a float alone in an eightbyte through ...: its four bytes in ci's slot, g++ 15.2's and clang++ 23.1.5's
// output; the lowered C had promoted it to a double, whose lower half va_arg read, 0 for 2.5.
#include <stdarg.h>
#include <stdio.h>
struct S { long a; float b; }; struct T { float x; }; struct U { float x, y, z; }; struct H { char c[3]; }; struct I { long a; short b; };
static void f(int n, ...) {
  va_list ap; va_start(ap, n);
  S s = va_arg(ap, S); T t = va_arg(ap, T); U u = va_arg(ap, U); H h = va_arg(ap, H); I i = va_arg(ap, I); double d = va_arg(ap, double); va_end(ap);
  printf("%ld %g %g %g %g %g %d %d %ld %d %g\n", s.a, s.b, t.x, u.x, u.y, u.z, h.c[0], h.c[2], i.a, i.b, d);
}
int main() { f(0, S{1, 2.5f}, T{3.5f}, U{4.5f, 5.5f, 6.5f}, H{{7, 8, 9}}, I{10, -11}, 12.5); }
