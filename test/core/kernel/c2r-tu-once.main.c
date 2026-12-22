/* The harness of c2r-tu-once.c (queue 831's fix round): each call site's flag set once, apart from the other's. Arbace's own,
   EPL-1.0. */
#include <stdio.h>
int tu_check_a(int x);
int tu_check_b(int x);
int main(void) {
  int a1 = tu_check_a(1), a2 = tu_check_a(1), b1 = tu_check_b(1), b2 = tu_check_b(2), b3 = tu_check_b(2), a3 = tu_check_a(0);
  printf("%d %d %d %d %d %d\n", a1, a2, b1, b2, b3, a3);
  return 0;
}
