// The standard's iterator concepts of a class with a second assignment operator from basic_string_view, as <format>'s
// _Sink_iter has: string_view's range constructor's requires-clause, asked through ranges::swap's noexcept, had dropped
// ranges::swap's operator() in the code generator, and swappable, movable, weakly_incrementable and output_iterator answered
// false -- std::format's __format::__write no candidate, std::print's ranges::copy "no operator()" (cpp-iter-concepts-1223)
#include <concepts>
#include <iterator>
#include <string_view>
#include <cstdio>
template <class T> class Sink {
  T *p = nullptr;
public:
  using difference_type = std::ptrdiff_t;
  Sink() = default;
  explicit Sink(T *q) : p(q) {}
  Sink &operator=(T c) { *p++ = c; return *this; }
  constexpr Sink &operator=(std::basic_string_view<T> s) { for (T c : s) *p++ = c; return *this; }
  Sink &operator*() { return *this; }
  Sink &operator++() { return *this; }
  Sink operator++(int) { return *this; }
};
using I = Sink<char>;
static_assert(std::swappable<I>);
static_assert(std::movable<I>);
static_assert(std::weakly_incrementable<I>);
static_assert(std::input_or_output_iterator<I>);
static_assert(std::indirectly_writable<I, const char &>);
static_assert(std::output_iterator<I, const char &>);
int main() {
  char buf[8] = {};
  I a(buf), b(buf + 4);
  std::ranges::swap(a, b);
  *a++ = 'x';
  b = std::string_view("ab");
  std::printf("%d %d %d [%s] [%s]\n", (int)std::swappable<I>, (int)std::output_iterator<I, const char &>,
              (int)std::output_iterator<I, int>, buf, buf + 4);
  return 0;
}
