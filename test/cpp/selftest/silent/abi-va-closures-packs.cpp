// va-closures-1225: a closure whose parameters are a pack, `[](A... a)`, is not variadic, though its type's text ends in `...)` as one's does: a
// float, a char and a short reach it at their own types, and it converts to a pointer to function; with C's ellipsis after the pack it is variadic.
#include <stdarg.h>
#include <stdio.h>
static int kind(float) { return 1; }
static int kind(double) { return 2; }
static int kind(char) { return 3; }
static int kind(int) { return 4; }
static int kind(short) { return 5; }
template <class R, class... A> struct W {
  static R apply(R (*p)(A...), A... a) { return p(a...); }
  static R run(A... a) {
    auto l = [](A... b) -> R { int r = 0; ((r = r * 10 + kind(b)), ...); double s = 0; ((s += b), ...); return R(r * 1000 + s * 4); };
    R (*p)(A...) = [](A... b) -> R { int r = 0; ((r = r * 10 + kind(b)), ...); return R(r); };
    return l(a...) * 100000 + p(a...) + apply([](A...) -> R { return R(sizeof...(A)); }, a...);
  }
  static R both(A... a) {
    auto v = [](int n, A... b, ...) -> R { va_list ap; va_start(ap, n); int k = va_arg(ap, int); double d = va_arg(ap, double); va_end(ap); return R(k * 10 + d); };
    return v(1, a..., 7, 5.0f);
  }
};
int main() {
  printf("%ld\n", W<long, float, char, short>::run(1.5f, 'a', 3));
  printf("%ld %ld\n", W<long, double>::run(2.25), W<long, int>::both(1));
  auto g = [](auto... b) { int r = 0; ((r = r * 10 + kind(b)), ...); return r; };
  printf("%d\n", g(1.0f, 'c', short(2)));
  return 0;
}
