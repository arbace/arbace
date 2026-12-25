// va-closures-1225: a variadic closure whose parameter's type holds `->`, and a generic one: a call with more arguments than parameters was
// refused, "no operator()". g++ 15.2's output, clang++ 23's too.
#include <stdarg.h>
extern "C" int printf(const char *, ...);
struct P { int x; long y; };
struct A16 { long a, b; };
template <class T> int through(T n) {
  auto l = [](T k, ...) { va_list ap; va_start(ap, k); int s = 0; for (int i = 0; i < (int)k; i++) s = s * 10 + va_arg(ap, int); va_end(ap); return s; };
  return l(n, 7, 8, 9);
}
int main() {
  P v{3, 4}, *p = &v;
  auto a = [](decltype(p->x) n, ...) { va_list ap; va_start(ap, n); int s = 0; while (n--) s = s * 10 + va_arg(ap, int); va_end(ap); return s; };
  auto b = [p](decltype(p->y) n, ...) -> decltype(p->y) { va_list ap; va_start(ap, n); double d = va_arg(ap, double); va_end(ap); return (long)(d * 10) + n + p->x; };
  auto c = [](auto n, ...) { va_list ap; va_start(ap, n); int s = 0; for (int i = 0; i < (int)n; i++) s = s * 10 + va_arg(ap, int); va_end(ap); return s + (int)sizeof n; };
  auto d = []<class T>(T n, const char *f, ...) -> T { va_list ap; va_start(ap, f); A16 q = va_arg(ap, A16); double e = va_arg(ap, double); va_end(ap); return n + (T)q.b + (T)e; };
  int (*fp)(int, int) = [](int i, int j) { return i - j; };
  auto g = [](auto... xs) { return (int)sizeof...(xs); };
  printf("%d %ld %d %d\n", a(3, 1, 2, 3), b(5L, 2.5), c(2, 4, 5), c(3L, 4, 5, 6));
  printf("%ld %g %d %d %d %d\n", d(1L, "x", A16{2, 30}, 4.0), d(0.5, "x", A16{2, 3}, 4.0), through(3), through(2L), fp(9, 4), g(1, 2, 3));
}
