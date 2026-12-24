// cpp-abi-2-1224 (a7ac's review): the post merger runs at each nested class and array too, as clang's X86_64ABIInfo::classify
// post-merges each field's record. union { union { long double a; int b; } u; long p[2]; } has an inner X87UP after INTEGER, so it
// is MEMORY, by byval and sret, as clang++ and g++ pass it. It had been {i64, i64}. The same holds through an array of the inner
// union and through a union of a class whose base holds it. Prints f 1 2 3 0 and main 4 5 0 0 for each of the three
extern "C" int printf(const char *, ...);
#define F(...) printf("%s %ld %ld %ld %ld\n", __func__, (long)__VA_ARGS__)
union I { long double a; int b; }; union U { I u; long p[2]; }; union A { I u[1]; long p[2]; }; struct J { I u; }; struct B : J {};
union V { B b; long p[2]; };
U f(U u, long k) { F(u.p[0] & 0xff, u.p[1], k, 0L); U r; r.p[0] = 4; r.p[1] = 5; return r; }
A f(A u, long k) { F(u.p[0] & 0xff, u.p[1], k, 0L); A r; r.p[0] = 4; r.p[1] = 5; return r; }
V g(V u, long k) { F(u.p[0] & 0xff, u.p[1], k, 0L); V r; r.p[0] = 4; r.p[1] = 5; return r; }
int main() { U u; u.p[0] = 1; u.p[1] = 2; U r = f(u, 3); F(r.p[0], r.p[1], 0L, 0L); A a; a.p[0] = 1; a.p[1] = 2; A s = f(a, 3); F(s.p[0], s.p[1], 0L, 0L);
  V v; v.p[0] = 1; v.p[1] = 2; V t = g(v, 3); F(t.p[0], t.p[1], 0L, 0L); }
