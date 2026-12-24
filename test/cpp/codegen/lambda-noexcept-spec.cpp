// noexcept(e) of a lambda's call reads the lambda-declarator's own noexcept-specifier (review CT2-a, CT2-b): noexcept(true) and
// noexcept(false), a generic lambda, a mutable one, a trailing return type, a noexcept parameter type that does not count,
// noexcept(e) of a constant e; g++ prints 1 0 1 1 0 1 and 0 1 0
#include <cstdio>
void fn() noexcept {}
void one() {
  auto a = []() noexcept(true) { return 1; };
  auto b = []() noexcept(false) { return 1; };
  auto c = [](auto x) noexcept { return x; };
  auto d = [n = 0]() mutable noexcept { return ++n; };
  auto e = [](int x) -> int { return x; };
  auto f = [](int x) noexcept -> int { return x; };
  std::printf("%d %d %d %d %d %d\n", (int)noexcept(a()), (int)noexcept(b()), (int)noexcept(c(1)), (int)noexcept(d()), (int)noexcept(e(1)), (int)noexcept(f(1)));
}
void two() {
  auto l = [](void (*p)() noexcept) { p(); };
  auto m = []() noexcept(sizeof(int) == 4) { return 1; };
  auto o = [](int (*q)(int) noexcept, int y) { return q(y); };
  std::printf("%d %d %d\n", (int)noexcept(l(fn)), (int)noexcept(m()), (int)noexcept(o(nullptr, 1)));
}
int main() { one(); two(); }
