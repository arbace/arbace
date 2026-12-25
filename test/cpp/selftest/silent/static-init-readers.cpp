// cpp-static-init-1225: the value found in place is every reader's: an array's bound, a template's argument, an enumerator, a class template's instance's
// auto member, its address; and a namespace-scope constant keeps the answer of its own place. Each had asked f again, with the whole class
extern "C" int printf(const char *, ...);
template <class T> T &&dv(); template <class T> constexpr auto ret(int) -> decltype((void)dv<T &>().m, 1) { return 1; } template <class T> constexpr int ret(...) { return 0; } template <int N> struct I { static constexpr int v = N; }; template <auto V> constexpr int nt = V + 1;
struct L; constexpr int gl = ret<L>(0); const int gm = ret<L>(0); struct A { int m; static constexpr int x = ret<A>(0); static const int y = ret<A>(0); static constexpr int z = I<x>::v + nt<y> + I<ret<A>(0)>::v; int k[x + 1]; enum { e = y + 1 }; }; struct L { int m; };
template <class T> struct TT { int b[A::x + 1]; int c[gl + 1]; static constexpr int s = I<A::x>::v * 10 + I<gm>::v; };
int n1() { printf("%d %d %d %d %d %d %d %d %d\n", A::x, A::y, A::z, (int)sizeof(A::k), (int)A::e, I<A::x>::v, nt<A::y>, (int)sizeof(TT<int>), TT<int>::s + I<gl>::v); return 0; }
template <class T> struct S { T m; static constexpr auto y = ret<S>(0); static constexpr auto d = 0.5 + ret<S>(0); static constexpr const auto z = ret<S>(0) + y; static inline auto w = ret<S>(0); int k[y + 1]; };
static_assert(S<int>::y == 0 && S<int>::d == 0.5); constexpr double q = S<char>::d; int at(const int *p) { return *p; } double ad(const double *p) { return *p; }
int main() { n1(); printf("%d %g %d %d %d %d %g %d %g\n", S<int>::y, S<int>::d, S<int>::z, S<int>::w, (int)sizeof(S<int>::k), at(&S<int>::y), ad(&S<long>::d), I<S<short>::y>::v, q); }
