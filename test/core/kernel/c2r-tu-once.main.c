/* The harness of c2r-tu-once.c (queue 831's fix round): each call site's counter turned apart from the other's. Arbace's own,
   EPL-1.0. */
#include <stdio.h>
int tu_north(int people);
int tu_south(int people);
int main(void) {
  int n1 = tu_north(1), n2 = tu_north(2), s1 = tu_south(1), s2 = tu_south(1), s3 = tu_south(1), n3 = tu_north(0), n4 = tu_north(2);
  printf("%d %d %d %d %d %d %d\n", n1, n2, s1, s2, s3, n3, n4);
  return 0;
}
