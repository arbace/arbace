#include <stdarg.h>
#include <stdio.h>
/* c276b: sizeof, alignment and _Generic of va_list, and &ap, as x86-64's ABI gives them (gcc: 24 8 1 1 1, status 0) */
static int f(int n, ...) {
  va_list ap; va_start(ap, n);
  va_list *pp = &ap;
  int g = _Generic(ap, __typeof__(&ap[0]): 1, default: 0);
  int v = va_arg(*pp, int);
  va_end(ap);
  return g * 100 + v;
}
static int p(va_list q) { return _Generic(q, __typeof__(&q[0]): 1, default: 0) + (int)sizeof q; }
static int pp(int n, ...) { va_list ap; va_start(ap, n); int r = p(ap); va_end(ap); return r; }
int main(void) {
  printf("%zu %zu %d %d %d\n", sizeof(va_list), _Alignof(va_list), f(1, 7) == 107, pp(0) == 9, (int)(sizeof(va_list) / sizeof(((va_list *)0)[0][0])));
  return !(sizeof(va_list) == 24 && _Alignof(va_list) == 8 && f(1, 7) == 107 && pp(0) == 9);
}
