// c-va-align-cx-1224: the invoker of a variadic lambda cannot pass its arguments on: refused, as clang++ refuses it and g++ does
#include <stdarg.h>
#include <stdio.h>
int main() { int (*g)(int, ...) = [](int n, ...) { va_list ap; va_start(ap, n); int r = va_arg(ap, int); va_end(ap); return r + n; }; printf("%d\n", g(1, 2)); }
