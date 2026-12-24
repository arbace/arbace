// noexcept(e) of a lambda's call reads the lambda-declarator's noexcept (review CT2): g++ gives 0 1 1 0 1 1
#include <cstdio>
int touch() { return 1; }
int touchn() noexcept { return 1; }
int main() {
  auto nl = []() noexcept { return 1; };
  auto ml = []() { return 1; };
  int x = 2;
  auto cl = [&]() noexcept { return x; };
  std::printf("%d %d %d %d %d %d\n", (int)noexcept(touch()), (int)noexcept(touchn()), (int)noexcept(nl()), (int)noexcept(ml()), (int)noexcept(cl()), (int)noexcept([]() noexcept { return 1; }()));
}
