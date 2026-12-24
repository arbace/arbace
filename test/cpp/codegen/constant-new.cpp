// cpp-loud-1224: new, delete and the destructors of locals, temporaries, arrays and members in constant expressions ([expr.const])
extern "C" int printf(const char *, ...);
#define P(...) printf("%d %d %d %d\n", __VA_ARGS__)
namespace ie2 {
constexpr bool f(int k) { int *p = new int(4); int r = *p; delete p; return r == k; } template <int N> int t() { if constexpr (f(N)) return 1; else return 2; } template <int N> int u() { if constexpr (int *p = new int(N); true) return 5; } void run() { P(t<4>(), t<5>(), 0, 0); if constexpr ([] { int *p = new int(7); bool b = *p == 7; delete p; return b; }()) P(8, 0, 0, 0); }
}
namespace ig1 {
template <class T> struct V { T *p; int n; constexpr V(int n) : p(new T[n]{}), n(n) {} constexpr ~V() { delete[] p; } constexpr T &operator[](int i) { return p[i]; } }; constexpr int s(int n) { V<int> v(n); for (int i = 0; i < n; i++) v[i] = i * i; int r = 0; for (int i = 0; i < n; i++) r += v[i]; return r; } void run() { static_assert(s(3) == 5); P(0, 0, 0, 0); }
}
namespace ig2 {
constexpr int s(int n) { int *p = new int[n]{}; p[1] = 4; int r = p[1] + p[0]; delete[] p; return r; } void run() { int a[s(4)]; static_assert(s(3) == 4); P((int)sizeof a, 0, 0, 0); }
}
namespace ih1 {
struct T { int *p; int k; constexpr T(int *p, int k) : p(p), k(k) {} constexpr ~T() { *p = *p * 10 + k; } }; constexpr int f() { int n = 0; T(&n, 1); { T a(&n, 2); T b(&n, 3); } T t[2] = {{&n, 4}, {&n, 5}}; return n; } constexpr int g() { int n = 0; { const T &r = T(&n, 6); n = 7; } for (int i = 0; i < 3; i++) { T c(&n, i); if (i == 1) continue; if (i == 2) break; } return n; } template <int N> int t() { if constexpr (N == f()) return 1; else return 0; } constexpr int a = f(); void run() { P(a, t<132>(), t<1>(), g()); constexpr int b = g(); int z[g() / 100]; P(b, (int)sizeof z / 4, 0, 0); int c = f(); P(c, 0, 0, 0); }
}
namespace ii1 {
struct T { int *p; int k; constexpr T(int *p, int k) : p(p), k(k) {} constexpr T(const T &o) : p(o.p), k(o.k + 5) {} constexpr ~T() { *p = *p * 10 + k; } constexpr int v() const { return k; } }; constexpr int by(T t, int) { return t.k; } constexpr T mk(int *p) { return T(p, 1); } struct H { T a, b; constexpr H(int *p) : a(p, 1), b(p, 2) {} }; struct E : T { T m; constexpr E(int *p) : T(p, 3), m(p, 4) {} constexpr ~E() { *p = *p * 10 + 9; } }; constexpr int f1() { int n = 0; T a(&n, 1); by(a, 0); return n; } constexpr int f2() { int n = 0; mk(&n); return n * 10 + T(&n, 3).v(); } constexpr int f3() { int n = 0; { H h(&n); E e(&n); } return n; } constexpr int f4() { int n = 0; T(&n, 2); T(&n, 3); n = n * 10 + 4; return n; } constexpr int f5() { int n = 0; T *t = new T[2]{{&n, 1}, {&n, 2}}; delete[] t; return n; } constexpr int f6() { int n = 5; int r = (T(&n, 1), n) + (T(&n, 2).k ? n : 0); return r * 1000 + n; } template <int N> struct I { static constexpr int v = N; }; void run() { P(I<f1()>::v, I<f2()>::v, I<f3()>::v, I<f4()>::v); P(I<f5()>::v, I<f6()>::v, 0, 0); if constexpr (f3() == 94321) P(1, 0, 0, 0); else P(2, 0, 0, 0); }
}
namespace ij1 {
template <int N> struct I { static constexpr int v = N; };
struct T { int *p; int k; constexpr T(int *p, int k) : p(p), k(k) {} }; constexpr int f6() { int n = 5; return T(&n, 2).k ? n : 0; } void run() { P(I<f6()>::v, 0, 0, 0); }
}
namespace ij2 {
template <int N> struct I { static constexpr int v = N; };
constexpr int f6() { int n = 5; int r = (n = 3, n); return r; } void run() { P(I<f6()>::v, 0, 0, 0); }
}
namespace ij3 {
template <int N> struct I { static constexpr int v = N; };
constexpr int inc(int *p) { return ++*p; } constexpr int srt() { int c[3] = {1, 2, 3}; inc(c); return c[0]; } void run() { P(I<srt()>::v, 0, 0, 0); }
}
int main() { ie2::run(); ig1::run(); ig2::run(); ih1::run(); ii1::run(); ij1::run(); ij2::run(); ij3::run(); }
