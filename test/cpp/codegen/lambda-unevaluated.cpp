// cpp-headers-8-1224: a closure in an unevaluated operand captures what its body names, so its size and type are those of the same one evaluated,
// and an enclosing lambda captures it too
extern "C" int printf(const char *, ...);
template <class T> int sz() { T x{}; return sizeof([=] { return x; }) * 100 + sizeof([&] { return x; }) * 10 + sizeof([](T y) { return y; }); }
struct S { int k = 3; int m() { return sizeof([this] { return k; }) + sizeof([*this] { return k; }); } int d() { return sizeof([=, this] { return k; }); } };
int main() {
  int x = 1; long l = 2; printf("%d %d %d\n", (int)sizeof([=] { return x; }), (int)sizeof([&] { return x; }), (int)sizeof([=] { return x + l; }));
  auto f = [=] { return (int)sizeof([=] { return l; }); }; printf("%d %d\n", (int)sizeof(f), f()); auto g = [=] { return (int)sizeof([=] { return l; }) + x; }; printf("%d %d\n", (int)sizeof(g), g());
  decltype([=] { return l; }) *p = nullptr; printf("%d %d\n", (int)sizeof(*p), (int)noexcept([=]() noexcept { return x; }())); printf("%d %d\n", sz<int>(), sz<short>()); printf("%d %d\n", S().m(), S().d());
  printf("%d\n", (int)sizeof([=] { return sizeof(x); })); printf("%d\n", (int)sizeof([=](auto y) { return x + y; })); decltype([](int a) { return a + 1; }) q; printf("%d\n", q(4));
}
