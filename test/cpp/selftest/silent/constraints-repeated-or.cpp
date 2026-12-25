extern "C" int printf(const char *, ...);
// cpp-small-loud-1225: constraints of many atoms, and of many clauses whose disjunctions are named again and again (<ranges>'s _CachedPosition for a random access range): ordered by the clauses that no smaller one contains, "ambiguous partial specializations" before
template <class T, class U> concept same = __is_same(T, U);
template <class T> concept slike = same<T, int> || same<T, long> || same<T, short>; template <class T> concept ulike = same<T, unsigned> || same<T, char>;
template <class I> concept winc = slike<typename I::d> && requires(I i) { ++i; }; template <class I> concept inp = winc<I> && requires(I i) { *i; };
template <class I> concept inc = winc<I> && requires(I i) { i++; }; template <class I> concept fwd = inp<I> && inc<I> && (slike<typename I::d> || ulike<typename I::d>);
template <class I> concept bid = fwd<I> && winc<I> && requires(I i) { --i; }; template <class I> concept ran = bid<I> && inc<I> && slike<typename I::d> && requires(I i) { i - i; };
template <class T> struct C { static constexpr int v = 1; }; template <inp T> struct C<T> { static constexpr int v = 2; }; template <fwd T> struct C<T> { static constexpr int v = 3; }; template <ran T> requires (sizeof(T) < 100) struct C<T> { static constexpr int v = 4; };
template <class T> int f(T) { return 1; } template <fwd T> int f(T) { return 2; } template <ran T> int f(T) { return 3; }
template <class T> struct M { int g() requires inp<T> { return 1; } int g() requires ran<T> { return 2; } };
struct N {}; struct I { using d = long; I &operator++(); int operator*(); }; struct F : I { F operator++(int); F &operator++(); }; struct R : F { R &operator++(); R operator++(int); R &operator--(); int operator-(R); }; struct B : R { char c[200]; };
#define A(n) requires(T t) { t.v[n]; } &&
#define A8(n) A(n) A(n + 1) A(n + 2) A(n + 3) A(n + 4) A(n + 5) A(n + 6) A(n + 7)
template <class T> concept wide = A8(0) A8(8) A8(16) A8(24) A8(32) A8(40) A8(48) A8(56) A8(64) true; template <class T> concept wider = wide<T> && requires(T t) { t.z; };
template <class T> struct W { static constexpr int v = 1; }; template <wide T> struct W<T> { static constexpr int v = 2; }; template <wider T> struct W<T> { static constexpr int v = 3; }; struct X { int v[1]; }; struct Y : X { int z; };
int main() { printf("%d %d %d|", W<N>::v, W<X>::v, W<Y>::v); printf("%d %d %d %d %d\n", C<N>::v, C<I>::v, C<F>::v, C<R>::v, C<B>::v); printf("%d %d %d %d %d %d\n", f(N()), f(I()), f(F()), f(R()), M<F>().g(), M<R>().g()); }
