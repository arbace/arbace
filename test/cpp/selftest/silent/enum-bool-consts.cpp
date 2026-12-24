// cpp-enum-bool-2-1224: the constants of `enum E : bool` read from the text (a template argument, an array bound, an alignment, a bit-field's width, an
// enumerator's value) convert to bool first, [expr.static.cast]/9: Q<(E)4>::v was 4 and Q<(E)4> another type than Q<T1>; `int a[(E)3 + 1]` had 4
// elements. The output is clang++ 23.1.5's (-O0 and -O2); g++ 15.2 keeps the low bit, so its (E)4 is 0. A floating value is truncated, as both do.
extern "C" int printf(const char *, ...); static void p(long x) { printf("%ld ", x); } static void nl() { printf("\n"); }
enum E : bool { F0, T1 }; enum class S : bool { N, Y };
template <class A, class B> constexpr bool same = false; template <class A> constexpr bool same<A, A> = true;
template <E e> struct Q { static constexpr int v = (int)e; }; template <class T, T t> struct K { static constexpr T v = t; };
template <E e> struct Sp { static constexpr int v = 1; }; template <> struct Sp<T1> { static constexpr int v = 50; };
template <E e> int id() { static int c = 0; return ++c; }
template <int n> struct W { using t = Q<(E)n>; char a[(E)n + 1]; };
template <E... es> struct L { static constexpr int s = (0 + ... + (int)es); }; template <auto v> struct A { static constexpr int k = (int)v; };
template <E e = (E)4> struct D { static constexpr int v = e; };
template <class T, int n> struct J { static constexpr int v = (int)static_cast<T>(n) + 1; using t = K<T, static_cast<T>(n)>; };
template <class T> struct V { static constexpr T a = (T)4; char c[(int)(T)4 + 1]; };
namespace n { enum E2 : bool { a, b }; template <E2 e> struct Q2 { static const int v = e; }; } using ET = E; typedef S ST;
int ga[(E)3 + 1]; struct G { char x[E(5) + 3]; int b : (E)3 + 1; }; enum { z = (E)5, y = (int)(S)9 + 3 }; enum R : bool { r0, r1 = (E)3 };
constexpr int g = 4; struct M { static constexpr int k = 6; static constexpr E e = (E)k; }; struct alignas((E)3 * 8) Al { char c; };
int main() {
  p(Q<(E)4>::v); p(same<Q<(E)4>, Q<T1>>); p(same<Q<static_cast<E>(2)>, Q<T1>>); p(same<Q<E(6)>, Q<T1>>); p(same<Q<(E)0>, Q<F0>>); nl();
  p((int)K<S, (S)2>::v); p(same<K<S, (S)2>, K<S, S::Y>>); p(same<K<S, (ST)4>, K<S, S::Y>>); p(same<Q<(ET)4>, Q<T1>>); p(Sp<(E)4>::v); nl();
  p(n::Q2<(n::E2)4>::v); p(same<n::Q2<static_cast<n::E2>(4)>, n::Q2<n::b>>); id<(E)8>(); p(id<T1>()); id<E(0)>(); p(id<F0>()); nl();
  int a[(E)3 + 1]; p(sizeof a / 4); p(sizeof ga / 4); p(sizeof(G::x)); char c[static_cast<E>(300) + 2]; p(sizeof c); int (*q)[(E)3 + 1] = &a; p(sizeof *q / 4); nl();
  p(same<W<4>::t, Q<T1>>); p(sizeof(W<4>)); p(sizeof(W<0>)); p(W<8>::t::v); p(L<(E)4, F0, (E)7>::s); p(same<L<(E)4, (E)0>, L<T1, F0>>); nl();
  p(same<A<(E)4>, A<T1>>); p(A<(S)4>::k); p(same<A<(bool)4>, A<true>>); p(D<>::v); p(same<D<>, D<T1>>); nl();
  p(J<E, 4>::v); p(J<S, 4>::v); p(J<bool, 4>::v); p(same<J<E, 4>::t, K<E, T1>>); p(sizeof(V<E>)); p(sizeof(V<S>)); p(sizeof(V<bool>)); p(sizeof(V<int>)); nl();
  p(same<Q<(E)g>, Q<T1>>); p(same<Q<(E)M::k>, Q<T1>>); p(same<Q<M::e>, Q<T1>>); p(same<Q<(E)(g + 2)>, Q<T1>>); p(same<Q<(E)sizeof(int)>, Q<T1>>); p(same<Q<(E)-1>, Q<T1>>); nl();
  p(Q<(E)0.5>::v); p(Q<(E)1.5>::v); p(z); p(y); p(r1); p(alignof(Al)); switch (1) { case (E)7: p(77); } static_assert((E)9 + 1 == 2); nl();
}
