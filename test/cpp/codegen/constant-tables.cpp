// Constexpr arrays, class objects and pointers read in template arguments and array bounds; a bound that calls a function template.
extern "C" int printf(const char *, ...);
#define P(...) printf("%d ", (int)(__VA_ARGS__))
template <class T, class U> constexpr bool same = false; template <class T> constexpr bool same<T, T> = true;
template <int... N> struct il { static constexpr int n = sizeof...(N); static constexpr int s = (0 + ... + N); };
template <class... T> struct TL { static constexpr int n = sizeof...(T); };
namespace rl4 {
struct S { int a[2]; int b; }; constexpr S s = {{1, 2}, 3}; template <int N> int f() { return N; } int c[s.b]; int d[s.a[1]]; template <class T> struct W { static constexpr T v[] = {5, 6}; static constexpr T u = v[1]; int z[v[0]]; }; void run() { P(sizeof c); P(sizeof d); P(f<s.b>()); P(f<s.a[0]>()); P(W<int>::u); P(f<W<int>::v[0]>()); P(sizeof(W<char>)); printf("\n"); }
}
namespace rm2 {
constexpr int k[] = {7, 8, 9}; constexpr const int *p = k + 1; constexpr const int *e = k + 3; struct R { const int *b, *e; }; constexpr R r = {k, k + 3}; constexpr int sm(const int *b, const int *e) { int s = 0; for (; b != e; ++b) s += *b; return s; } constexpr int s1 = sm(k, k + 3); template <int N> int f() { return N; } constexpr int s2 = sm(r.b, r.e); void run() { P(f<sm(k, k + 2)>()); P(s1); P(s2); P(*p); P(e - p); P(f<p[1]>()); printf("\n"); }
}
namespace rm3 {
struct S { int a[2]; int b; constexpr S(int x) : a{x, x + 1}, b(x * 2) {} constexpr int g() const { return a[0] + b; } }; template <int N> int f() { return N; } template <class T, int N> int h() { constexpr T l[] = {4, 5, N}; constexpr S s(N); static constexpr int m[2][2] = {{1, 2}, {3, N}}; int z[s.g()]; return il<l[1], l[2]>::s * 10 + f<s.a[1]>() + f<m[1][1]>() + sizeof z / 4; } void run() { constexpr S s{3}; P(f<s.b>()); P(f<s.g()>()); P((h<int, 3>())); P((h<char, 7>())); constexpr char t[] = "abc"; P(f<t[1]>()); static constexpr int k[] = {7, 8}; constexpr const int *p = k + 1; P(*p); P(p - k); constexpr bool q = &k[0] == k; P(q); constexpr bool q2 = &k[1] == k + 1 && k != k + 1; P(q2); constexpr long df = &k[1] - &k[0]; P(df); printf("\n"); }
}
namespace rn5 {
template <int N> int f() { return N; } struct S { int a[2]; int b; constexpr S(int x) : a{x, x + 1}, b(x * 2) {} constexpr int g() const { return a[0] + b; } }; template <class T, int N> int h() { constexpr T l[] = {4, 5, N}; constexpr S s(N); static constexpr int m[2][2] = {{1, 2}, {3, N}}; int z[s.g()]; return il<l[1], l[2]>::s * 10 + f<s.a[1]>() + f<m[1][1]>() + sizeof z / 4; } void run() { P((h<int, 3>())); P((h<char, 7>())); printf("\n"); }
}
namespace rp1 {
constexpr double dd = 2.5; constexpr float ff[] = {1.5f, 2.5f}; constexpr const char *msg = "hello"; constexpr const char *ms[] = {"ab", "cde"}; constexpr int len(const char *s) { int n = 0; while (*s++) n++; return n; } template <int N> int f() { return N; } struct T { const char *n; int v; }; constexpr T ts[] = {{"one", 1}, {"three", 3}}; constexpr int find(int v) { for (auto &t : ts) if (t.v == v) return len(t.n); return -1; } static_assert(find(3) == 5); void run() { P(f<(int)(dd * 2)>()); P(f<(int)(ff[1] * 4)>()); P(f<len(msg)>()); P(f<len(ms[1])>()); P(f<msg[1]>()); P(f<find(3)>()); P(f<find(7)>()); P(f<len(ts[0].n) + ts[1].v>()); constexpr int z = find(1); P(z); printf("\n"); }
}
namespace rg1 {
template <class T> constexpr int sq(T t) { return t * t; } template <class... T> constexpr int cs(T... t) { return (0 + ... + t); } struct R { int k; constexpr int g() const { return k + 1; } }; constexpr R rr{4}; template <int... N> constexpr int f(il<N...>) { return il<cs(N...)>::s * 100 + il<sq(N)...>::s; } template <class T> constexpr int g() { return il<sq(sizeof(T)), sq<int>(3), rr.g(), R{6}.g(), rr.k>::s; } void run() { P(f(il<1, 2, 3>())); P(g<int>()); P(il<sq(3)>::s); P(il<cs(1, 2, 3), (sq(2) + 1)>::s); printf("\n"); }
}
namespace rj1 {
struct F { struct N { static constexpr int c = 4; int m; }; }; template <class T> struct G { static constexpr int c = sizeof(T); static constexpr int f(int x) { return x + c; } }; template <int N> struct H { static constexpr int v = N; };
template <class T> constexpr int sq(T t) { return t * t; } template <class T, class... U> struct A { T a[G<T>::c]; T b[sq(sizeof(T)) + sizeof...(U)]; static int s[sq(2)][H<sq(2)>::v]; T e[sizeof...(U) ? sq(3) : 1]; }; template <class T, class... U> int A<T, U...>::s[sq(2)][H<sq(2)>::v];
int a[F::N::c]; constexpr int k[] = {1, 2, 3}; int b[k[2]]; int c[G<int>::f(2)]; int d[(sq(2), 3)]; int *n = new int[]{1, 2}; int *n3 = new int[sq(2)]{5, 6}; using AT = int[sq(3)]; int fn(int (&x)[sq(3)]) { return sizeof x; }
void run() { P(sizeof a / 4); P(sizeof b / 4); P(sizeof c / 4); P(sizeof d / 4); P(n[1]); P(n3[1] + n3[3]); P(sizeof(AT)); AT at; P(fn(at)); P(sizeof(A<int, char>)); P(sizeof(A<int>::s)); printf("\n"); }
}
namespace ri1 {
template <class T> constexpr int sq(T t) { return t * t; } struct B { int x : sq(2); int y : sq(2) + 1; enum { e = sq(5) }; }; enum E { E0 = sq(3), E1, E2 = sq(E1) }; template <int N> struct A { enum { v = sq(N) + 1 }; int bf : sq(N); }; void run() { P(B::e); P(sizeof(B)); P(E1); P(E2); P(A<4>::v); A<2> x; x.bf = 7; P(x.bf); switch (16) { case sq(4): P(1); } printf("\n"); }
}
namespace ra4 {
template <int... N> constexpr int f(il<N...>) { return il<(N + ... + 1)>::s + il<sizeof((N + ...))>::s; } void run() { P(f(il<3, 5, 7>())); printf("\n"); }
}
int main() { rl4::run(); rm2::run(); rm3::run(); rn5::run(); rp1::run(); rg1::run(); rj1::run(); ri1::run(); ra4::run(); }
