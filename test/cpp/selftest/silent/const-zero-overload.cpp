// a constant variable's zero is no null pointer constant (CWG 903): overloads, SFINAE and templates in generated code
#include <cstdio>
struct B { int k; };
constexpr int N = 0;
const long L = 0;
enum { Z = 0 };
constexpr bool F = false;
template <int M> struct S { static constexpr int v = M; };
int f(int *) { return 1; }
int f(...) { return 2; }
int g(int B::*) { return 1; }
int g(...) { return 2; }
int h(void *) { return 1; }
int h(double) { return 2; }
template <class T> auto eq(T p) -> decltype(p == N, 1) { return 1; }
int eq(...) { return 2; }
template <class T> constexpr bool C = requires(T p) { p == N; };
template <class T> constexpr bool D = requires(T p) { p == 0; };
template <int M> int t() { return f(M); }
int main() {
  int *p = nullptr;
  std::printf("%d %d %d %d %d\n", f(N), f(L), f(Z), f(F), f(0));
  std::printf("%d %d %d\n", g(N), g(S<0>::v), g(0));
  std::printf("%d %d\n", h(N), h(Z));
  std::printf("%d %d %d\n", eq(p), C<int *>, D<int *>);
  std::printf("%d %d %d\n", t<0>(), f(N + 0), f(1 - 1));
}
