// cpp-abi-2-1224: a _Complex float argument and result, one SSE eightbyte (the SysV x86-64 psABI §3.2.3, as a class of two
// floats; clang's <2 x float> in %xmm0), not an array of bytes in integer registers. Prints f 3 4 5 0, main 3 4 0 0
extern "C" int printf(const char *, ...);
#define F(...) printf("%s %ld %ld %ld %ld\n", __func__, (long)__VA_ARGS__)

_Complex float f(_Complex float c, float d) { F(__real__ c, (long)__imag__ c, (long)d, 0L); return c; }
int main() { _Complex float c; __real__ c = 3; __imag__ c = 4; c = f(c, 5); F(__real__ c, (long)__imag__ c, 0L, 0L); }
