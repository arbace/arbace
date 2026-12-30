/* object-zero-init.c's harness */
#include <stdio.h>
__attribute__((noinline)) int look(const void *p, unsigned long n) { const volatile unsigned char *q = p; unsigned long i; int r = 0; for (i = 0; i < n; i++) r += q[i] != 0; return r; }
__attribute__((noinline)) int again(int v) { return v; }
__attribute__((noinline)) static void dirty(void) { volatile unsigned char b[1024]; int i; for (i = 0; i < 1024; i++) b[i] = 0x5a; }
int none_scalar(void), none_gap(void), none_deep(void), none_union(void), none_array(void), some_gap(void), some_run(int), some_deep(void), some_union(void),
    some_named(void), some_with(void), some_bits(void), some_array(void), literal(void), jump(int), loop(int), over(int);
#define P(e) do { dirty(); printf("%s %d\n", #e, e); } while (0)
int main(void) {
  P(none_scalar()); P(none_gap()); P(none_deep()); P(none_union()); P(none_array()); P(some_gap()); P(some_run(1)); P(some_deep()); P(some_union());
  P(some_named()); P(some_with()); P(some_bits()); P(some_array()); P(literal()); P(jump(7)); P(loop(7)); P(over(0)); P(over(1));
  return 0;
}
