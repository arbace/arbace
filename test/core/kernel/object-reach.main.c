/* The harness of object-reach.c. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern int total, calls;
int apply(int, int), three(void), reach_entry(int), plain(int), other_plain(int);
unsigned look(void);
int main(void) {
  int a = apply(0, 5), b = apply(1, 5), c = apply(1, 50);
  printf("%d %d %d\n", a, b, c);
  printf("%d %d %d\n", total, calls, three());
  printf("%d %d %d %u\n", reach_entry(1), plain(6), other_plain(6), look());
  return 0;
}
