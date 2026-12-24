// cpp-diff-3-1223: template parameters of class type, floating types and pointers to members ([temp.param]/6, /8): one const object a
// value, ([temp.type]/2), closures, aggregates, constructors evaluated, deduced and in packs.
extern "C" int printf(const char *, ...);
namespace one {
struct P { int a; char c; constexpr bool operator==(const P &) const = default; }; struct B { int z; }; struct C : B { int q;
constexpr C(int a) : B{a}, q(2) {} constexpr int sum() const { return z * 10 + q; } };
struct Str { char s[8]{}; int n = 0; constexpr Str(const char *p) { while (p[n]) { s[n] = p[n]; ++n; } } }; int gi = 3;
struct W { int *p; bool g; };
template <P p> struct T1 { static int f() { return p.a * 100 + p.c; } static constexpr int k = p.a; };
template <C c> int fc() { return c.sum(); }
template <Str S> int len() { return S.n; } template <Str S> const char *txt() { return S.s; }
template <Str S> const void *ad() { return &S; }
template <auto X> int au() { return X.a + sizeof(X); } template <W w> int wf() { return *w.p + w.g; }
template <P p> int ov(T1<p>) { return p.a; }
template <double D> double dbl() { return D * 2; } template <float F> struct FF { static constexpr float v = F; };
template <auto X> constexpr bool same = X == P{1, 2}; template <P p = P{7, 'z'}> int dflt() { return p.a; }
int S_m(int x) { return x; } struct Q { int a, b; int g(int x) { return x + b; } }; template <int Q::*M> int mp(Q q) { return q.*M;
} template <int (Q::*M)(int)> int mf(Q q) { return (q.*M)(4); }
void run() { printf("%d %d %d\n", T1<P{1, 'a'}>::f(), T1<{2, 'b'}>::f(), T1<P{3}>::k); printf("%d\n", fc<C(4)>());
printf("%d %s\n", len<"hello">(), txt<"abc">()); printf("%d %d\n", ad<"ab">() == ad<"ab">(), ad<"ab">() == ad<"ac">());
  printf("%d %d\n", au<P{5, 1}>(), wf<W{&gi, true}>()); printf("%d %d\n", ov(T1<P{9, 'q'}>()), T1<P{4}>::k);
  printf("%g %g\n", dbl<1.25>(), (double)FF<-0.5f>::v); printf("%d %d\n", same<P{1, 2}>, same<P{1, 3}>); printf("%d\n", dflt());
  Q q{7, 8}; printf("%d %d %d\n", mp<&Q::a>(q), mp<&Q::b>(q), mf<&Q::g>(q)); }
}
namespace two {
template <class T> struct tn { static constexpr int v = 50 + sizeof(T); };
template <> struct tn<int> { static constexpr int v = 1; }; template <> struct tn<char> { static constexpr int v = 2; };
template <> struct tn<short> { static constexpr int v = 3; };
template <> struct tn<unsigned long long> { static constexpr int v = 4; };
template <> struct tn<bool> { static constexpr int v = 5; }; template <> struct tn<unsigned> { static constexpr int v = 6; };
template <> struct tn<long> { static constexpr int v = 7; }; template <> struct tn<unsigned long> { static constexpr int v = 8; };
template <> struct tn<unsigned char> { static constexpr int v = 9; };
template <class T> struct tn<T *> { static constexpr int v = 100 + tn<T>::v; };
template <class T> struct tn<const T> { static constexpr int v = 200 + tn<T>::v; };
template <class T> struct tn<T &> { static constexpr int v = 400 + tn<T>::v; };
template <auto F> int ca(int x) { return F(x); } struct Fn { int k; constexpr int operator()(int x) const { return x * k; } };
template <auto F> struct W { int operator()(int x) const { return F(x) + 1; } };
struct P2 { int x, y; constexpr bool operator==(const P2 &) const = default;
constexpr P2 operator+(P2 o) const { return {x + o.x, y + o.y}; } }; template <P2 p> struct K { static constexpr P2 v = p;
static int s() { return p.x * 10 + p.y; } using n = K<p + P2{1, 1}>; }; template <auto X> int gx() { return X.x; }
template <class T, T... X> int gs() { return (0 + ... + X.x); }
template <P2... Ps> struct KL { static constexpr int n = sizeof...(Ps); static int s() { return (0 + ... + Ps.y); } };
template <P2 p, auto... r> int hd(KL<p, r...>) { return p.x * 100 + sizeof...(r); }
template <class T> struct isk { static constexpr bool v = false; };
template <P2 p> struct isk<K<p>> { static constexpr bool v = true; };
struct N { P2 a[2]; char c = 'z'; }; template <N n> int nn() { return n.a[1].y + n.c; } constexpr P2 gp{3, 4}; struct Em {};
template <Em e> int em() { return sizeof(e); } template <auto e> int em2() { return sizeof(e); }
void run() { printf("%d %d %d\n", ca<[](int x) { return x + 1; }>(4), ca<Fn{3}>(5), ca<W<Fn{2}>{}>(6));
printf("%d %d %d\n", K<P2{1, 2}>::s(), K<gp>::s(), K<{5, 6}>::n::n::s());
printf("%d %d\n", gx<P2{7, 8}>(), gs<P2, P2{1, 2}, P2{3, 4}>());
printf("%d %d %d\n", KL<P2{1, 2}, {3, 4}>::n, KL<P2{1, 2}, {3, 4}>::s(), hd(KL<P2{6, 2}, P2{3, 4}>()));
  printf("%d %d %d\n", isk<K<gp>>::v, isk<int>::v, (int)__is_same(K<gp>, K<P2{3, 4}>));
  printf("%d %d %d\n", nn<N{{{1, 2}, {3, 4}}}>(), em<Em{}>(), em2<Em{}>()); }
}
int main() { one::run(); two::run(); }
