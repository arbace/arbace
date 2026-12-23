#include <stdarg.h>
static int f(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
static int v(int n, ...) { va_list a; va_start(a, n); int *q = va_arg(a, int *); int x = *q; int *r = va_arg(a, int *); int k = f(q, &r); va_end(a); return k + x * 0; }
static int g(int n, ...) { va_list a; va_start(a, n); int r = f(va_arg(a, int *), &(int *){va_arg(a, int *)}); va_end(a); return r; }
int main(void) { int x = 1, y = 1; int a = v(2, &x, &x); int b = g(2, &y, &y); return a != 19 || (b != 19); }
