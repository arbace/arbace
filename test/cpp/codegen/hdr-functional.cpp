// <functional>: std::bind (its _Bind's operator() templates no candidates of the calls of _Mu inside it, which had instantiated without end),
// of a function with values and placeholders and of a member function; std::function of a function, a closure and nullptr.
#include <functional>
extern "C" int printf(const char *, ...);
int sub(int a, int b) { return a - b; }
struct S { int k = 7; int m(int x) const { return x + k; } };
int main(int c, char **) {
  using namespace std::placeholders;
  S s;
  auto a = std::bind(sub, 7, 3); auto b = std::bind(sub, _2, _1); auto d = std::bind(&S::m, &s, _1);
  printf("%d %d %d\n", a(), b(1, 5), d(8));
  std::function<int(int)> f = c > 0 ? std::function<int(int)>([](int x) { return x * 2; }) : nullptr, g = nullptr;
  std::function<int(int, int)> h = sub; std::function<int(int)> i = d;
  printf("%d %d %d %d %d\n", f(4), f != nullptr, g ? 1 : 0, h(9, 4), i(1));
}
