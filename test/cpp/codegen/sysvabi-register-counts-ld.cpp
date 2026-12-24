// cpp-abi-2-1224: a long double on the stack takes no integer register, so after five longs and it a one-long class is
// in %r9. Prints f 6 6 7 0, main 7 0 0 0
extern "C" int printf(const char *, ...);
#define F(...) printf("%s %ld %ld %ld %ld\n", __func__, (long)__VA_ARGS__)
struct P { long x; };
long f(long a, long b, long c, long d, long e, long double l, P p) { F(a + e, (long)l, p.x, 0L); return p.x; }
int main() { P p; p.x = 7; long k = f(1, 2, 3, 4, 5, 6, p); F(k, 0L, 0L, 0L); }
