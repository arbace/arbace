// noexcept as part of a function type ([except.spec]/1 with [dcl.fct]/1, C++17): the address and the type of noexcept functions,
// deduction, partial specializations, noexcept(N) deduced, overload ranking, conversions, noexcept of calls through pointers.
extern "C" int printf(const char *, ...);
int g(int a) noexcept { return a + 1; } int h(int a) { return a + 2; } int o(int) noexcept { return 5; } int o(long) { return 6; }
struct S { static int s(int a) noexcept { return a; } int m(int) noexcept { return 1; } };
template <class T, class U> struct sm { static const int v = 0; }; template <class T> struct sm<T, T> { static const int v = 1; };
template <class T> int plain(T) { return sm<T, int (*)(int)>::v; }
template <class R, class... A> int two(R (*)(A...)) { return 1; } template <class R, class... A> int two(R (*)(A...) noexcept) { return 2; }
template <class T> struct X { static const int v = 0; }; template <class R, class... A> struct X<R (*)(A...)> { static const int v = 1; }; template <class R, class... A> struct X<R (*)(A...) noexcept> { static const int v = 2; };
template <class T> struct Y { static const int v = 0; }; template <class R, class... A> struct Y<R (*)(A...)> { static const int v = 1; };
template <class T> struct Z { static const int v = 9; }; template <class R, class... A, bool N> struct Z<R (*)(A...) noexcept(N)> { static const int v = N; };
template <class T> int xx(T) { return X<T>::v * 100 + Y<T>::v * 10 + Z<T>::v; }
template <class T> int byr(T &&) { return sm<T, int (&)(int)>::v; }
int ov(int (*)(int)) { return 1; } int ov(int (*)(int) noexcept) { return 2; }
int call(int (*f)(int), int x) { return f(x); }
template <int (*F)(int)> int nt() { return F(1); }
template <class F> auto run(F f) -> decltype(f(1)) { static int n; return f(1) + 10 * n++; }
auto ret() { return &g; } int (*tab[])(int) = {g, h, &g, S::s};
struct H { int (*p)(int); H(int (*q)(int)) : p(q) {} }; int hh(H x) { return x.p(4); }
int main() {
  printf("%d%d %d%d %d %d\n", plain(&g), plain(&h), plain(g), plain(h), plain(S::s), plain(&S::s));
  printf("%d %d %d %d\n", two(&g), two(&h), two(g), two(S::s)); printf("%d %d %d\n", xx(&g), xx(&h), xx(g));
  printf("%d %d %d %d\n", ov(&g), ov(&h), ov(g), ov(&o)); printf("%d%d\n", byr(g), byr(h));
  printf("%d %d %d %d\n", call(g, 1), call(&g, 1), call(o, 1), call(S::s, 3)); printf("%d %d\n", nt<g>(), nt<&h>());
  int (*p)(int) = g; p = &g; p = h; bool b = p == &h, c = &g == p; const auto q = &g; auto r = true ? &g : &h; auto k = b ? g : h; printf("%d%d %d %d %d %d\n", b, c, q(1), r(1), k(1), ret()(2));
  { int a = run(&g), b = run(&h), c = run(&g), d = run(p); printf("%d %d %d %d\n", a, b, c, d); } printf("%d %d %d\n", tab[0](1), tab[1](1), tab[3](1)); printf("%d %d\n", hh(g), hh(&h));
  printf("%d%d%d%d\n", noexcept(g(1)), noexcept(q(1)), noexcept(p(1)), noexcept((&g)(1))); void *vp = (void *)&g; printf("%d %d\n", vp == (void *)g, p != nullptr);
  int (*np)(int) noexcept = &g; p = np; printf("%d %d\n", np(1), plain(np)); decltype(&g) dg = g; decltype(g) *dh = g; printf("%d%d\n", plain(dg), plain(dh)); int (&rf)(int) = g; printf("%d %d\n", rf(1), plain(rf));
}
