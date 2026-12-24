// a macro-expanded noexcept inside the operand, and an alias's function type's specifier met in it; by the standard
// 0 1 0 | 0 1 | 0
#include <cstdio>
#include <type_traits>
#define NXP(e) noexcept(e)
#define NXK noexcept
void fx() noexcept {}
void gx() {}
void (*gp)() = gx;
using NxF = void (*)() noexcept(noexcept(gp()));
int main() {
  auto m1 = []() noexcept(NXP(gp())) {};
  auto m2 = []() noexcept(NXP(fx())) {};
  auto m3 = []() NXK(noexcept(gp())) {};
  auto a1 = []() noexcept(std::is_nothrow_invocable_v<NxF>) {};
  auto a2 = []() noexcept(std::is_nothrow_invocable_v<void (*)() noexcept>) {};
  std::printf("%d %d %d | %d %d | %d\n", (int)noexcept(m1()), (int)noexcept(m2()), (int)noexcept(m3()), (int)noexcept(a1()),
              (int)noexcept(a2()), (int)std::is_nothrow_invocable_v<NxF>);
}
