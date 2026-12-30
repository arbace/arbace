/* Our own writing. */
#include <stdio.h>
struct bed { int dry, size, last; };
int seen; int next(int x) { static int k; k = k * 13 + 7 & 1023; return (x & 63) + k % 41; }
int water(struct bed *, int), passed(struct bed *, int);
int main(void) {
  struct bed b[5] = { { 90, 2, 0 }, { 70, 3, 0 }, { 55, 1, 0 }, { 120, 4, 0 }, { 33, 2, 0 } };
  for (int n = 0; n < 6; n++) { int w = water(b, n), p = passed(b, n); printf("%d %d %d |", w, p, seen); for (int i = 0; i < 5; i++) printf(" %d,%d", b[i].dry, b[i].last); printf("\n"); }
  return 0;
}
