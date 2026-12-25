// A class template's argument deduction within a requirement and as an expression, <ranges>'s filter_view and subrange (cpp-struct-bind-1225): the
// concept had been false for filter_view, so that `iota | filter` had no operator|, and subrange of an array had been the array's bytes.
#include <ranges>
#include <algorithm>
extern "C" int printf(const char *, ...);
namespace r = std::ranges; struct F { bool operator()(int n) const { return n % 2; } }; struct N { };
using I = r::iota_view<int, int>;
template <class R, class P> concept can = requires { r::filter_view(std::declval<R>(), std::declval<P>()); };
template <class R> concept sub = requires { r::subrange(std::declval<R>()); };
template <class... T> auto low(T... s) { return r::min({(unsigned long)s...}); }
int main() {
  printf("%d%d%d%d%d %d\n", can<I, F>, can<I, const F &>, can<I &, F>, can<I, N>, can<int, F>, sub<int>);
  int a[3] = {1, 2, 3}; auto s = r::subrange(a); auto t = r::subrange(a, a + 2); std::initializer_list<unsigned long> l = {5ul, 2ul}; auto u = r::subrange(l);
  printf("%d %d %d %lu %d\n", (int)s.size(), (int)t.size(), (int)(u.end() - u.begin()), *u.begin(), s.begin() == a);
  printf("%lu %lu %lu\n", r::min({5ul, 2ul}), r::max({1ul, 4ul, 2ul}), low(7, 3u));
  for (int i : r::filter_view(I(1, 9), F())) printf("%d ", i);
  for (int i : std::views::iota(1, 9) | std::views::filter([](int n) { return n % 2; })) printf("%d ", i);
  for (int i : std::views::iota(1, 4) | std::views::transform([](int n) { return n * n; })) printf("%d ", i);
  printf("\n"); }
