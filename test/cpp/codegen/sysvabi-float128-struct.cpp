// cpp-abi-2-1224: struct { __float128 v; }: SSE with SSEUP, one vector register, an fp128 in %xmm0 as an argument and a
// result (clang's GetByteVectorType); before, a double and a float, the upper four bytes lost. Prints f 3 4 5 0, main 3 0 0 0
extern "C" int printf(const char *, ...);
#define F(...) printf("%s %ld %ld %ld %ld\n", __func__, (long)__VA_ARGS__)
struct S { __float128 v; };
S f(S s, __float128 q, int k) { F(s.v, (long)q, (long)k, 0L); return s; }
int main() { S s; s.v = 3; s = f(s, 4, 5); F(s.v, 0L, 0L, 0L); }
