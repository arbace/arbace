// cpp-loud-1224: and does not by an explicit constructor, by two user-defined conversions, where two constructors take it, or to an ellipsis
// ([over.best.ics]/4, /10)
extern "C" int printf(const char *, ...);
#define P(...) printf("%d %d %d %d\n", __VA_ARGS__)
int h(int x) { return x + 1; } int h(long) { return 100; } template <class T> int t(T x) { return (int)x + 2; } int q(char) { return 1; } int q(short) { return 2; } struct K { static int s(int x) { return x + 4; } static int s(long) { return 0; } template <class T> static int u(T x) { return x + 5; } };
struct H { int (*p)(int); H(int (*q)(int)) : p(q) {} }; struct X { int (*p)(int); explicit X(int (*q)(int)) : p(q) {} }; struct V { int k; V(int (*)(int)) : k(1) {} V(int (*)(long)) : k(2) {} }; template <class F> struct Fn; template <class R, class... A> struct Fn<R(A...)> { R (*p)(A...); Fn(R (*q)(A...)) : p(q) {} R operator()(A... a) const { return p(a...); } }; struct J { int k; J(int (&)(int)) : k(3) {} J(...) : k(4) {} }; struct Y { int k; Y(H) : k(5) {} };
int c(H x) { return x.p(1); } int x(X) { return 0; } int v(V a) { return a.k; } int fn(const Fn<int(int)> &f) { return f(2); } int fl(Fn<int(long)> f) { return f(2); } int j(J a) { return a.k; } int y(Y) { return 0; } int o(H) { return 10; } int o(int (*)(long)) { return 20; } int o2(H) { return 30; } int o2(X) { return 40; }
template <class C> concept oh = requires(int (*f)(C)) { f(h); }; template <class C> concept oq = requires(int (*f)(C)) { f(q); }; template <class C> concept ot = requires(int (*f)(C)) { f(t); };
int main() {
  P(oh<H>, oh<X>, oh<V>, oh<Y>); P(oq<H>, oq<Fn<int(int)>>, oq<Fn<int(char)>>, oq<J>); P(ot<H>, ot<X>, ot<V>, ot<const Fn<int(int)> &>); P(oh<J>, ot<Y>, c(K::s), c(K::u)); P(c(&K::s), c(&K::u<int>), fn(h), fn(t)); P(fl(h), fl(t), j(h), fn(K::s)); P(o(h), o(t<int>), o2(h), o2(t)); P(c(t<int>), fn(t<int>), x(X(h)), oh<Fn<int(char)>>);
}
