// where a noexcept-specifier is (reviews): a requires-expression before a lambda's parameter clause skipped whole (a, c), a
// trailing requires-clause's (b); a trailing return type's noexcept its type's (get4); a call through a pointer to a
// function that may throw (gp); by [except.spec] and [expr.unary.noexcept]: 0 0 1 | 0 1 | 0
#include <cstdio>
struct W { void f() noexcept {} };
void fx() noexcept {}
auto get4() -> void (*)() noexcept { return fx; }
auto get5() noexcept -> void (*)() { return fx; }
void gx() {}
void (*gp)() = gx;
int main() {
  auto a = []<class T> requires requires (T t) { { t.f() } noexcept; } (T x) { return 0; };
  auto b = [](auto x) requires requires { { x.f() } noexcept; } { return 0; };
  auto c = []<class T> requires requires (T t) { t.f(); } (T x) noexcept { return 0; };
  auto l = []() noexcept(noexcept(gp())) {};
  std::printf("%d %d %d | %d %d | %d\n", (int)noexcept(a(W{})), (int)noexcept(b(W{})), (int)noexcept(c(W{})), (int)noexcept(get4()),
              (int)noexcept(get5()), (int)noexcept(l()));
}
