// an ordered constexpr variable whose initializer the code generator does not fold (a long double product the evaluator's
// double does not hold) is initialized ahead of every other dynamic initialization of its unit: `early`'s initializer
// reads x through read(), defined after x, and sees 0.3, not zero
#include <cstdio>
long double read();
long double early = read();
constexpr long double x = 0.1L * 3;
long double read() { return x; }
int main() { std::printf("%Lf %Lf\n", early, x); }
