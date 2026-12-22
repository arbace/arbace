#include <stdarg.h>
int g(int a) { return a; }
int f(int n, ...) { va_list ap; va_start(ap, n); int (*p)(int) = va_arg(ap, int (*)(int)); int (*q)[2] = va_arg(ap, int (*)[2]); va_end(ap); return p(0) + (*q)[1]; }
int main(void) { int a[2] = {1, 0}; return f(1, g, &a); }
