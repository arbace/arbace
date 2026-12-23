// a constexpr variable whose initializer the code generator does not fold (a long double product the evaluator's double
// does not hold) is refused by name, never initialized at run time out of the order its readers read it in
#include <cstdio>
constexpr long double x = 0.1L * 3;
int main() { std::printf("%Lf\n", x); }
