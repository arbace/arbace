// Static objects of bit-fields and pointers to members, read by an earlier initializer: constant initialization.
extern "C" int printf(const char *, ...);
#define P(...) printf("%d ", (int)(__VA_ARGS__))
#define P4(...) printf("%d %d %d %d\n", __VA_ARGS__)
template <int... N> struct il { static constexpr int n = sizeof...(N); static constexpr int s = (0 + ... + N); };
template <class... T> struct TL { static constexpr int n = sizeof...(T); };
namespace vrjm6 {
template<int... N> struct il { static constexpr int s = (0 + ... + N); };
struct K { int a, n; }; struct E { E(); }; int seen; E e0; struct S { int b : 5; int K::*m; }; extern S s; S s = {1, &K::n}; E::E() { seen = s.b * 10 + (s.m == &K::n); } void run() { P4(seen, s.b, 0, 0); }
}
namespace vbk1 {
struct K { int a, n; int f(int x) { return x + n; } virtual int v() { return 3; } int g() const { return 4; } }; struct E { E(); }; int seen, seen2, seen3; E e0; struct S { int b : 5; int K::*m; }; struct T { int (K::*f)(int); int (K::*v)(); int x; int (K::*n)(); }; struct U { S s[2]; unsigned c : 3, : 2, d : 6; const char *p; int K::*q; }; extern S s; extern T t; extern U u; extern int (K::*gp)(int); S s = {-3, &K::n}; T t = {&K::f, &K::v, 9}; U u = {{{1, &K::a}, {2, 0}}, 5, 33, "ab", &K::n}; int (K::*gp)(int) = &K::f; int arr[2]; E::E() { K k; k.a = 5; k.n = 6; seen = s.b * 10 + (s.m == &K::n); seen2 = (k.*t.f)(1) * 100 + (k.*t.v)() * 10 + t.x + (t.n == nullptr); seen3 = u.s[0].b + u.s[1].b * 10 + u.c * 100 + u.d * 1000 + (u.p[1] == 98) + (u.s[1].m == nullptr) + k.*u.q; arr[0] = (k.*gp)(2); } void run() { P4(seen, seen2, seen3, arr[0]); K k; k.n = 7; P4(s.b, (k.*t.f)(1), (k.*t.v)(), u.d); }
}
int main() { vrjm6::run(); vbk1::run(); }
