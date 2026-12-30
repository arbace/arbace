/* a64-va.c's harness, plain C (doc/core/SPEC.md §15.69); a64-va.out is gcc 15.2.0's. Arbace's own, EPL-1.0. */
#include <stdarg.h>
#include <stdio.h>
struct order { const char *kinds; va_list *rest; };
struct tray { int used; va_list rest; };
long tally(const char *, ...), report(int, const char *, ...), pass_on(const char *, va_list), taken(int, va_list), twice(int, ...);
long ordered(const char *, ...), in_order(const struct order *), from_tray(struct tray *, const char *);
int greatest(int, ...);
long weigh(const char *kinds, va_list l) {
  long t = 7;
  for (; *kinds; kinds++) t = t * 5 + (*kinds == 'i' ? va_arg(l, int) : *kinds == 'u' ? (long)va_arg(l, unsigned) : *kinds == 'l' ? va_arg(l, long) : *va_arg(l, int *));
  return t;
}
long weigh_order(const struct order *o) { va_list l; va_copy(l, *o->rest); long w = weigh(o->kinds, l); va_end(l); return w; }
static long to_pass_on(const char *kinds, ...) { va_list l; va_start(l, kinds); long w = pass_on(kinds, l); va_end(l); return w; }
static long to_taken(int n, ...) { va_list l; va_start(l, n); long w = taken(n, l); va_end(l); return w; }
static long to_in_order(const char *kinds, ...) { va_list l; va_start(l, kinds); struct order o = { kinds, &l }; long a = in_order(&o), b = in_order(&o); va_end(l); return a * 100 + b; }
static long to_tray(const char *kinds, ...) { struct tray t = { 3 }; va_start(t.rest, kinds); long w = from_tray(&t, kinds); va_end(t.rest); return w; }
int main(void) {
  int five = 5, six = -6;
  printf("tally %ld %ld %ld\n", tally(""), tally("iulp", -1, 4000000000u, -1L << 40, &five), tally("ipipipipip", 1, &five, 2, &six, 3, &five, 4, &six, -5, &five));
  printf("greatest %d %d %d\n", greatest(0), greatest(3, -5, -2, -9), greatest(12, 1, 2, 3, 4, 5, 6, 7, 8, 9, 30, 11, 12));
  printf("report %ld %ld\n", report(2, "iup", 3, 4u, &six), report(1, "llllllll", 1L, 2L, 3L, 4L, 5L, 6L, 7L, 8L));
  printf("pass on %ld, taken %ld %ld\n", to_pass_on("iipl", 1, 2, &five, 1L << 33), to_taken(2, 3L, 4L), to_taken(9, 1L, 2L, 3L, 4L, 5L, 6L, 7L, 8L, 9L));
  printf("twice %ld %ld\n", twice(3, 10L, 20L, 30L), twice(9, 1L, 2L, 3L, 4L, 5L, 6L, 7L, 8L, 9L));
  printf("ordered %ld, in order %ld, tray %ld\n", ordered("iiiiiiiiip", 1, 2, 3, 4, 5, 6, 7, 8, 9, &five), to_in_order("i", 42), to_tray("uipl", 9u, -9, &six, 77L));
  return 0;
}
