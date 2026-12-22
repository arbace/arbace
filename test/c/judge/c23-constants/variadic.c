#include <stdarg.h>
#define T true
#define N nullptr
int f(int n, ...) { va_list ap; va_start(ap, n); int a = va_arg(ap, int); void *p = va_arg(ap, void *); char *c = va_arg(ap, char *); int b = va_arg(ap, int); va_end(ap); return (a != 1) + (p != 0) * 2 + (c != 0) * 4 + (b != 9) * 8; }
int main(void) { return f(1, T, N, nullptr, 9); }
