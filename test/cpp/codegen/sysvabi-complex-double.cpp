// cpp-abi-2-1224: a _Complex double argument and result, two SSE eightbytes (%xmm0 and %xmm1; clang's two doubles and
// { double, double }). Prints f 3 4 5 0, main 3 4 0 0
extern "C" int printf(const char *, ...);
#define F(...) printf("%s %ld %ld %ld %ld\n", __func__, (long)__VA_ARGS__)

_Complex double f(_Complex double c, double d) { F(__real__ c, (long)__imag__ c, (long)d, 0L); return c; }
int main() { _Complex double c; __real__ c = 3; __imag__ c = 4; c = f(c, 5); F(__real__ c, (long)__imag__ c, 0L, 0L); }
