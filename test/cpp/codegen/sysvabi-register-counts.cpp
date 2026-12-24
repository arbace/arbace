// cpp-abi-2-1224: a __float128 takes an SSE register and a long double none, so after five longs a one-long class is in
// the sixth integer register (%r9), not on the stack. Prints f 6 6 7 17, main 7 0 0 0
extern "C" int printf(const char *, ...);
#define F(...) printf("%s %ld %ld %ld %ld\n", __func__, (long)__VA_ARGS__)
struct P { long x; }; struct Q { double x; };
long f(long a, long b, long c, long d, long e, __float128 q, P p, long double l, Q r) { F(a + e, (long)q, p.x, (long)l + (long)r.x); return p.x; }
int main() { P p; p.x = 7; Q r; r.x = 9; long k = f(1, 2, 3, 4, 5, 6, p, 8, r); F(k, 0L, 0L, 0L); }
