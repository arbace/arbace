// cpp-abi-2-1224: union { long double a; struct { int i; float f; double d; } p; }: X87UP merged with SSE in the second
// eightbyte is MEMORY (§3.2.3 rule (c) of merging, as clang's merge: X87, X87UP or COMPLEX_X87 against any but INTEGER), so
// byval and sret; before, an INTEGER and an SSE register. Prints f 3 4 5 6, main 4 0 0 0
extern "C" int printf(const char *, ...);
#define F(...) printf("%s %ld %ld %ld %ld\n", __func__, (long)__VA_ARGS__)
struct P { int i; float f; double d; }; union U { long double a; P p; };
U f(U u, long k) { F((long)u.p.i, (long)u.p.f, (long)u.p.d, k); U r; r.p.i = u.p.i + 1; r.p.f = 0; r.p.d = 0; return r; }
int main() { U u; u.p.i = 3; u.p.f = 4; u.p.d = 5; U r = f(u, 6); F((long)r.p.i, 0L, 0L, 0L); }
