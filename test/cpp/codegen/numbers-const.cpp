// constexpr variables initialized from a long double literal converted to double or float, folded as clang folds them:
// <numbers>' pi = pi_v<double>, whose pi_v<double> = _Enable_if_floating<double>(3.14...L) had been initialized at run
// time and read by pi's own initialization before it ran (0.000000); a variable template through an alias, the same
#include <cstdio>
#include <numbers>
template <bool B, class T = void> struct ei {};
template <class T> struct ei<true, T> { using type = T; };
template <class T> using EF = typename ei<true, T>::type;
template <class T> inline constexpr T ev = EF<T>(2.718281828459045235360287471352662498L);
inline constexpr double e = ev<double>;
inline constexpr float ef = ev<float>;
constexpr double third = (double)0.333333333333333333333333333333L;
int main() {
  std::printf("%.6f %.6f %.6f\n", std::numbers::pi, std::numbers::e, std::numbers::sqrt2);
  std::printf("%.4f %.6f\n", (double)std::numbers::pi_v<float>, std::numbers::phi);
  std::printf("%.9f %.6f %.9f\n", e, (double)ef, third);
}
