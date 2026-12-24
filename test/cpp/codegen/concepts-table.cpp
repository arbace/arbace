// the concepts table's rows g++ answers and the code generator had not: destructible<void> (a requires-parameter of
// void), default_initializable of const int and int *const (a const default-initialization); and iota_view<int, int>'s
// forward_range, its iterator's constrained operator++(int) taken
#include <concepts>
#include <ranges>
#include <cstdio>
template <class T> constexpr bool des = false;
template <class T> requires requires(T &t) { { t.~T() } noexcept; } constexpr bool des<T> = true;
template <class T> constexpr bool refok = false;
template <class T> requires requires(T &t) { t; } constexpr bool refok<T> = true;
template <class T> concept DI = requires { T{}; (void) ::new T; };
template <class T> char rv(T &); template <class T> long rv(...);
struct Empty {}; struct HasInt { int i; }; struct HasInit { int i = 0; };
int main() {
  std::printf("iota %d %d\n", (int)std::ranges::forward_range<std::ranges::iota_view<int, int>>, (int)std::destructible<void>);
  std::printf("des %d %d %d refok %d %d\n", (int)des<void>, (int)des<int>, (int)des<Empty>, (int)refok<void>, (int)refok<int>);
  std::printf("DI %d %d %d %d %d %d\n", (int)DI<int>, (int)DI<const int>, (int)DI<int *const>, (int)DI<const Empty>,
         (int)DI<const HasInt>, (int)DI<const HasInit>);
}
