/* The arguments of a call in a static executable (doc/core/BACKEND-PILOT.md §29.4): a wide one of more or fewer limbs than its
   parameter's, and __builtin_va_arg_pack (a pack passed on within
   another is left out: gcc's answer changes with its -O level). gcc 15.2.0 -O0 -std=gnu23 -static, calls.out its output. */
#include <stdio.h>
#include <stdarg.h>
static unsigned long f65(_BitInt(65) v) { return (unsigned long)v * 5 ^ (unsigned long)(v >> 64); }
static unsigned long f300(_BitInt(300) v) { return (unsigned long)v * 5 ^ (unsigned long)(v >> 64) * 3 ^ (unsigned long)(v >> 250); }
struct s3 { char b[3]; }; struct s40 { long v[5]; };
/* by its letters: i int, l long, d double, L long double, s, S the structures */
static unsigned long sum(const char *t, ...) {
  va_list a; unsigned long h = 7; va_start(a, t);
  for (; *t; t++) switch (*t) {
    case 'i': h = h * 31 + va_arg(a, int); break; case 'l': h = h * 31 + va_arg(a, long); break;
    case 'd': h = h * 31 + (long)(va_arg(a, double) * 64); break; case 'L': h = h * 31 + (long)(va_arg(a, long double) * 64); break;
    case 's': { struct s3 v = va_arg(a, struct s3); h = h * 31 + v.b[0] + v.b[1] * 3 + v.b[2] * 5; break; }
    case 'S': { struct s40 v = va_arg(a, struct s40); h = h * 31 + v.v[0] + v.v[4] * 3; break; }
  }
  va_end(a); return h;
}
static inline __attribute__((always_inline)) unsigned long all(const char *t, ...) { return sum(t, __builtin_va_arg_pack()) * 100 + __builtin_va_arg_pack_len(); }
static inline __attribute__((always_inline)) unsigned long more(const char *t, int k, ...) { return sum(t, k, 2.5, __builtin_va_arg_pack()); }
static inline __attribute__((always_inline)) int print(const char *f, ...) { return printf(f, __builtin_va_arg_pack()); }
int main(void) {
  for (int i = -2; i < 3; i++) {
    _BitInt(200) a = ((_BitInt(200))i << 130) + ((_BitInt(200))i << 63) + i; unsigned _BitInt(90) u = (unsigned _BitInt(90))i; _BitInt(40) n = i; unsigned _BitInt(40) m = i;
    printf("wide%d %lx %lx %lx %lx %lx %lx %lx %lx\n", i, f65(a), f65(u), f65(n), f65(m), f300(a), f300(u), f300(n), f300(m));
  }
  struct s3 s = { { 1, 2, 3 } }; struct s40 S = { { 4, 5, 6, 7, 8 } };
  printf("none %lu\n", all(""));
  printf("all %lu %lu\n", all("ilds", 3, 4l, 5.5, s), all("LSiLs", 1.25L, S, -7, 3.5L, s));
  printf("more %lu %lu\n", more("idL", 1, 1.5L), more("idSil", 1, S, 5, 6l));
  print("print %d %s %.3f %Lg\n", 5, "five", 5.125, 5.25L);
  return 21;
}
