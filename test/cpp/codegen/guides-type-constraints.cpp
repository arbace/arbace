// The type-constraints of a deduction guide's own template-head, `template <Int T> A(T, T) -> A<long>;`, and of a constructor's: with
// arguments, abbreviated, of a pack, through an alias template. The guide had been taken for any type without a word (cpp-guides-1225, a58e's b6).
extern "C" int printf(const char *, ...);
template <class, class> inline constexpr bool Is = false; template <class T> inline constexpr bool Is<T, T> = true;
template <class T> concept Int = Is<T, int> || Is<T, long>; template <class T, class U> concept Same = Is<T, U>;
template <class T> struct A { T v[2]; A(T, T) { } }; template <Int T> A(T, T) -> A<long>;
template <class T> struct B { T v[2]; B(T, T) { } }; template <class T> requires Int<T> B(T, T) -> B<long>;
template <class T> struct C { T v[2]; C(T, T) { } }; template <Same<int> T> C(T, T) -> C<long>;
template <class T> struct D { T v[2]; D(T, T) { } }; D(Int auto, auto) -> D<long>;
template <class T> struct E { T v[2]; template <class... U> E(T, U...) { } }; template <class T, Int... U> E(T, U...) -> E<long>;
template <class T> struct F { T v[2]; F(...) { } template <Int U> F(U, U) { } }; template <class U> F(U, U) -> F<U>;
template <class T = char> struct G { T v[2]; template <Int U> G(U) { } G(...) { } }; template <class T> G(T, T) -> G<T>;
template <class T> using W = A<T>;
int main() { A a(1, 2); A a2(1.f, 2.f); B b(1, 2); B b2(1.f, 2.f); C c(1, 2); C c2(1L, 2L); C c3('a', 'b'); D d(1, 2); D d2(1.f, 2.f);
  E e('a', 1, 2); E e2('a', 1, 2.f); E e3('a'); F f(1, 2); F f2(1.0, 2.0); G g(1); G g2(1.f); W w(1, 2); W w2(1.f, 2.f);
  printf("%d%d %d%d %d %d %d\n", (int)sizeof a, (int)sizeof a2, (int)sizeof b, (int)sizeof b2, (int)sizeof c, (int)sizeof c2, (int)sizeof c3);
  printf("%d %d %d %d %d\n", (int)sizeof d, (int)sizeof d2, (int)sizeof e, (int)sizeof e2, (int)sizeof e3);
  printf("%d %d %d %d %d %d\n", (int)sizeof f, (int)sizeof f2, (int)sizeof g, (int)sizeof g2, (int)sizeof w, (int)sizeof w2); }
