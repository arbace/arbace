// cpp-diff-1223: a temporary lives as long as the reference, the aggregate or the list that extends it, a static one for the program; a static array is destroyed
#include <initializer_list>
#include <cstdio>
namespace da3 {
extern "C" int printf(const char *, ...);
struct K { int v; K(int a) : v(a) { printf("K%d ", v); } K(const K &o) : v(o.v) { printf("C%d ", v); } K(K &&o) : v(o.v) { o.v = -1; printf("M%d ", v); } ~K() { printf("~%d ", v); v = 9999; } K &operator=(const K &o) { v = o.v; printf("=%d ", v); return *this; } int g(int a) const { return v * 10 + a; } };
static int o(int x) { printf("o%d ", x); return x; }
template <int N> static int f(int a) { static K s(N); static const K &r = K(a); return s.g(a) + r.g(N); }
static int g(int a) { static const K &r = K(a); static K &&q = K(a + 1); return r.g(1) + q.g(2); }
int run() { int a = f<3>(5), b = f<3>(6); printf("%d %d\n", a, b); a = g(7); b = g(8); printf("%d %d\n", a, b); return 0; }
}
namespace da4 {
extern "C" int printf(const char *, ...);
struct K { int v; K(int a) : v(a) { printf("K%d ", v); } K(const K &o) : v(o.v) { printf("C%d ", v); } K(K &&o) : v(o.v) { o.v = -1; printf("M%d ", v); } ~K() { printf("~%d ", v); v = 9999; } K &operator=(const K &o) { v = o.v; printf("=%d ", v); return *this; } int g(int a) const { return v * 10 + a; } };
static int o(int x) { printf("o%d ", x); return x; }
int run() { int i = o(3); { const K &k = i > 5 ? K{1} : K{2}; printf("in%d ", k.v); } printf("\n"); { K y(4); const K &z = i > 1 ? y : K{5}; printf("in%d ", z.v); K c = i > 5 ? K(6) : y; } printf("\n");
 for (K k : {K(1), K{2}}) { if (k.g(1) & 1) continue; K q(3); } printf("\n"); for (K k : {K(1), K{2}}) { if (k.v == 2) break; K q(3); } printf("\n"); return 0; }
}
namespace da5 {
extern "C" int printf(const char *, ...);
struct K { int v; K(int a) : v(a) { printf("K%d ", v); } K(const K &o) : v(o.v) { printf("C%d ", v); } K(K &&o) : v(o.v) { o.v = -1; printf("M%d ", v); } ~K() { printf("~%d ", v); v = 9999; } K &operator=(const K &o) { v = o.v; printf("=%d ", v); return *this; } int g(int a) const { return v * 10 + a; } };
static int o(int x) { printf("o%d ", x); return x; }
struct D { int v; D(int a = 77) : v(a) { printf("D%d ", v); } ~D() { printf("~%d ", v); } };
int run() { { D a[3] = {D(1)}; printf("%d ", a[2].v); } printf("\n"); { D a[2][2] = {{D(1)}, {2}}; } printf("\n"); { K x(1); K a[2] = {K(x), K(K(4))}; } printf("\n"); return 0; }
}
namespace st1 {
extern "C" int printf(const char *, ...);
struct K { int v; K(int a) : v(a) { printf("K%d ", v); } K(const K &o) : v(o.v) { printf("C%d ", v); } K(K &&o) : v(o.v) { o.v = -1; printf("M%d ", v); } ~K() { printf("~%d ", v); v = 9999; } K &operator=(const K &o) { v = o.v; printf("=%d ", v); return *this; } int g(int a) const { return v * 10 + a; } };
static int o(int x) { printf("o%d ", x); return x; }
struct A { const K &r; int x; }; struct L { std::initializer_list<K> l; }; static int n = o(5);
static const K &g1 = K(1); const K &&g2 = K(2); const int &g3 = o(3); K g4[3] = {1, 2, 3}; static std::initializer_list<K> g5 = {K(4), K(5)}; static A g6{K(6), 7}; static std::initializer_list<int> g7 = {n, o(8)}; const int &g8 = K(9).v;
template <int N> struct T { static inline const K &s = K(N); static inline K a[2] = {K(N), K(N + 1)}; };
static int f(int a) { static K q[2] = {a, a + 1}; static A w{K(a + 2), 3}; static std::initializer_list<K> i{K(a + 3)}; static const int &c = a * 2; return q[1].v + w.r.v + i.begin()->v + c; }
static int fa(const A &a) { return a.r.v + a.x; }
int run() { printf("\n%d %d %d %d %d %d %d %d %d\n", g1.v, g2.v, g3, g4[2].v, g5.begin()[1].v, g6.r.v, g7.begin()[0] + g7.begin()[1], g8, T<20>::s.v + T<20>::a[1].v);
 int a = f(10), b = f(30); printf("%d %d\n", a, b); { int x = fa(A{K(40), 1}); printf("in "); A y = A{K(41), 2}; A z{(o(1), K(42)), 3}; L l{{K(43), K(44)}}; printf("%d %d %d %d", x, y.r.v, z.r.v, l.l.begin()[1].v); } printf("\n"); return 0; }
}
int main() {
  try { printf("da3\n"); da3::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("da4\n"); da4::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("da5\n"); da5::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("st1\n"); st1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
}
