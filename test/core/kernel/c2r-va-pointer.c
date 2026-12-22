/* A va_list behind a pointer (queue 818, 818-D5): a `va_list *` parameter or local is a *mut core::ffi::VaList, the address
   of a va_list object its &raw mut, va_arg through it the pointee's next_arg (the caller's list advanced, as C shares it), a
   null pointer tested, another pointer converted to it as C converts (pr64979's `(va_list *) (void *) &ap`).
   Item 423: every function translated and run as ci runs it, pinned (c2r-sample refused none of it silently):
   c2r-run: equal */
#include <stdarg.h>
#include <stdio.h>

static long sum(int n, va_list *ap) {
  long s = 0;
  if (!ap) return -1;
  for (int i = 0; i < n; i++) s = s * 10 + va_arg(*ap, int);
  return s;
}
static double half(va_list *ap) { return va_arg(*ap, double) / 2; }

static long first(int n, ...) {
  va_list ap;
  va_start(ap, n);
  long a = sum(n, &ap);
  va_list *q = &ap;
  double h = half(q);
  long b = va_arg(ap, long);
  long c = sum(1, (va_list *)(n > 0 ? (void *)&ap : (void *)0));
  long d = sum(1, (va_list *)0);
  va_end(ap);
  return a * 1000 + (long)(h * 4) * 100 + b * 10 + c + d;
}

int main(void) {
  printf("%ld\n", first(3, 1, 2, 3, 2.5, 7L, 4));
  printf("%ld\n", first(1, 9, 0.5, 3L, 6));
  return 0;
}
