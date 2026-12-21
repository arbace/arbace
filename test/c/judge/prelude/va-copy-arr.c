#include <stdarg.h>
#define CP(d, s) (va_copy(d, s), 1)
struct h { va_list ap; };
static int f(int n, ...) { va_list ap; struct h h; va_start(ap, n); int k = CP(h.ap, ap); int y = va_arg(h.ap, int); va_end(ap); return y - 4 + k - 1; }
int main(void) { return f(1, 4); }
