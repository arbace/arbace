extern "C" int printf(const char *, ...);
// cpp-static-init-1225: nor is a class complete in its own array bounds, enumerators, bit-field widths, aliases and static_asserts, asked by a template's
// substitution ([class.mem.general]/7), whether or not the template was asked before or after with it complete; a class within it that is, is
template <class T> T &&dv(); template <class T, class = void> struct D { static constexpr int v = 0; }; template <class T> struct D<T, decltype((void)dv<T &>().m)> { static constexpr int v = 1; }; template <class T> constexpr auto f(int) -> decltype((void)dv<T &>().m, 1) { return 1; } template <class T> constexpr int f(...) { return 0; }
template <int N> struct I { static constexpr int v = N; };
struct A { int m; int b : 1 + f<A>(0); I<f<A>(0)> i; static_assert(!f<A>(0)); using T = I<f<A>(0)>; enum { e = f<A>(0) }; int k[1 + f<A>(0)]; };
struct B { int m; enum { a = sizeof(m), b = sizeof(int[2]) }; int k[sizeof(m)]; struct N { int m; }; enum { c = f<N>(0), d = sizeof(N) }; int j[1 + f<N>(0)]; };
struct L; constexpr int g1 = f<L>(0); int early(int (*)[1 + f<L>(0)]); struct L { int m; }; constexpr int g2 = f<L>(0);
struct C { int m; struct N { int m; static_assert(!f<C>(0)); static_assert(!f<N>(0)); }; static_assert(f<N>(0)); int g() { static_assert(f<C>(0)); return 1; } }; static_assert(f<C>(0) && f<C::N>(0));
int main() { printf("%d %d %d %d %d\n", decltype(A::i)::v, A::T::v, A::e, (int)sizeof(A::k), f<A>(0)); printf("%d %d %d %d %d %d %d %d\n", B::a, B::b, B::c, B::d, (int)sizeof(B), g1, g2, C().g()); }
