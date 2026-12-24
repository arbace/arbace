#include <type_traits>
int puts(const char *); constexpr int g() { if (!std::is_constant_evaluated()) puts("r"); return 1; } constexpr int y = g();
int main() { }
