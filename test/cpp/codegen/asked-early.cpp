// cpp-atom-memo-1224: an answer remembered is one no later question changes. asks: a constraint's atom whose first asker meets a candidate's
// signature that does not analyze (Rev's operator- beside It's own) had been false for that type alone, It<char>, and stayed so.
// early: a conversion judged before the class's definition had been the answer after it. open: a concept asked while the class is
// being defined. sizes: sizeof of a class not defined yet is ill-formed, a substitution's failure; it had been 1.
extern "C" int printf(const char *, ...);
namespace asks {
template <class T, class U> inline constexpr bool same = false; template <class T> inline constexpr bool same<T, T> = true; template <class T, class U> concept Same = same<T, U>;
template <class T> struct Rev { T t; auto base() const { return t; } typename T::in in; };
template <class T> struct It { T *p; long operator-(It o) const { return p - o.p; } bool operator<(It o) const { return p < o.p; } };
template <class T, class U> auto operator-(const Rev<T> &x, const Rev<U> &y) -> decltype(y.in.base().at() - x.in.base().at()) { return 0; }
template <class T> auto dist(const Rev<T> &x) -> decltype(x.in.get()->n); template <class T> long dist(It<T>) { return 3; }
template <class T> auto pick(T x) -> decltype(x.a.b().c); template <class T> int pick(It<T>) { return 1; }
template <class T> concept Diff = requires(const T a, const T b) { { a - b } -> Same<long>; };
template <class T> concept Dist = requires(T a) { { dist(a) } -> Same<long>; } && true;
template <class T> concept Pick = requires(T a) { pick(a); };
template <class T> concept Not = !requires(T a) { a - 1.5; };
inline void run() { using I = It<char>; using J = It<int>; printf("%d%d %d%d %d%d %d%d %d%d ", Diff<I>, Diff<J>, Dist<I>, Dist<J>, Pick<I>, Pick<J>, Pick<int>, Diff<int *>, Not<I>, Not<int>);
  printf("%d%d %d\n", Diff<I>, Dist<I>, Diff<const I>); }
}
namespace early {
template <class T> T &&dv(); template <bool B, class T = int> struct en {}; template <class T> struct en<true, T> { using type = T; };
struct Any { template <class T, typename en<(sizeof(T) > 0)>::type = 0> Any(T &); }; char f(Any);
struct To { template <class T, typename en<(sizeof(T) > 0)>::type = 0> operator T *(); };
struct L { template <class T, typename en<(sizeof(T) > 0)>::type = 0> L(T &, int); }; char h(L);
template <class T> char g(T *);
struct B; struct D; struct M;
template <class T> auto tf(int) -> decltype(f(dv<T &>())); template <class T> long tf(long);
template <class T> auto th(int) -> decltype(h({dv<T &>(), 1})); template <class T> long th(long);
char q(D *); long q(...);
template <int N> struct I { static constexpr int v = N; };
using C0 = I<sizeof(tf<B>(0))>; using D0 = I<sizeof(q(dv<To>()))>; using E0 = I<sizeof(th<M>(0))>;
struct B { int i; }; struct D { int i; }; struct M { int i; };
using C1 = I<sizeof(tf<B>(0))>; using D1 = I<sizeof(q(dv<To>()))>; using E1 = I<sizeof(th<M>(0))>;
inline void run() { printf("%d %d | %d %d | %d %d\n", C0::v, C1::v, D0::v, D1::v, E0::v, E1::v); }
}
namespace open {
template <class T> T &&dv();
template <class T> concept HasB = requires(T t) { t.b(); };
template <class T> concept Sz = sizeof(T) > 0;
template <class T> struct P { static constexpr int v = 1; }; template <HasB T> struct P<T> { static constexpr int v = 2; };
template <class T> struct R { static constexpr int v = 1; }; template <class T> requires HasB<T> struct R<T> { static constexpr int v = 2; };
template <class T> struct V { char u(int) requires HasB<T>; long u(...); template <class U> auto w(U x) -> decltype(x.b()); long w(...); int k() { return sizeof(dv<T>().u(1)); } };
struct X : V<X> { int b(); }; struct Y : V<Y> { }; template <class T> struct Z : V<Z<T>> { T b(); };
inline void run() { X x; Y y; Z<int> z; printf("%d %d %d | %d %d %d %d | %d %d\n", x.k(), y.k(), z.k(), P<X>::v, R<X>::v, P<Y>::v, R<Z<int>>::v, (int)sizeof(x.w(x)), HasB<Z<int>>); }
}
namespace sizes {
struct B; template <class T, int = sizeof(T)> char a(T *); template <class T> long a(const volatile T *);
template <class T> auto b(T *) -> decltype(sizeof(T), char()); template <class T> long b(const volatile T *);
template <int> struct I {}; template <class T> char c(T *, I<sizeof(T)> * = 0); template <class T> long c(const volatile T *);
template <class T> concept K = requires { sizeof(T); }; template <class T> concept J = sizeof(T) > 0; struct B2; struct B3; template <class T> struct Z { static constexpr int v = K<T> + 2 * J<T>; };
template <class T, class = void> struct W { static constexpr int v = 0; }; template <class T> struct W<T, decltype(void(sizeof(T)))> { static constexpr int v = 1; };
inline void run() { B *p = 0; int *i = 0; printf("%d%d%d ", (int)sizeof(a(p)), (int)sizeof(b(p)), (int)sizeof(c(p)));
  printf("%d%d%d ", (int)sizeof(a(i)), (int)sizeof(b(i)), (int)sizeof(c(i)));
  printf("%d%d %d%d\n", Z<B2>::v, Z<int>::v, W<B3>::v, W<int>::v); }
}
int main() { asks::run(); early::run(); open::run(); sizes::run(); }
