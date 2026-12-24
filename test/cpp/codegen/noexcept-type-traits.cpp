// the library's traits over noexcept function types; by [meta.rel], [meta.trans.ptr] and [except.spec]: 1 0 1 | 1 0 | 1 0 1
#include <cstdio>
#include <type_traits>
using NP = void (*)() noexcept;
using GP = void (*)();
void fx() noexcept {}
std::add_pointer_t<void() noexcept> ap = fx;
std::add_pointer_t<void()> ag = fx;
std::decay_t<void() noexcept> dd = fx;
int main() {
  std::printf("%d %d %d | %d %d | %d %d %d\n", (int)std::is_nothrow_invocable_v<NP>, (int)std::is_nothrow_invocable_v<GP>, (int)std::is_nothrow_invocable_v<void (&)() noexcept>,
              (int)noexcept(std::declval<NP>()()), (int)noexcept(std::declval<GP>()()), (int)noexcept(ap()), (int)noexcept(ag()), (int)noexcept(dd()));
}
