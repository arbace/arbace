// cpp-static-init-1225: and a member declared before: the class is incomplete to every template that asks, but a concept's own expression, where g++ and
// clang++ see it; whoever asks later (A::x read in main had answered anew, with the whole class). An own member's in the class itself is no question.
extern "C" int printf(const char *, ...);
template <class T> T &&dv();
template <class T, int N, class = void> struct D { static constexpr int v = 0; };
template <class T, int N> struct D<T, N, decltype((void)dv<T &>().m)> { static constexpr int v = 1; };
template <class T, int N, class = void> struct Z { static constexpr int v = 0; };
template <class T, int N> struct Z<T, N, decltype((void)sizeof(T))> { static constexpr int v = 1; };
template <class T> concept HasM = requires(T t) { t.m; };
template <class T> concept All = HasM<T> && requires(T &t) { requires HasM<T>; t.f(1); T::g(); typename T::ty; };
template <class T> constexpr int fn() { return requires(T t) { t.m; }; }
template <class T> struct W { static constexpr int v = requires(T t) { t.m; }; };
template <class T> constexpr int var = requires(T t) { t.m; };
template <class T> constexpr auto ret(int) -> decltype((void)dv<T &>().m, 1) { return 1; }
template <class T> constexpr int ret(...) { return 0; }
template <class T> constexpr int par(T *, decltype(dv<T &>().m) *) { return 1; }
template <class T> constexpr int par(T *, ...) { return 0; }
struct P { int v; };
struct A { int m; int f(int); static int g(); using ty = int; static constexpr int a = fn<A>(), b = W<A>::v, c = var<A>, d = ret<A>(0), e = par((A *)nullptr, nullptr); static constexpr bool h = HasM<A>, i = All<A>; static constexpr P p{ret<A>(0)}; static constexpr double u = ret<A>(0); };
struct B { static constexpr int a = fn<B>(), b = W<B>::v, c = var<B>, d = ret<B>(0), e = par((B *)nullptr, nullptr); static constexpr bool h = HasM<B>; int m; };
// (another class than the member's: as it is at the member's place, a variable template's answer too)
template <class T> constexpr int tv = D<T, 1>::v; template <class T> constexpr int tz = Z<T, 1>::v; template <class T> constexpr auto ta = D<T, 2>::v + 0;
struct L; constexpr P pp{D<L, 3>::v}; constexpr int arr[2] = {Z<L, 3>::v, 7}; constexpr int g() { return pp.v * 10 + arr[0]; }
constexpr double pd = ret<L>(0) + 2.0 * Z<L, 4>::v;
struct C { static constexpr int x = tv<L>, y = tz<C>, z = ta<L> + ta<C>, w = g() + pp.v; int m; };
struct L { int m; };
static_assert(A::u == 0 && pd == 0 && A::d == 0 && A::p.v == 0); constexpr double au = A::u + pd;
struct O { struct A { static constexpr int x = D<O, 1>::v, s = Z<O, 1>::v; int m; }; int m; static constexpr int z = Z<A, 2>::v + D<A, 2>::v; };
struct N { static constexpr P p{D<N, 1>::v}; static constexpr int k = p.v + 1; enum { e = k }; int a[k]; static constexpr int t = sizeof(a); int m; };
int main() {
  printf("%d %d %d %d %d %d %d %d\n", A::a, A::b, A::c, A::d, A::e, A::h, A::i, A::p.v);
  printf("%d %d %d %d %d %d\n", B::a, B::b, B::c, B::d, B::e, B::h);
  printf("%d %d %d %d %d %d %d %d\n", C::x, C::y, C::z, C::w, tv<L>, tz<C>, tv<C>, tz<L>);
  printf("%d %d %d %d %d %g %g %g\n", O::A::x, O::A::s, O::z, N::k, N::t, A::u, pd, au);
}
