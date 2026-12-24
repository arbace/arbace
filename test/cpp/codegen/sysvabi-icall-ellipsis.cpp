// cpp-abi-2-1224 (a7ac's review): the arguments a call through a pointer to function passes through its ellipsis are those of a
// direct call (sema's ellipsis-init): a trivially copyable class by value, classified as a parameter of its type, and a float
// promoted to double, a char to int. Before, the class crashed the code generator ("llvm print: value: nil"), and the float
// was passed as a float. Prints g 3 7 and g 9 1
extern "C" int printf(const char *, ...);
#define F(...) printf("%s %ld %ld %ld %ld\n", __func__, (long)__VA_ARGS__)
#include <stdarg.h>
struct T { alignas(16) int v; };
void g(int n, ...) { va_list ap; va_start(ap, n); if (n) { double d = va_arg(ap, double); int c = va_arg(ap, int); printf("g %d %d\n", (int)(d * 2), c); } else { int t = va_arg(ap, int); int c = va_arg(ap, int); printf("g %d %d\n", t, c); } va_end(ap); }
int main() { void (*p)(int, ...) = g; float f = 1.5f; char ch = 7; p(1, f, ch); T t; t.v = 9; p(0, t, 1); }
