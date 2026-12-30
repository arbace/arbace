/* object-shim-va-ptr.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdarg.h>
#include <stdio.h>
double total(const char *, ...), first(char, va_list);
static int seen(char kind, ...) {
  va_list ap;
  va_start(ap, kind);
  int once = (int)first(kind, ap), again = (int)first(kind, ap), taken = va_arg(ap, int);
  va_end(ap);
  return once * 100 + again * 10 + taken;
}
int main(void) {
  printf("%g %g\n", total("il", 3, 4L), total("fifs", 1.5, 2, 0.25, "A"));
  printf("%g\n", total("iiiiiiiffffffffff", 1, 2, 3, 4, 5, 6, 7, 1., 2., 3., 4., 5., 6., 7., 8., 9., 10.));
  printf("%d\n", seen('i', 6));
  return 0;
}
