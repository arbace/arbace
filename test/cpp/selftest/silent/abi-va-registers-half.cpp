// va-closures-1225: classes aligned at 16 bytes of one part of eight, in one register: in memory each takes two slots, so what follows one starts
// a slot further (c-va-align-1224 refused them). With registers run out, a class byval between them, a member pointer, an empty class, a call
// through a pointer, a member function and a closure.
#include <stdarg.h>
#include <stdio.h>
struct alignas(16) D { double a; };
struct alignas(16) L { long a; };
struct alignas(16) E { long a, b; };
struct alignas(16) Q { int a; };
struct V { __int128 v; };
struct B { long v[3]; };
struct Z {};
struct K {
  int m(int x) { return x; }
  long f(const char *t, ...);
};
struct P { int (K::*f)(int); };
static long go(const char *t, va_list ap) {
  long r = 0;
  for (; *t; ++t) switch (*t) {
    case 'i': r = r * 10 + va_arg(ap, int); break;
    case 'd': r = r * 10 + (long)va_arg(ap, double); break;
    case 'D': r = r * 10 + (long)va_arg(ap, D).a; break;
    case 'L': r = r * 10 + va_arg(ap, L).a; break;
    case 'Q': r = r * 10 + va_arg(ap, Q).a; break;
    case 'E': { E s = va_arg(ap, E); r = (r * 10 + s.a) * 10 + s.b; break; }
    case 'B': { B s = va_arg(ap, B); r = r * 10 + s.v[0] + s.v[1] + s.v[2]; break; }
    case 'Z': (void)va_arg(ap, Z); break;
    case 'x': r = r * 10 + (long)va_arg(ap, V).v; break;
    case 'p': { P p = va_arg(ap, P); K k; r = r * 10 + (k.*p.f)(7); break; }
  }
  return r;
}
static long f(const char *t, ...) { va_list ap; va_start(ap, t); long r = go(t, ap); va_end(ap); return r; }
long K::f(const char *t, ...) { va_list ap; va_start(ap, t); long r = go(t, ap); va_end(ap); return r; }
int main() {
  printf("%ld %ld %ld\n", f("iiDdi", 1, 2, D{3}, 4.0, 5), f("Lii", L{1}, 2, 3), f("iQiQ", 1, Q{2}, 3, Q{4}));
  printf("%ld %ld\n", f("LBLB", L{1}, B{{1, 0, 1}}, L{3}, B{{2, 1, 1}}), f("iDxLp", 1, D{2}, V{3}, L{4}, P{&K::m}));
  printf("%ld %ld\n", f("LLLLLLLiL", L{1}, L{2}, L{3}, L{4}, L{5}, L{6}, L{7}, 8, L{9}), f("iZLZi", 1, Z{}, L{2}, Z{}, 3));
  long (*p)(const char *, ...) = f; K k;
  auto c = [](const char *t, ...) { va_list ap; va_start(ap, t); long r = go(t, ap); va_end(ap); return r; };
  printf("%ld %ld %ld\n", p("iEDi", 1, E{2, 3}, D{4}, 5), k.f("QdE", Q{1}, 2.0, E{3, 4}), c("iLi", 1, L{2}, 3));
  return 0;
}
