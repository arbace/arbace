// cpp-words-2-1224 (ab0c's a1, a2): constexpr locals of the library's types -- string_view, array sorted by a lambda, pair, tuple,
// optional, variant -- whose initializers reach __builtin_is_constant_evaluated() in the library alone: today's code, which main
// builds (12bca87c7f had refused them)
#include <array>
#include <tuple>
#include <optional>
#include <variant>
#include <string_view>
#include <utility>
#include <algorithm>
extern "C" int printf(const char *, ...);
static void a1() { constexpr std::string_view s = "abc"; constexpr std::string_view t("abcd", 2); printf("%d %d %c\n", (int)s.size(), (int)t.size(), s[1]); }
struct V { int a, b; constexpr V(int x) : a(x), b(x * 2) {} };
int main() { a1(); constexpr std::array<int, 3> a = {3, 1, 2}; constexpr auto b = [] { std::array<int, 3> r{3, 1, 2}; std::sort(r.begin(), r.end()); return r; }(); constexpr std::pair<int, std::string_view> p{1, "xy"}; constexpr std::tuple<int, char, double> t{1, 'c', 2.5}; constexpr std::optional<int> o = 3; constexpr std::optional<int> n; constexpr std::optional<std::string_view> os = "hey"; constexpr std::variant<int, double> v = 2.5; constexpr int m = std::max({1, 5, 2}); constexpr auto sz = std::string_view("hello").find('l');
printf("%d %d %d %d %d\n", a[0], b[0], p.first, (int)p.second.size(), (int)std::get<1>(t)); printf("%d %d %d %g %d %d\n", *o, n.has_value(), (int)os->size(), std::get<1>(v), m, (int)sz); }
