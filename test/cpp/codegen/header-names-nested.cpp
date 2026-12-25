// The same in member templates, member classes, partial specializations and swapped names.
extern "C" int printf(const char *, ...);
typedef char T[100]; template <class X> struct S { char c[50]; }; constexpr int N = 77;
template <class T, int N, template <class> class S> struct V {
  T a[N]; S<T> s; int f(); template <class U> struct M { T t; U u; int g(); template <class W> int h(W); static int st; struct I { int j(); }; int k(T (&)[N], U); M *me(); };
  template <class U> struct M<U *> { int g(); T q; }; template <class U> int mt(M<U>); struct In; static T gs[]; int cnt();
};
template <class X> struct B2 { X b[2]; };
template <class A, int K, template <class> class C> int V<A, K, C>::f() { return sizeof(T) + sizeof(S<char>) + N + K + sizeof(C<A>); }
template <class A, int K, template <class> class C> template <class P> int V<A, K, C>::M<P>::g() { M m; m.t = 1; return sizeof(T) + N + sizeof(m) + sizeof(A) + sizeof(P); }
template <class A, int K, template <class> class C> template <class P> template <class Q> int V<A, K, C>::M<P>::h(Q) { return sizeof(T) + N + sizeof(Q) + sizeof(A) + sizeof(P); }
template <class A, int K, template <class> class C> template <class P> int V<A, K, C>::M<P>::st = sizeof(T) + N + sizeof(P);
template <class A, int K, template <class> class C> template <class P> int V<A, K, C>::M<P>::I::j() { return sizeof(T) + N + sizeof(A) * sizeof(P); }
template <class A, int K, template <class> class C> template <class P> int V<A, K, C>::M<P>::k(A (&a)[K], P p) { return a[0] + p + N; }
template <class A, int K, template <class> class C> template <class P> auto V<A, K, C>::M<P>::me() -> M * { return this; }
template <class A, int K, template <class> class C> template <class P> int V<A, K, C>::M<P *>::g() { return 1000 + sizeof(T) + sizeof(P) + sizeof(A); }
template <class A, int K, template <class> class C> template <class U> int V<A, K, C>::mt(M<U> m) { return m.g() + N; }
template <class A, int K, template <class> class C> struct V<A, K, C>::In { A x; T y; C<A> z; int w[K]; int o(); V *up; };
template <class Z, int Y, template <class> class X> int V<Z, Y, X>::In::o() { return sizeof(T) + sizeof(Z) + Y + N; }
template <class A, int K, template <class> class C> A V<A, K, C>::gs[] = {A(sizeof(T)), A(N), A(K)};
template <class A, int K, template <class> class C> int V<A, K, C>::cnt() { return sizeof(gs) / sizeof(gs[0]); }
template <class T, int N> struct Pr { int f(); int g(T); }; template <class U> struct Pr<U *, 3> { int f(); U *g(U); template <class R> int m(R); };
template <class T> int Pr<T *, 3>::f() { Pr p; return sizeof(p) + sizeof(T) + N; } template <class A> A *Pr<A *, 3>::g(A) { return (A *)(long)(sizeof(T) + N); }
template <class A> template <class N> int Pr<A *, 3>::m(N) { Pr *q = this; return sizeof(T) + sizeof(N) + q->f(); }
template <class T, class U> struct Sw { int f(); Sw<U, T> sw(); }; template <class U, class T> int Sw<U, T>::f() { return sizeof(U) * 10 + sizeof(T); } template <class U, class T> Sw<T, U> Sw<U, T>::sw() { return Sw<T, U>(); }
int main() {
  typedef V<short, 2, B2> X; X x; X::M<char> m; X::M<char *> mp; X::In in; short a[2] = {1, 2}; m.t = 0; m.u = 0;
  printf("%d %d %d %d %d %d\n", x.f(), m.g(), m.h(1L), X::M<int>::st, X::M<int>::I().j(), m.k(a, 3)); printf("%d %d %d %d\n", mp.g(), x.mt(m), in.o(), (int)sizeof(in));
  printf("%d %d %d %d %d\n", x.gs[0], x.gs[1], x.gs[2], x.cnt(), m.me() == &m); Pr<char *, 3> p; printf("%d %ld %d\n", p.f(), (long)p.g('a'), p.m(1)); Sw<char, int> s; printf("%d %d\n", s.f(), s.sw().f());
}
