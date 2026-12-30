/* The harness of object-sites-steady.c. Arbace's own, EPL-1.0. */
#include <stdio.h>
int extern_read(int n) { printf("read %d\n", n); return n; }
int boxes(int), doors(int), wheels(int), covers(int), gauged(int), levels(int), own(int), gates(int), inner(int);
int main(void) {
  printf("%d %d %d %d\n", boxes(7), doors(5), wheels(1), covers(6));
  printf("%d %d\n", gauged(1), levels(9));
  printf("%d %d %d\n", levels(2), own(3), own(4));
  printf("%d %d\n", gates(4), inner(9));
  return 0;
}
