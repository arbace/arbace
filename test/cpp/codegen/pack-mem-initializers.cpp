// cpp-diff-3-1223: a mem-initializer's pack expansion, `Bs(k)...`, `Bs(as...)...` ([class.base.init]/14), folds over Bs::v, and
// an expansion of a pack inside another of the same pack, [temp.variadic]/5.
extern "C" int printf(const char *, ...);
namespace one {
struct A { int v; A(int x) : v(x) {} int m() { return v; } }; struct B { int v; B(int x) : v(x + 1) {} int m() { return v; } };
template <class... Bs> struct Vr : Bs... { Vr(int k) : Bs(k)... {} int sum() { return (0 + ... + Bs::v); } };
void run() { printf("%d\n", Vr<A, B>(1).sum()); }
}
namespace more {
struct A { int v; A(int x) : v(x) {} int m() { return v; } }; struct B { int v; B(int x) : v(x + 1) {} int m() { return v; } };
struct C { int v; C(int a, int b) : v(a * 10 + b) {} C() : v(9) {} int m() { return -v; } };
template <class... Bs> struct Vr : Bs... { int k; Vr(int k) : Bs(k)..., k(k) {}
template <class... As> Vr(char, As... as) : Bs(as)..., k(sizeof...(As)) {}
template <class... As> Vr(long, As... as) : Bs(as...)..., k(0) {} Vr() : k(5), Bs()... {} Vr(const Vr &o) : Bs(o)..., k(o.k + 1) {}
  int sum() { return (0 + ... + Bs::v); } int subl() { return (... - Bs::v); } int subr() { return (Bs::v - ...); }
  int ms() { return (Bs::m() + ...); } bool all() { return (... && (Bs::v > 0)); }
  int cast() { return (static_cast<Bs &>(*this).v + ... + k); } };
template <class... Bs> struct Wr : Bs... { int n; Wr() : Bs{7}..., n(sizeof...(Bs)) {} }; template <class T, int N> struct H { T v;
H(T x) : v(x + N) {} }; template <int... Ns> struct Hs : H<int, Ns>... { Hs(int a) : H<int, Ns>(a * Ns)... {}
int s() { return (H<int, Ns>::v * ... * 1); } };
int f(int a) { return a; } int f(int a, int b) { return a * 10 + b; } int f(int a, int b, int c) { return a * 100 + b * 10 + c; }
template <class... Ts> int g(Ts... ts) { return f(f(ts, ts...)...); }
template <class... Ts> int h(Ts... ts) { return f((ts + (int)sizeof...(ts))...); }
void run() { Vr<A, B> a(1), b('c', 3, 5), d(a);
printf("%d %d %d %d %d %d\n", a.sum(), a.subl(), a.subr(), a.ms(), a.all(), a.cast());
printf("%d %d %d %d %d\n", b.sum(), b.subl(), b.ms(), b.k, b.cast()); printf("%d %d\n", d.k, d.sum());
  Vr<C> e(1L, 2, 3); Vr<C> z; printf("%d %d %d\n", e.sum(), z.sum(), z.k); Vr<> y(4); printf("%d %d %d\n", y.k, y.sum(), y.all());
  Wr<A, B> w; printf("%d %d %d\n", w.A::v, w.B::v, w.n); Hs<1, 2, 3> hs(2); printf("%d\n", hs.s());
  printf("%d %d %d\n", g(1, 2), h(4, 5), h(1, 2, 3)); }
}
int main() { one::run(); more::run(); }
