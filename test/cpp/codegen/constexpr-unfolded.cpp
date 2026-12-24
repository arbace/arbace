// a constexpr variable whose initializer the code generator does not fold (a long double product the evaluator's double
// does not hold) is refused by name when its dynamic initialization would be unordered or partially ordered
// ([basic.start.dynamic]/1): here an inline variable; a variable template's specialization is refused alike
#include <cstdio>
inline constexpr long double x = 0.1L * 3;
template <class T> constexpr T y = T(0.1L) * 3;
int main() { std::printf("%Lf %Lf\n", x, y<long double>); }
