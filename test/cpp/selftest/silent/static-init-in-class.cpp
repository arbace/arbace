// cpp-static-init-1225 (ab0c): a static member's initializer in its class is no complete-class context, [class.mem.general]/7: evaluated where it stands,
// the class as it is there, and what D answered then is kept, whoever asks later. It had been evaluated with the whole class, silently.
extern "C" int printf(const char *, ...);
template <class T> T &&dv();
template <class T, int N, class = void> struct D { static constexpr int v = 0; };
template <class T, int N> struct D<T, N, decltype((void)dv<T &>().m)> { static constexpr int v = 1; };
template <class T, int N, class = void> struct E { static constexpr int v = 0; };
template <class T, int N> struct E<T, N, decltype((void)sizeof(typename T::type))> { static constexpr int v = 1; };
template <class T, int N, class = void> struct Z { static constexpr int v = 0; };
template <class T, int N> struct Z<T, N, decltype((void)sizeof(T))> { static constexpr int v = 1; };
template <class T> concept HasM = requires(T t) { t.m; };
template <class T> constexpr int f() { return D<T, 1>::v; }
template <class T> struct P { static constexpr int d = D<T, 2>::v; static constexpr int e = d + 10; int q; };
struct M { int m; };
struct A { static constexpr int x = D<A, 1>::v; static constexpr auto y = D<A, 3>::v; static const int z = D<A, 4>::v; static constexpr int a[2] = {D<A, 5>::v, 5}; int m; };
struct C { static constexpr int x = E<C, 1>::v; using type = int; static constexpr int y = E<C, 2>::v; };
struct G { static constexpr int x = Z<G, 1>::v; static constexpr int w = Z<M, 1>::v; int m; };
struct K { static inline int x = D<K, 1>::v; static inline const double d = D<K, 2>::v; static thread_local inline int t = D<K, 3>::v; static constexpr int g = f<K>() + 2 * f<M>(); int m; };
struct Q { static constexpr M p{D<Q, 1>::v}; static constexpr int x = p.m + 7; static constexpr int y = P<Q>::e; static constexpr auto l = [](int a) { return a + D<Q, 3>::v; }; int m; };
struct R { static constexpr bool x = HasM<R>; int m; static constexpr bool y = HasM<M>; };
struct O { struct A { static constexpr int x = D<A, 1>::v; int m; }; int m; static constexpr int q = D<A, 2>::v; };
static_assert(A::x == 0 && A::z == 0 && C::y == 1 && G::x == 0);
int main() {
  printf("%d %d %d %d %d %d\n", A::x, A::y, A::z, A::a[0], D<A, 1>::v, D<A, 9>::v);
  printf("%d %d %d %d\n", C::x, C::y, G::x, G::w);
  printf("%d %g %d %d\n", K::x, K::d, K::t, K::g);
  printf("%d %d %d %d\n", Q::p.m, Q::x, Q::y, Q::l(1));
  printf("%d %d %d %d\n", R::x, R::y, O::A::x, O::q);
}
