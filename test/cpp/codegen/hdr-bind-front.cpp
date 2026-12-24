// cpp-this-param-1224: std::bind_front, whose libstdc++ call operator has an explicit object parameter (`this _Self &&__self`), with a function, pointers
// to members through an object, a pointer and std::ref, a function object's qualified operators and one bound object kept const
#include <cstdio>
#include <functional>
struct M { int v; int g(int x) const { return v + x; } int h(int x, int y) { return v += x * y; } }; int f3(int a, int b, int c) { return a * 100 + b * 10 + c; }
struct R { int operator()(int a) & { return a + 1; } int operator()(int a) const & { return a + 2; } int operator()(int a) && { return a + 3; } };
int main() {
  auto a = std::bind_front(f3, 1, 2); printf("%d\n", a(3)); printf("%d\n", std::bind_front(f3)(4, 5, 6)); auto c = std::bind_front(&M::g, M{7}); printf("%d\n", c(1));
  M m{1}; auto d = std::bind_front(&M::h, &m, 2); printf("%d\n", d(3)); printf("%d\n", m.v); auto e = std::bind_front(&M::h, std::ref(m)); printf("%d\n", e(1, 1)); printf("%d\n", m.v);
  auto g = std::bind_front(R{}); const auto &h = g; printf("%d %d %d\n", g(1), h(1), std::move(g)(1));
}
