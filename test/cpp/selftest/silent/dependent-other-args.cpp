// `typename te<T>::type` inside te<T *>, and tf<T *>'s inside tf<T>: another specialization of the class's own name, known at its instantiation
// alone (va-closures-1225; before, "'type' in 'te' does not name a type", which g++ and clang++ do not say).
#include <stdio.h>
template <class T> struct te { using type = T; static constexpr int depth = 0; };
template <class T> struct te<T *> { using type = typename te<T>::type; static constexpr int depth = te<T>::depth + 1; };
template <int N> struct fa { using t = typename fa<N - 1>::t; static constexpr long v = N * fa<N - 1>::v; };
template <> struct fa<0> { using t = short; static constexpr long v = 1; };
template <class T, class... R> struct last { using type = typename last<R...>::type; };
template <class T> struct last<T> { using type = T; };
int main() {
  te<int ***>::type x = 3;
  printf("%d %d %zu\n", x, te<int ***>::depth, sizeof(te<char **>::type));
  printf("%zu %ld\n", sizeof(fa<4>::t), fa<5>::v);
  printf("%zu\n", sizeof(last<int, long, char>::type));
}
