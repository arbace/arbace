// c-va-align-1224: classes aligned at 16 bytes that travel in registers, where ci lays their parts as va_arg looks for them: at a multiple of 16, whole
// (abi-va-registers-odd, -half: where it does not, refused by name; the psABI's va_arg finds them in the register save area, which ci has not).
#include <stdarg.h>
#include <stdio.h>
struct alignas(16) E { long a, b; };
struct alignas(16) G { double a, b; };
struct alignas(16) M { long a; double b; };
struct S1 { __int128 v; };
static long f(const char *t, ...) {
  long r = 0;
  va_list ap; va_start(ap, t);
  for (; *t; ++t) switch (*t) {
    case 'l': r = r * 10 + va_arg(ap, long); break;
    case 'd': r = r * 10 + (long)va_arg(ap, double); break;
    case 'E': { E s = va_arg(ap, E); r = (r * 10 + s.a) * 10 + s.b; break; }
    case 'G': { G s = va_arg(ap, G); r = (r * 10 + (long)s.a) * 10 + (long)s.b; break; }
    case 'M': { M s = va_arg(ap, M); r = (r * 10 + s.a) * 10 + (long)s.b; break; }
    case 'S': { S1 s = va_arg(ap, S1); r = r * 10 + (long)s.v; break; }
  }
  va_end(ap);
  return r;
}
int main() {
  printf("%ld %ld\n", f("llEl", 1L, 2L, E{3, 4}, 5L), f("EldGd", E{1, 2}, 3L, 4.0, G{5, 6}, 7.0));
  printf("%ld %ld\n", f("dlMdlS", 1.0, 2L, M{3, 4}, 5.0, 6L, S1{7}), f("llllEdlGM", 1L, 2L, 3L, 4L, E{5, 6}, 7.0, 8L, G{9, 1}, M{2, 3}));
  return 0;
}
