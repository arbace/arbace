// cpp-abi-2-1224: a _Complex long double, COMPLEX_X87: as an argument in memory (byval, aligned 16), as a result in %st0
// and %st1 ({ x86_fp80, x86_fp80 }). Prints f 3 4 5 0, main 3 4 0 0
extern "C" int printf(const char *, ...);
#define F(...) printf("%s %ld %ld %ld %ld\n", __func__, (long)__VA_ARGS__)

_Complex long double f(_Complex long double c, double d) { F(__real__ c, (long)__imag__ c, (long)d, 0L); return c; }
int main() { _Complex long double c; __real__ c = 3; __imag__ c = 4; c = f(c, 5); F(__real__ c, (long)__imag__ c, 0L, 0L); }
