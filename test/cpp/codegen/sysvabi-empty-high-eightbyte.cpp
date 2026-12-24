// cpp-abi-2-1224: a class of 16 bytes whose second eightbyte is padding alone, alignas(16): that eightbyte takes no register
// (clang's NoClass high part), so the double after an alignas(16) int is in %xmm0, not %xmm1. Prints f 3 4 5 6, main 3 0 0 0
extern "C" int printf(const char *, ...);
#define F(...) printf("%s %ld %ld %ld %ld\n", __func__, (long)__VA_ARGS__)
struct U { alignas(16) int v; }; struct W { alignas(16) float v; };
U f(U u, double d, W w, float e) { F(u.v, (long)d, (long)w.v, (long)e); return u; }
int main() { U u; u.v = 3; W w; w.v = 5; u = f(u, 4, w, 6); F(u.v, 0L, 0L, 0L); }
