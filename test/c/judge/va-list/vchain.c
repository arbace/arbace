#include <stdarg.h>
#include <stdio.h>
/* c276b: a va_list given to a function is the caller's (x86-64): the callee's va_arg advances it (gcc: "1 2 3 | 4", status 0) */
static int take(va_list ap) { return va_arg(ap, int); }
static int run(int n, ...) {
  va_list ap; va_start(ap, n);
  int a = take(ap), b = take(ap), c = take(ap);
  int d = va_arg(ap, int);
  va_end(ap);
  printf("%d %d %d | %d\n", a, b, c, d);
  return a == 1 && b == 2 && c == 3 && d == 4;
}
static int vs(char *buf, const char *fmt, ...) { va_list ap; va_start(ap, fmt); int r = vsnprintf(buf, 64, fmt, ap); va_end(ap); return r; }
int main(void) {
  char b[64];
  int r = vs(b, "%d-%s-%g", 5, "x", 2.5);
  printf("%s %d\n", b, r);
  return !(run(4, 1, 2, 3, 4) && r == 7);
}
