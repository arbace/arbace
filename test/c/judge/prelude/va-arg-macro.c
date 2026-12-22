#include <stdarg.h>
#define VA(ap, t) va_arg(ap, t); int z = 0
int f(int n, ...) { va_list ap; va_start(ap, n); int x = VA(ap, int); va_end(ap); return x + z; }
int main(void) { return f(1, 0); }
