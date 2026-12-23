// cpp-diff-1223: a union's own default initializer for an empty list, the types of structured bindings, two pointers' composite type in ?:, 0 for std::nullptr_t
#include <cstdio>
namespace un1 {
extern "C" int printf(const char *, ...);
union U { int a = 65; char c; }; union V { int a; long b = 7; }; struct H { int k; U u; }; struct A { int x; union { int m = 5; char n; }; int y = 9; };
template <class A, class B> constexpr bool same = false; template <class A> constexpr bool same<A, A> = true;
struct P { int &c; const int d; int e; };
int run() {
  U x{}; U y = {}; U z; U w{66}; U v{.c = 'b'}; printf("%d %d %d %d %d\n", x.a, y.a, z.a, w.a, v.c); V p{}; V q{3}; V o; printf("%ld %d %ld\n", p.b, q.a, o.b);
  H h{1}; H i{}; H j[2] = {{1}}; printf("%d %d %d %d\n", h.u.a, i.u.a, j[0].u.a, j[1].u.a); A a{1}; A b{}; A c{1, {2}, 3}; printf("%d %d %d %d %d %d\n", a.m, a.y, b.m, c.m, c.y, b.y); U *n = new U{}; printf("%d\n", n->a); delete n;
  int g = 4; P s{g, 1, 2}; auto &[r, t, k] = s; auto [r2, t2, k2] = s; const auto [r3, t3, k3] = s; int arr[2] = {1, 2}; const auto [l, m] = arr; auto &[l2, m2] = arr; const auto &[l3, m3] = arr;
  printf("%d%d%d %d%d%d %d%d%d %d%d%d\n", same<decltype(r), int &>, same<decltype(t), const int>, same<decltype(k), int>, same<decltype(r2), int &>, same<decltype(t2), const int>, same<decltype(k2), int>, same<decltype(r3), int &>, same<decltype(t3), const int>, same<decltype(k3), const int>, same<decltype(l), const int>, same<decltype(l2), int>, same<decltype(l3), const int>);
  printf("%d %d\n", same<decltype((k)), int &>, same<decltype((l)), const int &>); return 0; }
}
namespace bd5 {
extern "C" int printf(const char *, ...);
int f(int &) { return 1; } int f(const int &) { return 2; } template <class T> int g(T &) { return 3; } template <class T> int g(const T &) { return 4; }
struct P { int a; const int b; mutable int m; int &r; int bf : 5; };
int run() {
  int arr[2] = {1, 2}; const int ca[2] = {3, 4}; int mm[2][2] = {{1, 2}, {3, 4}};
  const auto [a, b] = arr; const auto &[c, d] = arr; auto &[e, h] = arr; auto &[i, j] = ca; auto [k, l] = ca; const auto [m0, m1] = mm;
  printf("%d%d%d%d%d%d %d%d%d%d%d %d\n", f(a), f(c), f(e), f(i), f(k), f(m0[1]), g(a), g(c), g(e), g(i), g(k), b + d + h + j + l + m1[1]);
  int x = 9; const P p{1, 2, 3, x, 4}; auto &[pa, pb, pm, pr, pf] = p; const auto [qa, qb, qm, qr, qf] = p; pm = 8; qr = 7; printf("%d%d%d%d %d%d%d%d %d %d %d\n", f(pa), f(pb), f(pm), f(pr), f(qa), f(qb), f(qm), f(qr), x, pf + qf, p.m);
  auto q = [&] { return f(a) * 10 + f(e); }; printf("%d\n", q()); decltype(a) z = 5; decltype(e) y = 6; y++; printf("%d %d\n", z, y); for (const auto &[u, v] : mm) printf("%d%d ", f(u), v); printf("\n"); return 0; }
}
namespace cp1 {
extern "C" int printf(const char *, ...);
struct Z { int z = 9; }; struct A { int x = 3; }; struct B : Z, A { int y = 5; };
int f(int *) { return 1; } int f(const int *) { return 2; } int f(void *) { return 3; } int f(const void *) { return 4; } int g(A *) { return 5; } int g(B *) { return 6; } int g(const A *) { return 7; }
int run() {
  int k = 1; const int c = 2; int *i = &k; const int *ci = &c; void *v = i; A a; B b; A *pa = &a; B *pb = &b; const B *cb = &b;
  printf("%d %d %d %d %d %d\n", f(k ? i : ci), f(k ? ci : i), f(k ? i : v), f(k ? v : i), f(k ? ci : v), f(k ? i : nullptr));
  printf("%d %d %d %d\n", g(k ? pa : pb), g(k ? pb : pa), g(k ? cb : pa), g(k ? pa : cb)); printf("%d %d %d\n", (k ? pb : pa)->x, (k ? pa : pb)->x, (k ? cb : pa)->x); return 0; }
}
namespace nn1 {
extern "C" int printf(const char *, ...);
using N = decltype(nullptr);
struct O {
  static int a(unsigned char) { return 1; } static int a(N) { return 2; }
  static int b(N) { return 3; } static int b(...) { return 4; }
  static int c(N) { return 5; } static int c(int) { return 6; }
  static int d(N) { return 7; } static int d(int *) { return 8; }
};
template <class T> int amb() { if constexpr (requires { T::a(0); }) return 1; else return 0; }
template <class T> int amd() { if constexpr (requires { T::d(0); }) return 1; else return 0; }
int e(N n) { return n == nullptr; }
int run() { printf("%d %d %d %d %d %d %d\n", amb<O>(), amd<O>(), O::b(0), O::b(1), O::c(0), O::d(nullptr), e(0)); return 0; }
}
int main() {
  try { printf("un1\n"); un1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("bd5\n"); bd5::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("cp1\n"); cp1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("nn1\n"); nn1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
}
