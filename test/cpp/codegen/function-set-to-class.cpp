// cpp-loud-1224: the name of overloaded functions or of a function template converts to a class by its constructor from a pointer to function, whose
// parameter chooses the function ([over.ics.user] with [over.over]/1)
extern "C" int printf(const char *, ...);
int h(int x) { return x + 1; } int h(long) { return 100; } template <class T> int t(T x) { return (int)x + 2; } int o(int x) { return x + 3; } template <class T> int o(T) { return 200; }
struct H { int (*p)(int); H(int (*q)(int)) : p(q) {} }; struct G { int (*p)(int); long (*r)(long); template <class R> G(R (*q)(int)) : p(q), r(0) {} }; struct E { int (*p)(int); explicit E(int (*q)(int)) : p(q) {} };
struct V { int k; V(int (*)(char)) : k(1) {} V(int (*)(int)) : k(2) {} }; struct M { int f(int x) { return x + 5; } int f(long) { return 0; } }; struct N { int (M::*p)(int); N(int (M::*q)(int)) : p(q) {} };
int call(H x) { return x.p(4); } int refd(const H &x) { return x.p(5); } int mv(H &&x) { return x.p(6); } int g(G x) { return x.p(1); } int two(H x, int) { return 1 + x.p(0); } int two(int, H) { return 2; } int m(N n) { M a; return (a.*n.p)(1); } int any(...) { return 9; } int any(H) { return 8; }
struct A { H h; }; H ret() { return h; } struct Dd { H x = h; H y{t}; };
int main() {
  printf("%d %d %d %d %d\n", call(h), call(t), call(o), call(&h), call(&t<int>)); printf("%d %d %d %d\n", refd(h), refd(t), mv(h), mv(t)); printf("%d %d %d\n", two(h, 1), two(t, 1), m(&M::f)); printf("%d %d\n", any(h), g(&t<int>));
  H a = h; H b = t; H c(h); H d{h}; E e(h); E e2{t}; H arr[] = {h, t}; A ag{h}; A ag2 = {t}; Dd dd; H k = static_cast<H>(h); H l = (H)t; printf("%d %d %d %d %d %d %d %d %d %d %d %d %d %d\n", a.p(1), b.p(1), c.p(1), d.p(1), e.p(1), e2.p(1), arr[1].p(1), ag.h.p(1), ag2.h.p(1), ret().p(1), dd.x.p(1), dd.y.p(1), k.p(1), l.p(1));

}
