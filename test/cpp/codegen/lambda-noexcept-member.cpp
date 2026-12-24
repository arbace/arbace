// a lambda-declarator's operand naming an enclosing local, a capture, a member through this; by [expr.unary.noexcept]: 1 0 | 1 0
#include <cstdio>
void m(int) noexcept {}
void t(int) {}
struct S {
  void f() noexcept {}
  void g() {}
  int run() { auto a = [this]() noexcept(noexcept(f())) {}; auto b = [this]() noexcept(noexcept(g())) {}; return (int)noexcept(a()) * 10 + (int)noexcept(b()); }
};
int main() {
  int k = 0;
  auto w1 = [k]() noexcept(noexcept(m(k))) {};
  auto w2 = [&k]() noexcept(noexcept(t(k))) {};
  S s; int r = s.run();
  std::printf("%d %d | %d %d\n", (int)noexcept(w1()), (int)noexcept(w2()), r / 10, r % 10);
}
