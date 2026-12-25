// `I<a, b...>` and `I<a, b>` of values are two partial specializations, not one declared twice, and function templates are ordered by a pack inside
// an argument list, f(L<A...>), f(L<A, B...>), f(L<A, B>), [temp.deduct.type]/9 (cpp-guides-1225).
extern "C" int printf(const char *, ...); template <class...> struct L {}; template <int...> struct N {};
template <int...> struct I { static constexpr int v = 0; }; template <int a, int b> struct I<a, b> { static constexpr int v = 2; }; template <int a, int... b> struct I<a, b...> { static constexpr int v = 1; }; template <int a> struct I<a, a> { static constexpr int v = 3; };
template <class T> struct t1 {}; template <class T> struct t2 {};
template <int... A> int f(N<A...>) { return 1; } template <int A, int... B> int f(N<A, B...>) { return 2; } template <int A, int B> int f(N<A, B>) { return 3; }
template <class A, class... B> int h(L<A *, B...> &) { return 1; } template <class A, class B> int h(L<A *, B> &) { return 2; } template <class... B> int h(const L<B...> &) { return 0; }
template <class A, class... B> int k(L<L<A, B...>, int>) { return 1; } template <class A, class B> int k(L<L<A, B>, int>) { return 2; } template <class... B> int k(L<L<B...>, int>) { return 0; }
int main() { L<int *, char> p; L<int *> q; L<> e; printf("%d%d%d%d\n", I<>::v, I<1>::v, I<1, 2>::v, I<1, 1>::v);
  printf("%d%d%d%d %d%d%d %d%d%d\n", f(N<>{}), f(N<1>{}), f(N<1, 2>{}), f(N<1, 2, 3>{}), h(p), h(q), h(e), k(L<L<>, int>{}), k(L<L<int>, int>{}), k(L<L<int, int>, int>{})); }
