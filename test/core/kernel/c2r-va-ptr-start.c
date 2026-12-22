/* va_start and va_copy through a `va_list *` (queue 864, round 15; refused c2r-va before, 818-D5): the pointee written with
   no drop (`p.write(v)`: C's va_start and va_copy end no list), in a variadic definition, whose va_list locals of a taken
   address hold c2r_va's clone from their declaration (rustc's borrowck sees each initialized). A list restarted through the
   pointer after its arguments were read, and copied twice through one from a list read further each time.
   Item 423: every function translated and run as ci runs it, pinned (c2r-sample refused none of it silently):
   c2r-run: equal */
#include <stdarg.h>
#include <stdio.h>

static int twice(int n, ...) {
  va_list ap, *p = &ap;
  va_start(*p, n);
  int s = 0;
  for (int i = 0; i < n; i++) s = s * 10 + va_arg(*p, int);
  va_end(*p);
  va_start(*p, n);
  for (int i = 0; i < n; i++) s = s * 10 + va_arg(ap, int);
  va_end(ap);
  return s;
}

static long copied(int n, ...) {
  va_list ap, bp, *q = &bp;
  va_start(ap, n);
  long first = va_arg(ap, long);
  va_copy(*q, ap);
  long a = va_arg(ap, long), b = va_arg(bp, long);
  va_end(bp);
  va_copy(*q, ap);
  long c = va_arg(*q, long);
  va_end(*q);
  va_end(ap);
  return first * 1000 + a * 100 + b * 10 + c + n * 10000;
}

int main(void) {
  printf("%d\n", twice(3, 1, 2, 3));
  printf("%ld\n", copied(4, 1L, 2L, 3L, 4L));
  return 0;
}
