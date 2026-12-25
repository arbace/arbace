// cpp-headers-5-1224: std::visit, one variant and two: its table of the visitor's instances is a constant of the program (functions'
// addresses stored by assignments in a constexpr function), had been refused by name.
#include <variant>
extern "C" int printf(const char *, ...);
struct F { int operator()(int i) const { return i; } int operator()(double d) const { return (int)(d * 2); } int operator()(char c) const { return -c; } };
int main() { std::variant<int, double, char> v = 4, w = 2.5, u = 'a'; printf("%d %d %d\n", std::visit(F{}, v), std::visit(F{}, w), std::visit(F{}, u));
  printf("%d\n", std::visit([](auto a, auto b) { return (int)(a + b); }, v, w)); std::visit([](auto &x) { x = 1; }, v); printf("%d %d\n", (int)v.index(), std::get<0>(v)); }
