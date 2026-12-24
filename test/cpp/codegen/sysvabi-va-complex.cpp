// cpp-abi-2-1224 (a32a's review, x/va): a _Complex double through a call's ellipsis is classified as a fixed parameter of
// its type is, two SSE eightbytes: f(1, c, 3, 4.0) passes two doubles, as clang++ does. Before, it passed [16 x i8], and
// clang's callee read "4 2, 0, 0" for "1 2, 3, 4". The callee reads the parts as two doubles, since va_arg of a _Complex is
// refused by name. Prints f 12 3 4 0
extern "C" int printf(const char *, ...);
#define F(...) printf("%s %ld %ld %ld %ld\n", __func__, (long)__VA_ARGS__)
#include <stdarg.h>
int f(int n, ...) { va_list a; va_start(a, n); double re = va_arg(a, double), im = va_arg(a, double); int k = va_arg(a, int); double d = va_arg(a, double); va_end(a); F((long)re * 10 + (long)im, (long)k, (long)d, 0L); return 1; }
int main() { _Complex double c; __real__ c = 1; __imag__ c = 2; f(1, c, 3, 4.0); }
