extern "C" int printf(const char *, ...);
// cpp-small-loud-1225: class template argument deduction from closures in an expression, `Two(3, [](int x) { ... })`, one argument, several, a pack, a guide, in a template
struct V { int v; }; template <class R, class P> struct Two { R r; P p; Two(R a, P b) : r(a), p(b) {} int n() const { return p(r); } }; template <class F> struct One { F f; explicit One(F g) : f(g) {} int n() { return f(4); } };
template <class... F> struct Over : F... { Over(F... f) : F(f)... {} using F::operator()...; }; namespace n { template <class T, class F> struct G { T t; F f; G(T a, F g) : t(a), f(g) {} }; template <class F> G(int, F) -> G<long, F>; }
template <class T> int inst(T t) { auto f = [t](T x) { return (int)(x + t); }; return Two(t, f).n() + Two(t, [](T x) { return (int)x * 3; }).n(); } int take(const Two<int, int (*)(int)> &) { return 1; } template <class R, class P> int take(const Two<R, P> &t) { return t.n() + 100; }
int main() {
  int c = 5; auto l = [c](int x) { return x + c; };
  printf("%d %d %d %d\n", Two(3, [](int x) { return x * 2; }).n(), Two(V{4}, [&](V x) { return x.v + c; }).n(), One([](int x) { return x - 1; }).n(), One(l).n());
  printf("%d %d %d\n", Over([](int x) { return x; }, [](const char *) { return 7; })(2), Over([](int x) { return x; }, [](const char *) { return 7; })("a"), Over(l, [](V) { return 9; })(V{1}));
  printf("%d %d %d\n", (int)sizeof(n::G(1, [] { return 1; }).t), n::G(1, [](int x) { return x + 6; }).f(2), take(Two(8, l))); printf("%d %d\n", inst(2), inst(3L));
}
