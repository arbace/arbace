// Partial specializations ordered when one ends in a pack: a pack expansion of the argument list deduces no parameter that is no pack,
// [temp.deduct.type]/9, [temp.spec.partial.order]; <ranges>'s _Partial, "ambiguous partial specializations" until cpp-slow-1225.
template <class A, class... As> concept simple = A::simp || A::template simpt<As...>;
template <class T> inline constexpr bool triv = __is_trivially_copyable(T);
template <class A, class... As> struct P { static constexpr int v = 0; };
template <class A, class X> struct P<A, X> { static constexpr int v = 1; };
template <class A, class... As> requires simple<A, As...> && (triv<As> && ...) struct P<A, As...> { static constexpr int v = 2; };
template <class A, class X> requires simple<A, X> && triv<X> struct P<A, X> { static constexpr int v = 3; };
template <class A, class... As> struct Q { static constexpr int v = 0; };
template <class A, class... As> struct Q<A *, As...> { static constexpr int v = 1; };
template <class A, class X> struct Q<A *, X> { static constexpr int v = 2; };
template <class A, class X, class... As> struct Q<A *, X, X, As...> { static constexpr int v = 3; };
template <class A, class X> struct Q<A *, X, X> { static constexpr int v = 4; };
template <int... N> struct S { static constexpr int v = 0; }; template <int A, int... N> struct S<A, N...> { static constexpr int v = 1; }; template <int A> struct S<A, A> { static constexpr int v = 2; };
struct S1 { static constexpr bool simp = true; }; struct S2 { template <class...> static constexpr bool simpt = true; static constexpr bool simp = false; };
struct S3 { static constexpr bool simp = false; template <class...> static constexpr bool simpt = false; };
extern "C" int printf(const char *, ...);
int main() {
  printf("%d %d %d %d %d\n", P<S1, int>::v, P<S1, int, int>::v, P<S2, int>::v, P<S3, int>::v, P<S3>::v);
  printf("%d %d %d %d %d %d\n", Q<int>::v, Q<int *>::v, Q<int *, char>::v, Q<int *, char, int>::v, Q<int *, char, char>::v, Q<int *, char, char, int>::v);
  printf("%d %d %d %d\n", S<>::v, S<1>::v, S<1, 1>::v, S<1, 2>::v);
}
