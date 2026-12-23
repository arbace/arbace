// fault-classes-1223: a member template's specialization is no copy or move member ([class.copy.ctor]/1-2, [class.copy.assign]/1), whatever
// was asked before; a constructor whose further parameters have defaults is one, so its class is passed as its object, not its bytes;
// a class's special members are asked once, nested deep.
extern "C" int printf(const char *, ...);
template <class T> T &&dv() noexcept;
template <class A, class = decltype(A(dv<const A &>()))> int cc(int) { return 1; } template <class A> int cc(...) { return 0; }
template <class A, class = decltype(dv<A &>() = dv<const A &>())> int ca(int) { return 1; } template <class A> int ca(...) { return 0; }
struct P { int i = 1; template <class T> P(T &&) { i = 2; } }; struct H { P p; int k; };
struct Cv { int v = 0; Cv() {} template <class T> Cv(T &&) { v = 5; } template <class T> Cv &operator=(T &&) { v = 6; return *this; } }; struct Z { Cv c; };
struct Vb { template <class... A> Vb(A &&...); Vb(const Vb &) = delete; };
struct Ua { int n; Ua(int a, int = 0) : n(a) {} Ua(const Ua &o, int = 0) : n(o.n + 1) {} }; int byval(Ua a) { return a.n; }
struct U1 { U1() = default; U1(const U1 &) = delete; U1(U1 &&) = default; U1(int); int v = 1; }; struct U7 : U1 { using U1::U1; ~U7() = default; };
struct Uk { virtual void f() = 0; };
struct M { M() = default; M(M &&) = default; M &operator=(M &&) = default; };
template <int N> struct T { T<N - 1> a, b; }; template <> struct T<0> { M m; }; typedef T<14> X;
#define R(T) printf("%d%d%d%d%d%d ", (int)__is_constructible(T), (int)__is_constructible(T, T), (int)__is_constructible(T, const T &), (int)__is_constructible(T, T &), (int)__is_assignable(T &, T), (int)__is_assignable(T &, const T &))
int main() {
  P a(1); P b(static_cast<P &&>(a)); printf("%d %d%d %d%d ", b.i, cc<P>(0), ca<P>(0), cc<H>(0), ca<H>(0));
  Cv c; Cv d(static_cast<Cv &&>(c)); d = static_cast<Cv &&>(c); printf("%d %d%d %d%d\n", d.v, cc<Cv>(0), ca<Cv>(0), cc<Z>(0), ca<Z>(0));
  R(Vb); R(Ua); R(U7); R(Uk); R(X); Ua u(1); printf("%d %d\n", byval(u), (int)__is_constructible(U7, int));
}
