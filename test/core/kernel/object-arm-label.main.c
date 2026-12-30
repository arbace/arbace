/* object-arm-label.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
static long seen;
int tick(int k) { seen = seen * 13 + k; return k; }
int from_arm(const int *, int), from_before(int), first_arm(int), from_deep(const int *, int), in_steps(int), from_init(int, int *), by_asm(int), twice(int, int);
int main(void) {
  static const int v[] = { 1, 2, 5, 3 }, w[] = { 5, 1, 0, 8 }, z[] = { 1, 1, 7 };
  int k = 6;
  printf("%d %d %d\n", from_arm(&k, 9), from_arm(&k, 5), from_arm(0, 9));
  printf("%d %d\n", from_before(4), from_before(5));
  printf("%d %d %d\n", first_arm(9), first_arm(21), first_arm(3));
  printf("%d %d %d %d\n", from_deep(v, 4), from_deep(w, 4), from_deep(z, 3), from_deep(z, 0));
  printf("%d %d %d\n", in_steps(0), in_steps(2), in_steps(8));
  printf("%d %d\n", from_init(2, &((int[]){ 0, 30 })[0]), from_init(3, 0));
  printf("%d %d %d\n", by_asm(0), by_asm(3), by_asm(12));
  printf("%d %d %d\n", twice(1, 2), twice(-1, 0), twice(0, -3));
  printf("%ld\n", seen);
  return 0;
}
