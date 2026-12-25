// What the class's declaration keeps of its own names when the definition outside has others: default arguments, explicit conditions, member initializers.
extern "C" int printf(const char *, ...);
struct T { char c[40]; }; struct U { char c[70]; }; constexpr int K = 5;
template <class T, int K = 3> struct V {
  int nsd = sizeof(T) + K; T b[K]; V(); V(int); explicit(sizeof(T) > 1) V(char *); template <class X = T, int N = K> int dt(X x = X(sizeof(T)), int n = N + K); template <class X> explicit(sizeof(T) > 1) V(X, int = K);
  template <class X = T> struct M; template <class X, class Y = X> struct M2 { int f(Y = Y(sizeof(T) + 1)); }; static constexpr int k = K * 2; static const int kk; int arr(int (&)[K]); template <class X> static int sv; template <class X = T> auto au(X x) { return sizeof(T) + sizeof(x) + K; }
  int use(); template <class... Xs> int pk(Xs... x); struct D; virtual int vf(int = K); virtual ~V(); operator T(); T conv(T (*)(T, U));
};
template <class A, int B> V<A, B>::V() {} template <class A, int B> V<A, B>::V(int x) : nsd(x + K + B) {} template <class A, int B> V<A, B>::V(char *) : V() { nsd += K; }
template <class A, int B> template <class X, int N> int V<A, B>::dt(X x, int n) { return sizeof(T) * 1000 + x * 100 + n * 10 + sizeof(X); }
template <class A, int B> template <class X> V<A, B>::V(X x, int n) : nsd(n * 100 + sizeof(T) + x) {}
template <class A, int B> template <class X> struct V<A, B>::M { X x; T t; U u; A a[B]; int s = sizeof(T) + K; M(); template <class Z = X> int zz(Z = Z(sizeof(T))); };
template <class A, int B> template <class X> V<A, B>::M<X>::M() { s += K; } template <class C, int H> template <class R> template <class F> int V<C, H>::M<R>::zz(F f) { return f + sizeof(T) + sizeof(R) + K + H; }
template <class A, int B> template <class X, class Y> int V<A, B>::M2<X, Y>::f(Y y) { return y + sizeof(T) + sizeof(Y); }
template <class A, int B> const int V<A, B>::kk = sizeof(T) + B + K + k; template <class A, int B> int V<A, B>::arr(int (&r)[B]) { return sizeof(r) + K; } template <class A, int B> template <class X> int V<A, B>::sv = sizeof(T) + sizeof(A) + sizeof(X) + K;
template <class A, int B> int V<A, B>::use() { M<> m; M2<A> n; V v(3); V<T> *p = nullptr; return m.s + n.f() + dt() + sizeof(p->b) + v.nsd + au(1L) + sv<T> + this->template dt<long, K>(); }
template <class A, int B> template <class... Xs> int V<A, B>::pk(Xs... x) { int s = 0; ((s += x + K + sizeof(T)), ...); switch (s) { case K: return 1; default: for (int B1 = B; B1 < K; B1++) s++; } return s + [&]<class T>(T t) { return sizeof(T) + t; }('a'); }
template <class A, int B> struct V<A, B>::D : V<A, B>::template M<> { int g(); };
template <class A, int B> int V<A, B>::D::g() { return this->s + sizeof(T) + K + sizeof(D); } template <class A, int B> int V<A, B>::vf(int x) { return x * K; } template <class A, int B> V<A, B>::~V() { static int n = sizeof(T); printf("~%d\n", n++ + K); } template <class A, int B> V<A, B>::operator A() { return A(K); }
 template <class A, int B> A V<A, B>::conv(A (*f)(A, U)) { return f(A(K), U()); }
short cv(short s, U u) { return s + sizeof(u); } int im(V<short>) { return 1; } int im(...) { return 2; }
int main() {
  { V<short> v; int a[3]; printf("%d %d %d %d\n", v.nsd, v.dt(), v.use(), v.arr(a)); printf("%d %d %d %d\n", V<short>::kk, V<short>::sv<char>, v.pk(1, 2L), v.vf()); }
  V<short, 2> w((char *)0); V<short, 2> x(1.5); V<short, 2>::D d; printf("%d %d %d %d %d\n", w.nsd, x.nsd, d.g(), d.zz(), (int)(short)w); printf("%d %d %d\n", 1, 1, w.conv(cv)); printf("%d %d\n", im(2.5), im(3));
}
