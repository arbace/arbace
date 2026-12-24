// cpp-abi-2-1224: struct { long double v; }, X87 with X87UP: in memory as an argument, in %st0 as a result (an x86_fp80;
// before, by sret); a long double beside an int, one aligned 16, an array of one long double. Prints f 3 4 5 14, main 3 0 0 0
extern "C" int printf(const char *, ...);
#define F(...) printf("%s %ld %ld %ld %ld\n", __func__, (long)__VA_ARGS__)
struct S { long double v; }; struct T { long double v; int k; }; struct U { alignas(16) int v; }; struct V { long double v[1]; };
S f(S s, T t, U u, V v, long double q, int k) { F(s.v, (long)t.k, (long)u.v, (long)v.v[0] + k); return s; }
int main() { S s; s.v = 3; T t; t.v = 1; t.k = 4; U u; u.v = 5; V v; v.v[0] = 6; s = f(s, t, u, v, 7, 8); F(s.v, 0L, 0L, 0L); }
