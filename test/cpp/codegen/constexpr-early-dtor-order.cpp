// an ordered unfolded constexpr variable is stored first, but its destructor is registered at its declaration's place
// (review CT4): the exit prints ~m2 ~L ~m1, as g++ and clang
#include <cstdio>
#include <type_traits>
struct L { long double v; constexpr ~L() { if (!std::is_constant_evaluated()) std::puts("~L"); } };
struct M { const char *n; ~M() { std::puts(n); } };
M m1{"~m1"};
constexpr L l = {0.1L * 3};
M m2{"~m2"};
int main() { std::printf("%f\n", (double)l.v); }
