/* object-sites-least.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct boat { long oars[3]; };
int harbour(struct boat *, int), regatta(int, int *);
int wind(int n) { return n * n % 13 + 2; }
int main(void) {
  struct boat b = { { 12, 5, 8 } };
  int points[4] = { 2, 4, 6, 8 };
  for (int n = 0; n < 5; n++) { printf("%d ", harbour(&b, n)); printf("%d\n", regatta(n, points)); }
  printf("%ld %ld %d %d\n", b.oars[1], b.oars[2], points[0], points[2]);
  return 0;
}
