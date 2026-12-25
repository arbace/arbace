// [dcl.struct.bind]/3-5, tuple_size first asked through its const form, and last: <utility>'s partial specialization of `const T` asks
// tuple_size<T> in its alias's default argument, written before the class's own (cpp-tuple-point-1225: members read, no get called).
#include <array>
#include <tuple>
#include <utility>
extern "C" int printf(const char *, ...);
template <class T> struct G { T x, y; template <int I> T get() const { return (I ? y : x) + 100; } };
template <class T> struct F { T x, y; template <int I> T get() const { return (I ? y : x) + 200; } };
struct W { int x, y; template <int I> int get() const { return (I ? y : x) + 300; } }; struct V { int x, y; template <int I> int get() const { return (I ? y : x) + 400; } };
template <class T> struct std::tuple_size<G<T>> { static constexpr std::size_t value = 2; }; template <std::size_t I, class T> struct std::tuple_element<I, G<T>> { using type = T; };
template <class T> struct std::tuple_size<F<T>> { static constexpr std::size_t value = 2; }; template <std::size_t I, class T> struct std::tuple_element<I, F<T>> { using type = T; };
template <> struct std::tuple_size<W> { static constexpr std::size_t value = 2; }; template <std::size_t I> struct std::tuple_element<I, W> { using type = int; };
template <> struct std::tuple_size<V> { static constexpr std::size_t value = 2; }; template <std::size_t I> struct std::tuple_element<I, V> { using type = int; };
struct A { G<char> g[2]; std::pair<int, long> p[2]; int n[2]; };
int main() {
  G<int> g{1, 2}; const F<int> f{3, 4}; W w{5, 6}; const V v{7, 8};
  { const auto &[a, b] = g; printf("%d %d ", a, b); } { const auto [a, b] = g; printf("%d %d ", a, b); } { auto &[a, b] = g; printf("%d %d ", a, b); } { auto [a, b] = g; printf("%d %d\n", a, b); }
  { const auto [a, b] = f; printf("%d %d ", a, b); } { auto &&[a, b] = f; printf("%d %d ", a, b); } { auto [a, b] = f; printf("%d %d\n", a, b); }
  { const auto &[a, b] = w; printf("%d %d ", a, b); } { auto &&[a, b] = W{1, 2}; printf("%d %d ", a, b); } { auto &[a, b] = v; printf("%d %d\n", a, b); }
  const std::tuple<int, char, long> t{1, 'c', 3}; { const auto &[a, b, c] = t; printf("%d %c %ld ", a, b, c); } { auto [a, b, c] = t; a = 9; printf("%d %c %ld ", a, b, c); }
  std::tuple<short, int> t2{4, 5}; { auto &[a, b] = t2; b = 6; } { const auto &[a, b] = t2; printf("%d %d\n", a, b); }
  std::array<int, 2> r{7, 8}; { const auto &[a, b] = r; printf("%d %d ", a, b); } { auto &[a, b] = r; a = 1; } { const auto [a, b] = r; printf("%d %d\n", a, b); }
  std::pair<int, long> p{9, 10}; { const auto &[a, b] = p; printf("%d %ld ", a, b); } { auto &[a, b] = p; b = 2; } { const auto [a, b] = p; printf("%d %ld\n", a, b); }
  const A m{{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}, {9, 10}}; for (const auto &[a, b] : m.g) printf("%d %d ", a, b); for (const auto &[a, b] : m.p) printf("%d %ld ", a, b);
  { const auto &[a, b] = m.n; printf("%d %d ", a, b); } { const auto &[a, b, c] = m; printf("%d %ld %d\n", (int)a[1].x, b[0].second, c[1]); }
  printf("%d %d %d\n", (int)std::tuple_size<const G<long>>::value, (int)std::tuple_size_v<const std::array<int, 5>>, (int)std::tuple_size<volatile F<char>>::value); }
