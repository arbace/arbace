// The same question about a class before its definition, in a member function's body and after it: an answer the code generator keeps while the class
// is unfinished does not outlive its completion (cpp-slow-1225). A conversion through a constructor template, a constraint's member, a
// partial specialization's match, a member class of a template, a base's member; each asked through a number of its own, so each is another
// specialization and only what is kept about the class could be old.
extern "C" int printf(const char *, ...);
template <class T> T &&dv();
struct Any { template <class T, class = decltype(static_cast<int>(dv<T &>()))> Any(T &) {} };
struct Mem { template <class T> requires requires(T &t) { t.m; } Mem(T &) {} };
int fa(Any); int ga(Mem);
template <class T, int N, class = void> struct FF { static constexpr int v = 0; };
template <class T, int N> struct FF<T, N, decltype((void)fa(dv<T &>()))> { static constexpr int v = 1; };
template <class T, int N, class = void> struct GG { static constexpr int v = 0; };
template <class T, int N> struct GG<T, N, decltype((void)ga(dv<T &>()))> { static constexpr int v = 1; };
template <class T, int N, class = void> struct DD { static constexpr int v = 0; };
template <class T, int N> struct DD<T, N, decltype((void)dv<T &>().m)> { static constexpr int v = 1; };
struct S; constexpr int f0 = FF<S, 0>::v, d0 = DD<S, 0>::v;
struct S { operator int(); int m; static int in() { return 100 * FF<S, 1>::v + 10 * GG<S, 1>::v + DD<S, 1>::v; } };
constexpr int f1 = FF<S, 2>::v, g1 = GG<S, 2>::v, d1 = DD<S, 2>::v, f00 = FF<S, 0>::v;
struct HasInt { operator int(); int m; }; struct Bare { };
template <class T> struct Sub { struct N; static int early() { return FF<N, 0>::v; } struct N : T { }; static int r() { return 10 * FF<N, 1>::v + GG<N, 1>::v; } };
int main() {
  printf("%d %d %d %d %d %d %d\n", f0, d0, S::in(), f1, g1, d1, f00);
  printf("%d %d %d %d\n", Sub<HasInt>::early(), Sub<HasInt>::r(), Sub<Bare>::early(), Sub<Bare>::r());
}
