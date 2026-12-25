// c-va-align-cx-1224: va_arg of GNU's complex values where their classes put them (it had been refused), and variadic lambdas, g++ 15.2's and clang++
// 23.1.5's output; a call of one had been refused, "no operator()".
#include <stdarg.h>
#include <stdio.h>
static void f(const char *w, ...) {
  va_list ap; va_start(ap, w);
  for (; *w; ++w) switch (*w) {
    case 'l': printf(" %ld", va_arg(ap, long)); break;
    case 'f': { _Complex float c = va_arg(ap, _Complex float); printf(" (%g %g)", __real__ c, __imag__ c); break; }
    case 'd': { _Complex double c = va_arg(ap, _Complex double); printf(" (%g %g)", __real__ c, __imag__ c); break; }
    case 'D': { _Complex long double c = va_arg(ap, _Complex long double); printf(" (%Lg %Lg)", __real__ c, __imag__ c); break; }
    case 'i': { _Complex int c = va_arg(ap, _Complex int); printf(" (%d %d)", __real__ c, __imag__ c); break; }
    case 'L': { _Complex long c = va_arg(ap, _Complex long); printf(" (%ld %ld)", __real__ c, __imag__ c); break; }
  }
  puts(""); va_end(ap);
}
template <class C, class T> C mk(T a, T b) { C c; __real__ c = a; __imag__ c = b; return c; }
inline auto adder() { return [](int n, ...) { va_list ap; va_start(ap, n); long r = 0; while (n--) r = r * 10 + va_arg(ap, long); va_end(ap); return r; }; }
inline auto two() { auto a = [](int) { return 1; }; auto b = [](int, ...) { return 2; }; auto c = [](...) { return 3; }; return a(0) * 100 + b(0, 1, 2) * 10 + c(4, 5.0); }
struct S { int k; long m() { auto l = [this](int n, ...) -> long { va_list ap; va_start(ap, n); double d = va_arg(ap, double); long x = va_arg(ap, long); va_end(ap); return k * 100 + long(d) * 10 + x + n; }; return l(1, 2.0, 3L); } };
int main() {
  auto cf = mk<_Complex float>(1.5f, 2.5f); auto cd = mk<_Complex double>(3.5, 4.5); auto cD = mk<_Complex long double>(5.5L, 6.5L); auto ci = mk<_Complex int>(7, 8); auto cl = mk<_Complex long>(9L, 10L);
  f("lflflflflflflflflfl", 1L, cf, 2L, cf, 3L, cf, 4L, cf, 5L, cf, 6L, cf, 7L, cf, 8L, cf, 9L, cf, 10L);
  f("ldldldldldl", 1L, cd, 2L, cd, 3L, cd, 4L, cd, 5L, cd, 6L);
  f("lDlDl", 1L, cD, 2L, cD, 3L); f("lilililililil", 1L, ci, 2L, ci, 3L, ci, 4L, ci, 5L, ci, 6L, ci, 7L); f("lLlLlLl", 1L, cl, 2L, cl, 3L, cl, 4L);
  int q = 5; auto cap = [&q](int n, ...) { va_list ap; va_start(ap, n); q += va_arg(ap, int); va_end(ap); }; cap(0, 6);
  printf("%ld %d %ld %d\n", adder()(3, 1L, 2L, 3L), two(), S{4}.m(), q);
}
