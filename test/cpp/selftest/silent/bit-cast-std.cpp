// cpp-ordinary-cures-1225: std::bit_cast of <bit>, a constant and at run time
#include <bit>
extern "C" int printf(const char *, ...);
constexpr auto k = std::bit_cast<unsigned long long>(1.0);
int main() { double d = 0.5; auto v = std::bit_cast<unsigned long long>(d); printf("%llx %llx %g\n", k, v, std::bit_cast<double>(v + (1ull << 52))); }
