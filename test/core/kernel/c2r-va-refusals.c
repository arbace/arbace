/* What c2r still refuses of va_list (queue 818, 818-D4 and D5), each function classed c2r-va by its construct: va_start
   through a `va_list *` (an assignment through the pointer drops the VaList there), a va_list in a structure, in a static
   (Rust's VaList is no `void *` object: its layout is the target's va_list), and va_arg of a type C's default promotions
   make undefined (char, short, float: never taken here). */
#include <stdarg.h>
#include <stdio.h>

struct holder { va_list ap; };
static va_list kept;

static int pointed(int n, ...) {
  va_list ap, *p = &ap;
  va_start(*p, n);
  int s = 0;
  for (int i = 0; i < n; i++) s += va_arg(*p, int);
  va_end(*p);
  return s;
}
static int held(int n, ...) {
  struct holder h;
  va_start(h.ap, n);
  int s = 0;
  for (int i = 0; i < n; i++) s += va_arg(h.ap, int);
  va_end(h.ap);
  return s;
}
static int statik(int n, ...) {
  va_start(kept, n);
  int s = 0;
  for (int i = 0; i < n; i++) s += va_arg(kept, int);
  va_end(kept);
  return s;
}
static int narrow(int n, ...) {
  va_list ap;
  va_start(ap, n);
  int s = va_arg(ap, int);
  if (n < 0) s += va_arg(ap, char) + va_arg(ap, short) + (int)va_arg(ap, float);
  va_end(ap);
  return s;
}

int main(void) {
  printf("%d %d %d %d\n", pointed(2, 1, 2), held(2, 3, 4), statik(2, 5, 6), narrow(1, 7));
  return 0;
}
