// Members of many kinds defined under a header of other names, constants and a function of the program named as the template's parameters.
extern "C" int printf(const char *, ...);
constexpr int U = 9; int T2 = 3; template <int> struct Num { static constexpr int v = 1; };
template <class T, class U, class... T2> struct V {
  T t; U u; V(T, U); V(const V &); V &operator=(const V &); template <class X> V(X *);
  int cast(); int decl(); int pack(T2...); template <class... R> int fwd(R &&...); auto tr(T x) -> U; int lam(); int loc(); int def(int a = sizeof(U), U b = U()); static V make(T);
  V operator+(const V &) const; bool operator==(const V &) const; template <class X> X conv() const; template <class X> operator X *(); int noex() noexcept(sizeof(U) > 1); U arr[3]; int ref(U (&)[3]); int fp(U (*)(T));
  template <int N> int nt(); template <template <class> class C> int tt(); friend int fr(V v) { return sizeof(U) + v.t; } struct Q { U z; }; Q mkq(); enum Em { e1 = sizeof(U), e2 }; Em em(Em); using Al = V; Al al();
};
template <class A, class B, class... Cs> V<A, B, Cs...>::V(A a, B b) : t(a), u(b), arr{b, b, b} {}
template <class A, class B, class... Cs> V<A, B, Cs...>::V(const V &o) : t(o.t + 1), u(o.u), arr{o.arr[0]} {}
template <class A, class B, class... Cs> V<A, B, Cs...> &V<A, B, Cs...>::operator=(const V &o) { V w(o); t = w.t; return *this; }
template <class A, class B, class... Cs> template <class X> V<A, B, Cs...>::V(X *) : V(sizeof(X), 1) {}
template <class A, class B, class... Cs> int V<A, B, Cs...>::cast() { return (U) - 1 + (U)*2 + Num<(U > 3)>::v; }
template <class A, class B, class... Cs> int V<A, B, Cs...>::decl() { int T(4); int x = U * T; A(y) = 3; return x + T2 + y; }
template <class A, class B, class... Cs> int V<A, B, Cs...>::pack(Cs... c) { return sizeof...(Cs) * 10 + (0 + ... + c); }
template <class A, class B, class... Cs> template <class... R> int V<A, B, Cs...>::fwd(R &&...r) { return pack(static_cast<Cs>(r)...) + sizeof...(R); }
template <class A, class B, class... Cs> auto V<A, B, Cs...>::tr(A x) -> B { return x + u + U; }
template <class A, class B, class... Cs> int V<A, B, Cs...>::lam() { auto l = [this](auto q, A z) { V w(*this); return w.t + q + z + U + sizeof(B); }; return l(1, 2); }
template <class A, class B, class... Cs> int V<A, B, Cs...>::loc() { struct L { A a; B b[2]; int f() { V *p = nullptr; return sizeof(*this) + sizeof(p->t) + U; } }; return L().f(); }
template <class A, class B, class... Cs> int V<A, B, Cs...>::def(int a, B b) { return a * 10 + b + U; }
template <class A, class B, class... Cs> V<A, B, Cs...> V<A, B, Cs...>::make(A a) { return V(a, U); }
template <class A, class B, class... Cs> auto V<A, B, Cs...>::operator+(const V &o) const -> V { return V{A(t + o.t), u}; }
template <class A, class B, class... Cs> bool V<A, B, Cs...>::operator==(const V &o) const { return t == o.t; }
template <class A, class B, class... Cs> template <class X> X V<A, B, Cs...>::conv() const { return X(t) + U; }
template <class A, class B, class... Cs> template <class X> V<A, B, Cs...>::operator X *() { static X x; x = t; return &x; }
template <class A, class B, class... Cs> int V<A, B, Cs...>::noex() noexcept(sizeof(B) > 1) { return noexcept(noex()) + U; }
template <class A, class B, class... Cs> int V<A, B, Cs...>::ref(B (&r)[3]) { return r[0] + sizeof r; }
template <class A, class B, class... Cs> int V<A, B, Cs...>::fp(B (*f)(A)) { return f(3); }
template <class A, class B, class... Cs> template <int N> int V<A, B, Cs...>::nt() { return N + U; }
template <class A, class B, class... Cs> template <template <class> class C> int V<A, B, Cs...>::tt() { return sizeof(C<B>) + U; }
template <class A, class B, class... Cs> typename V<A, B, Cs...>::Q V<A, B, Cs...>::mkq() { Q q{B(U)}; return q; }
template <class A, class B, class... Cs> auto V<A, B, Cs...>::em(Em e) -> Em { return e == e1 ? e2 : e1; }
template <class A, class B, class... Cs> auto V<A, B, Cs...>::al() -> Al { Al x = *this; return x; }
template <class X> struct W2 { X x[2]; };
short gg(int x) { return x + 1; }
int main() {
  V<int, short, char, long> v(5, 6); V<int, short, char, long> w = v; w = v; V<int, short, char, long> p((char *)0);
  printf("%d %d %d %d\n", v.t, w.t, p.t, (int)p.u); printf("%d %d %d %d\n", v.cast(), v.decl(), v.pack(1, 2), v.fwd(3, 4)); printf("%d %d %d %d\n", (int)v.tr(1), v.lam(), v.loc(), v.def());
  printf("%d %d %d %d\n", v.make(8).u, (v + w).t, v == w, (int)v.conv<long>()); long *lp = v; printf("%ld %d %d %d\n", *lp, v.noex(), v.ref(v.arr), v.fp(gg));
  printf("%d %d %d %d %d %d\n", v.nt<4>(), v.tt<W2>(), fr(v), (int)v.mkq().z, (int)v.em(v.e1), v.al().t);
}
