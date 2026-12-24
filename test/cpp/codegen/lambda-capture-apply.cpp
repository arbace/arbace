// a generic lambda capturing by the default `&`, whose operator() is first instantiated for its deduced return type inside
// std::apply's and std::invoke's decltype: its body reads the captures, not the enclosing function's parameter ("no address
// for p" before; <memory_resource>'s uninitialized_construct_using_allocator, memory_resource.use)
#include <cstdio>
#include <functional>
#include <tuple>
int *m(int *p) { return std::apply([&](auto... xs) { *p = (xs + ...); return p; }, std::tuple<int, int>(1, 2)); }
template <class T> T *n(T *p) { return std::invoke([&](auto... xs) { *p = T((xs + ...)); return p; }, 3, 4); }
int main() {
  int x = 0, y = 0;
  m(&x); n(&y);
  std::printf("%d %d\n", x, y);
}
