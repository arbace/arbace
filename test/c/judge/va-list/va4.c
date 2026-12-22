#include <stdarg.h>
static int vsum(int n, va_list ap) {
  va_list aq; va_copy(aq, ap);
  int s = 0; for (int i = 0; i < n; i++) s += va_arg(aq, int);
  va_end(aq);
  int t = 0; for (int i = 0; i < n; i++) t += va_arg(ap, int);
  return s * 100 + t;
}
static void cp(va_list d, va_list s) { va_copy(d, s); }
static int sum(int n, ...) { va_list ap; va_start(ap, n); int r = vsum(n, ap); va_end(ap); return r; }
static int sum2(int n, ...) { va_list ap, aq; va_start(ap, n); cp(aq, ap); int s = 0; for (int i = 0; i < n; i++) s += va_arg(aq, int); va_end(aq); va_end(ap); return s; }
int main(void) { return sum2(2, 4, 5) != 9; }
