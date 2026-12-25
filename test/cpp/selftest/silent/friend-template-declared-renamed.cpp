extern "C" int printf(const char *, ...);
// cx2-friend-decltype-1225: a friend template first declared in the class, defined under other parameters' names: one template ([temp.over.link]/6-7),
// refused as an ambiguous call of two; and v3's, a class template's specializations', two classes' friend
namespace n { template <class Q> long r1(Q q, long); template <int N, class T> struct Ar { T a[N]; };
struct A { int m = 3; private: int p = 7;
  template <class T> friend auto r2(T t, int) -> decltype(t.m); template <class T, int N> friend int r3(T (&)[N], decltype(N)); template <class T, class... R> friend int r4(T, R... r);
  template <class T> friend long r1(T t, long); template <class T, T V> friend int r5(A, Ar<V, T> &); template <class T> requires (sizeof(T) > 1) friend int r6(T t); template <class T> friend int r7(T t, int (*)(decltype(t))); };
template <class U> auto r2(U u, int) -> decltype(u.m) { return u.p; } template <class X, int M> int r3(X (&x)[M], decltype(M)) { return x[0].p + M; } template <class U, class... S> int r4(U u, S... s) { return u.p + sizeof...(s); }
template <class W> long r1(W w, long) { return w.p * 2; } template <class K, K J> int r5(A a, Ar<J, K> &) { return a.p + J; } template <class Z> requires (sizeof(Z) > 1) int r6(Z z) { return z.p; } template <class Z> int r7(Z z, int (*g)(decltype(z))) { return z.p + g(z); } }
int g(n::A a) { return a.m; }
int m1() { n::A a, b[2]; n::Ar<4, int> r; printf("%d %d %d %ld %d %d %d\n", (int)r2(a, 0), r3(b, 1), r4(a, 1, 2.0), r1(a, 1L), r5(a, r), r6(a), r7(a, g)); return 0; }
namespace o { template <class U> int d1(U u, decltype(u) *); struct A { private: int p = 5; public: template <class T> friend int d1(T t, decltype(t) *) { return t.p; } };
template <class S> struct G { S v; template <class T> friend int d2(T t, G<S>, decltype(t.v)); }; template <class U, class S> int d3(U u, G<S>);
template <class U> int d2(U u, G<int>, decltype(u.v)) { return 21; } template <class U> int d2(U u, G<char>, decltype(u.v)) { return 22; }
struct P; struct Q { private: int q = 6; template <class T> friend int d4(T t, decltype(t) *); template <class T> friend int d4(P, T t); }; struct P { private: int q = 8; template <class V> friend int d4(V v, decltype(v) *); };
template <class R> int d4(R r, decltype(r) *) { return r.q; } }
int main() { m1(); o::A a; o::G<int> i{1}; o::G<char> c{2}; o::Q q; o::P p; printf("%d %d %d %d %d\n", d1(a, &a), d2(i, i, 1), d2(c, c, 'c'), d4(q, &q), d4(p, &p)); }
