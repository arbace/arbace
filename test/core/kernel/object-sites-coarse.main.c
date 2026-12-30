/* The harness of object-sites-coarse.c. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct board { int a, b, c, d, e, f, g, h, i, j, k, l; };
int first(struct board *);
int main(void) {
  struct board t = { 2, 3, 4, 5, 1, 2, 3, 4, 5, 1, 2, 3 };
  printf("%d\n", first(&t)); t.c = 9; t.h = -1; printf("%d\n", first(&t));
  return 0;
}
