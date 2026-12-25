// cpp-abi-2-1224 (a7ac's review): va_arg of a _Complex float had read the integer save area, where the caller passes the value in an
// SSE register, then was refused by name; read there since c-va-align-cx-1224 (prints 1).
extern "C" int printf(const char *, ...);
#include <stdarg.h>
float f(int n, ...) { va_list a; va_start(a, n); _Complex float c = va_arg(a, _Complex float); va_end(a); return __real__ c; }
int main() { _Complex float c; __real__ c = 1; __imag__ c = 2; printf("%d\n", (int)f(1, c)); }
