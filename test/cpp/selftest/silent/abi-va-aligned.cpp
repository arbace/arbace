// c-va-align-1224: variadic arguments aligned at 16 bytes or more after one of 8 bytes and after seven: each at the next multiple of its
// alignment (x86-64 psABI 3.5.7), where va_arg looks for it, in ci's run as in g++ 15.2's and clang++ 23.1.5's, whose output this is.
// (va_arg of a scalar long double or __int128 the generator refuses by name.)
#include <stdarg.h>
#include <stdio.h>
struct alignas(16) A { long a, b, c; };
struct alignas(32) B { long a; char t[40]; };
struct alignas(64) C { int a; };
struct L { long double x; };
struct Q { __int128 x; long y; };
struct D : A { int d; };
static bool at(const void *p, unsigned long al) { return (unsigned long)p % al == 0; }
static void show(const char *f, va_list ap) {
  for (; *f; ++f) switch (*f) {
    case 'l': printf(" %ld", va_arg(ap, long)); break;
    case 'd': printf(" %g", va_arg(ap, double)); break;
    case 'A': { A a = va_arg(ap, A); printf(" {%ld %ld %ld}%d", a.a, a.b, a.c, at(&a, 16)); break; }
    case 'B': { B b = va_arg(ap, B); printf(" {%ld %s}%d", b.a, b.t, at(&b, 32)); break; }
    case 'C': { C c = va_arg(ap, C); printf(" {%d}%d", c.a, at(&c, 64)); break; }
    case 'L': { L l = va_arg(ap, L); printf(" {%Lg}", l.x); break; }
    case 'Q': { Q q = va_arg(ap, Q); printf(" {%ld %ld}", (long)q.x, q.y); break; }
    case 'D': { D d = va_arg(ap, D); printf(" {%ld %ld %d}", d.a, d.c, d.d); break; }
  }
}
struct P {
  int k;
  void pr(const char *f, ...) const {
    va_list ap, aq;
    va_start(ap, f); va_copy(aq, ap);
    printf("%d %s:", k, f); show(f, ap); va_end(ap);
    printf(" |"); show(f, aq); va_end(aq); puts("");
  }
};
template <class T> void row(const char *one, const char *seven, T t) {
  P p{1}; void (P::*m)(const char *, ...) const = &P::pr;
  p.pr(one, 1L, t, 9L);
  (p.*m)(seven, 1L, 2L, 3L, 4L, 5L, 6L, 7L, t, 1.5, t, 9L);
}
int main() {
  D d; d.a = 71; d.b = 72; d.c = 73; d.d = 74;
  row("lAl", "lllllllAdAl", A{11, 12, 13});
  row("lBl", "lllllllBdBl", B{21, "twenty-one"});
  row("lCl", "lllllllCdCl", C{31});
  row("lLl", "lllllllLdLl", L{4.5L});
  row("lQl", "lllllllQdQl", Q{51, 52});
  row("lDl", "lllllllDdDl", d);
  return 0;
}
