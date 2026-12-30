/* object-static-arms.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern struct hall { int rows; short seats[4]; } hall; int gong(int), lent(int), ring(int, int);
extern struct evening { int (*first)(int); const void *any; short *seat; long price; } evenings[2];
int main(void) {
  printf("%d %d %d %ld\n", evenings[0].any == (void *)gong, evenings[1].any == &hall, *evenings[0].seat, evenings[0].price + evenings[1].price);
  printf("%d %d %d\n", ring(0, 7), ring(1, 7), evenings[1].first == lent);
  return 0;
}
