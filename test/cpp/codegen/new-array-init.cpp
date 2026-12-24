// An array new's initializer: its bound deduced, a string literal, a parenthesized list.
extern "C" int printf(const char *, ...);
#define P(...) printf("%d ", (int)(__VA_ARGS__))
template <class T, class U> constexpr bool same = false; template <class T> constexpr bool same<T, T> = true;
template <int... N> struct il { static constexpr int n = sizeof...(N); static constexpr int s = (0 + ... + N); };
template <class... T> struct TL { static constexpr int n = sizeof...(T); };
namespace na1 {
int *n = new int[]{1, 2}; struct S { int a; S(int x) : a(x) {} S() : a(9) {} ~S() { printf("~%d ", a); } }; void run() { P(n[1]); auto *p = new char[]{"abc"}; P(p[2]); auto *q = new S[]{1, 2, 3}; P(q[2].a); delete[] q; delete[] n; delete[] p; auto *r = new int[][2]{{1, 2}, {3, 4}, {5}}; P(r[2][0] + r[2][1]); delete[] r; printf("\n"); }
}
namespace na2 {
template <class... A> int g(A... a) { int *p = new int[]{a...}; int s = 0; for (unsigned i = 0; i < sizeof...(A); i++) s = s * 10 + p[i]; delete[] p; return s; } void run() { P(g(1, 2, 3)); auto *q = new int[]{4, 5}; P(q[1]); delete[] q; printf("\n"); }
}
namespace nc1 {
void run() { auto *p = new char[]{"abc"}; P(p[2]); delete[] p; auto *q = new char[4]{"abc"}; P(q[2]); auto *r = new char[8]("abc"); P(r[2] + r[6]); printf("\n"); }
}
namespace nc5 {
struct A { int x, y; }; void run() { A z{5, 6}; auto *a = new A[]{{1, 2}, z, {3}}; P(a[1].y); P(a[2].x + a[2].y); delete[] a; const char **s = new const char *[]{"x", "yz"}; P(s[1][1]); auto *c = new char[]("abcd"); P(c[3]); printf("\n"); }
}
namespace nd1 {
struct S { int a, b; S(int x) : a(x), b(1) {} S() : a(9), b(8) {} }; struct A { int x, y; }; void run() { auto *p = new int[4](1, 2); P(p[0]); P(p[1]); P(p[3]); auto *q = new S[3](4, S(5)); P(q[0].a); P(q[1].a); P(q[2].a + q[2].b); auto *w = new wchar_t[](L"xy"); P(w[1]); P(w[2]); auto *u = new char8_t[6]{u8"hi"}; P(u[1]); P(u[5]); int n = 5; auto *r = new int[n](1, 2, 3); P(r[2]); P(r[4]); auto *o = new int[1](7); P(o[0]); auto *z = new int[3](); P(z[2]); auto *zz = new S[2](); P(zz[1].a); auto *a = new A[2](A{1, 2}); P(a[0].y); P(a[1].y); auto *c = new const char[]("q"); P(c[0]); printf("\n"); }
}
int main() { na1::run(); na2::run(); nc1::run(); nc5::run(); nd1::run(); }
