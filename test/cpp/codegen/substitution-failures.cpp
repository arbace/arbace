// What a program asks by substitution failure ([temp.deduct.general]/8): the detection idioms, a default nobody names, an alias that
// drops its argument, deleted functions, rvalues and const operands. The code generator had answered "well-formed" to most of them
// without a word (fault-classes-1223)
extern "C" int printf(const char *, ...);
template <class T> T &&dv();
namespace A {
struct Y { int m; typedef int t; }; struct N {};
template <class A, class = decltype(dv<A>().m)> char a(int); template <class A> long a(...);
template <class A, class = typename A::t> char b(int); template <class A> long b(...);
template <class A, class B = decltype(dv<A>().m)> char c(B *); template <class A> long c(...);
template <class A, int = sizeof(dv<A>().m)> char d(int); template <class A> long d(...);
template <class...> using V = void; template <class...> struct MV { typedef void type; };
template <class A, class = void> struct E { enum { v = 0 }; }; template <class A> struct E<A, V<typename A::t>> { enum { v = 1 }; };
template <class A, class = void> struct F { enum { v = 0 }; }; template <class A> struct F<A, typename MV<typename A::t>::type> { enum { v = 1 }; };
template <class A, class = void> struct G { enum { v = 0 }; }; template <class A> struct G<A, typename MV<decltype(dv<A>().m)>::type> { enum { v = 1 }; };
template <class A, class = void> struct J { enum { v = 0 }; }; template <class A> struct J<A, decltype((void)dv<A>().m)> { enum { v = 1 }; };
template <class A, class = void> struct L { enum { v = 0 }; }; template <class A> struct L<A, V<decltype(dv<A>().m)>> { enum { v = 1 }; };
template <class A> V<decltype(dv<A>().m)> *q(A *); template <class A> char q(...); template <class A, class = V<decltype(dv<A>().m)>> char r(int); template <class A> long r(...);
int run() {  printf("q %d %d r %d %d\n", sizeof(q<N>((N *)0)) == 8, sizeof(q<Y>((Y *)0)) == 8, (int)sizeof(r<N>(0)), (int)sizeof(r<Y>(0))); printf("a %d b %d c %d d %d E %d F %d G %d J %d L %d\n", (int)sizeof(a<N>(0)), (int)sizeof(b<N>(0)), (int)sizeof(c<N>(0)), (int)sizeof(d<N>(0)), (int)E<N>::v, (int)F<N>::v, (int)G<N>::v, (int)J<N>::v, (int)L<N>::v);
printf("a %d b %d c %d d %d E %d F %d G %d J %d L %d\n", (int)sizeof(a<Y>(0)), (int)sizeof(b<Y>(0)), (int)sizeof(c<Y>(0)), (int)sizeof(d<Y>(0)), (int)E<Y>::v, (int)F<Y>::v, (int)G<Y>::v, (int)J<Y>::v, (int)L<Y>::v);  return 0; }
}
namespace B {
struct Y { int m; int g(int) { return 1; } }; struct N {}; struct NC { NC(const NC &) = delete; NC() {} };
template <class A, class = decltype(dv<A>().m)> char a1(int); template <class A> long a1(...);
template <class A> auto a2(int) -> decltype(dv<A>().m, char()); template <class A> long a2(...);
template <class A, class = decltype(dv<A>().g(1))> char a3(int); template <class A> long a3(...);
template <class A> auto a4(int) -> decltype(A(dv<const A &>()), char()); template <class A> long a4(...);
template <class A> auto a5(A *p) -> decltype(*p = *p, char()); long a5(...);
template <class A> char a6(decltype(++dv<A>()) *); template <class A> long a6(...);
template <class...> using V = void;
template <class A, class = void> struct H { enum { v = 0 }; }; template <class A> struct H<A, V<decltype(dv<A>().m)>> { enum { v = 1 }; };
template <class A, class = void> struct K { enum { v = 0 }; }; template <class A> struct K<A, V<decltype(A(dv<const A &>()))>> { enum { v = 1 }; };
template <class A, class = void> struct I { enum { v = 0 }; }; template <class A> struct I<A, V<decltype(dv<const A &>() = 1)>> { enum { v = 1 }; };
int run() {
  printf("%d %d\n", (int)sizeof(a1<Y>(0)), (int)sizeof(a1<N>(0)));
  printf("%d %d\n", (int)sizeof(a2<Y>(0)), (int)sizeof(a2<N>(0)));
  printf("%d %d\n", (int)sizeof(a3<Y>(0)), (int)sizeof(a3<N>(0)));
  printf("%d %d\n", (int)sizeof(a4<Y>(0)), (int)sizeof(a4<NC>(0)));
  printf("%d %d\n", (int)sizeof(a5((int *)0)), (int)sizeof(a5((const int *)0)));
  printf("%d %d\n", (int)H<Y>::v, (int)H<N>::v);
  printf("%d %d\n", (int)K<Y>::v, (int)K<NC>::v);
  printf("%d\n", (int)I<int>::v);
  return 0;
}
}
namespace C {
struct D { D(int) {} D(double) = delete; };
struct E { E(const E &) = delete; E(int) {} };
struct M { M(int) {} M(M &&) = delete; M(const M &) {} };
int f(int) { return 1; } int f(double) = delete;
struct G { int g(int) { return 1; } int g(double) = delete; };
struct O { int v; }; int operator+(O, int) { return 1; } int operator+(O, double) = delete;
struct C { operator int() { return 1; } operator double() = delete; };
template <class T, class A, class = decltype(T(dv<A>()))> char ct(int); template <class T, class A> long ct(...);
template <class A, class = decltype(f(dv<A>()))> char cf(int); template <class A> long cf(...);
template <class A, class = decltype(dv<G>().g(dv<A>()))> char cg(int); template <class A> long cg(...);
template <class A, class = decltype(dv<O>() + dv<A>())> char co(int); template <class A> long co(...);
void take(D); template <class A, class = decltype(take(dv<A>()))> char cv(int); template <class A> long cv(...);
int pick(D) { return 1; } int pick(...) { return 2; }
void td(double); void ti(int);
template <class A, class = decltype(td(dv<A>()))> char cd(int); template <class A> long cd(...);
int run() {
  printf("%d %d\n", (int)sizeof(ct<D, int>(0)), (int)sizeof(ct<D, double>(0)));
  printf("%d %d\n", (int)sizeof(ct<E, int>(0)), (int)sizeof(ct<E, const E &>(0)));
  printf("%d %d\n", (int)sizeof(ct<M, const M &>(0)), (int)sizeof(ct<M, M>(0)));
  printf("%d %d\n", (int)sizeof(cf<int>(0)), (int)sizeof(cf<double>(0)));
  printf("%d %d\n", (int)sizeof(cg<int>(0)), (int)sizeof(cg<double>(0)));
  printf("%d %d\n", (int)sizeof(co<int>(0)), (int)sizeof(co<double>(0)));
  printf("%d %d\n", (int)sizeof(cv<int>(0)), (int)sizeof(cv<double>(0)));
  printf("%d\n", (int)sizeof(cd<C>(0)));
  printf("%d %d %d\n", (int)__is_constructible(D, double), (int)__is_constructible(M, M), (int)__is_convertible(double, D));
  return 0;
}
}
int main() { A::run(); B::run(); C::run(); return 0; }
