// a body analyzed while a lambda-declarator's noexcept operand is judged is no part of the operand (review N2d): g<int>'s
// `noexcept(fp())` of `void (*fp)() noexcept`, made for l3's operand and called after; by [expr.unary.noexcept]: 1 1 | 1 1
#include <cstdio>
void fx() noexcept {}
void (*fp)() noexcept = fx;
template <class T> int tf(T) noexcept { return (int)noexcept(fp()); }
int main() {
  auto g = [](auto) noexcept { return (int)noexcept(fp()); };
  auto l3 = [g]() noexcept(noexcept(g(1))) {};
  auto l4 = []() noexcept(noexcept(tf(1))) {};
  std::printf("%d %d | %d %d\n", g(1), tf(1), (int)noexcept(l3()), (int)noexcept(l4()));
}
