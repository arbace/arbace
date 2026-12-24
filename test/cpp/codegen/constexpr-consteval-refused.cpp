// an unfolded constexpr variable whose initializer asks whether it is constant-evaluated, through std::is_constant_evaluated()
// or if consteval, is refused by name (review CT3): run at run time it would answer the run time's, 0.6 for g++'s 0.3
#include <cstdio>
#include <type_traits>
constexpr long double f() { if (std::is_constant_evaluated()) return 1.0L; return 2.0L; }
constexpr long double x = f() * 0.1L * 3;
constexpr int g() { if (!std::is_constant_evaluated()) std::puts("run-time"); return 1; }
constexpr long double y = g() * 0.1L * 3;
int main() { std::printf("%f %f\n", (double)x, (double)y); }
