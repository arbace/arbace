// cpp-variant-visit-1224: a class with an optional<string> and a variant<int, string> moved: <variant>'s visitors were refused
#include <cstdio>
#include <optional>
#include <variant>
#include <string>
struct A { std::optional<std::string> o; std::variant<int, std::string> v; }; int main() { A x{"opt", std::string("var")}; A y(std::move(x)); printf("%s %s\n", y.o->c_str(), std::get<1>(y.v).c_str()); x = std::move(y); printf("%s\n", x.o->c_str()); std::printf("%d%d\n", std::is_trivially_move_constructible_v<std::optional<int>>, std::is_trivially_copyable_v<std::variant<int, double>>); }
