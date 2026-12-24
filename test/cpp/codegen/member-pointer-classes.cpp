extern "C" int printf(const char *, ...);
#define P(...) printf("%d ", (int)(__VA_ARGS__))
struct Z { int z = 1; }; struct K { int d = 2; int f() & { return 10; } int f() && { return 20; } int g() const & { return 30; } int i() & { return 40; } int j() && { return 50; } struct { int an = 9; }; }; struct L : Z, K { short s = 3; using K::d; }; struct V : virtual K { };
template <class T, class U> constexpr bool same = false; template <class T> constexpr bool same<T, T> = true;
int L::*gp = &L::d; constexpr int L::*cp = &L::d; int K::*kp = &L::d; const int L::*qp = &L::d;
template <int L::*M> int ta(L &l) { return l.*M; } template <int K::*M> int tb(K &l) { return l.*M; } template <auto M> int tc(L &l) { return l.*M; }
int o(int L::*) { return 1; } int o(int K::*) { return 2; }
template <class T> int td(T) { return 0; } template <class R, class C> int te(R C::*) { return sizeof(C); }
template <class T> struct D { static constexpr int k = 0; };
template <class R, class C, class... X> struct D<R (C::*)(X...)> { static constexpr int k = 1; };
template <class R, class C, class... X> struct D<R (C::*)(X...) &> { static constexpr int k = 2; };
template <class R, class C, class... X> struct D<R (C::*)(X...) &&> { static constexpr int k = 3; };
template <class R, class C, class... X> struct D<R (C::*)(X...) const &> { static constexpr int k = 4; };
template <class R, class... X> struct D<R(X...) &> { static constexpr int k = 5; };
template <class T> int ov(T (K::*p)() &) { K k; return (k.*p)(); } template <class T> int ov(T (K::*p)() &&) { return (K().*p)() + 1; }
template <class M> concept lv = requires(K k, M m) { (k.*m)(); }; template <class M> concept rv = requires(M m) { (K().*m)(); };
int main() {
  L l; K k;
  P(l.*gp); P(l.*cp); P(k.*kp); P(l.*qp); P(tb<&L::d>(k)); P(tc<&L::d>(l)); P(o(&L::d)); P(te(&L::d) == sizeof(K)); P(same<decltype(&L::d), int K::*>); P(&L::d == &K::d); P(gp == &K::d); P(gp == cp); P(same<decltype(&V::d), int K::*>); P(same<decltype(&L::an), int K::*>); P(l.*&L::an);
  P(same<decltype(&L::s), short L::*>); P(o(gp)); printf("\n");
  int (K::*a)() & = &K::f; int (K::*b)() && = &K::f; int (K::*c)() const & = &K::g; auto i = &K::i; auto j = &K::j;
  P((k.*a)()); P((K().*b)()); P((k.*c)()); P((k.*i)()); P((K().*j)()); P(D<decltype(a)>::k); P(D<decltype(b)>::k); P(D<decltype(c)>::k); P(D<decltype(i)>::k); P(D<decltype(j)>::k); P(D<int (K::*)()>::k);
  P(D<int() &>::k); P(D<int()>::k); P(same<int (K::*)() &, int (K::*)()>); P(ov(&K::i)); P(ov(&K::j)); P(i == a);
  P(lv<decltype(a)>); P(lv<decltype(b)>); P(lv<decltype(c)>); P(rv<decltype(a)>); P(rv<decltype(b)>); P(rv<decltype(c)>); P(td(a)); P(td(b));
  printf("\n");
}
