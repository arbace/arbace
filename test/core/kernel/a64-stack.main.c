/* a64-stack.c's harness, plain C (doc/core/SPEC.md §15.70); a64-stack.out is gcc 15.2.0's. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern int hand;
int over_call(void), over_store(int), over_atomic(int *), until(int), side_by_side(void), peeked(int), peeked_wide(int), below(void), kept(void);
unsigned long low_bits(void);
__attribute__((noinline)) void move(int by) { hand += by; }
int main(void) {
  int a = over_call(), b = over_call(); printf("call %d %d\n", a, b);
  a = over_store(20), b = over_store(5); printf("store %d %d\n", a, b);
  int d = over_atomic(&hand); printf("atomic %d\n", d);
  int n = until(16); printf("until %d %d\n", n, hand);
  printf("beside %d\n", side_by_side());
  printf("named %d %d\n", peeked(10), peeked_wide(10));
  printf("value %lu %d %d\n", low_bits(), below(), kept());
  return 0;
}
