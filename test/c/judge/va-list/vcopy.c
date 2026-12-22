#include <stdarg.h>
/* c276b: va_copy from a parameter, into a member of a struct, and through a va_list *; va_copy's copy independent of its source */
struct S { int k; va_list a; };
static int sum(int n, va_list *pa) { int s = 0; for (int i = 0; i < n; i++) s += va_arg(*pa, int); return s; }
static int g(int n, va_list ap) {
  struct S s; va_copy(s.a, ap);
  int x = sum(n, &s.a);
  va_end(s.a);
  va_list c; va_copy(c, ap);
  int y = va_arg(c, int); va_end(c);
  int z = va_arg(ap, int);
  return x * 100 + y * 10 + z;
}
static int h(int n, ...) { va_list ap; va_start(ap, n); int r = g(n, ap); va_end(ap); return r; }
int main(void) { return h(3, 1, 2, 3) != 611; }
