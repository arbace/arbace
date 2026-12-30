/* Our own writing. */
#include <stdio.h>
struct rope { int len, strands, twist, sold; };
int seen; int next(int x) { static int k; k = k * 13 + 7 & 1023; seen += x; return (x & 63) + k % 41; }
int spin(struct rope *, int), sell(struct rope *, int); long tie(long, long, long);
int main(void) {
  struct rope r[6] = { { 12, 3, 7, 0 }, { 40, 4, 9, 1 }, { 31, 2, 12, 5 }, { 8, 9, 3, 2 }, { 77, 3, 1, 0 }, { 5, 5, 5, 5 } };
  for (int n = 0; n <= 6; n++) { int a = spin(r, n), b = sell(r, n); printf("%d %d %ld %d |", a, b, tie(n, a, b), seen); for (int i = 0; i < 6; i++) printf(" %d,%d", r[i].twist, r[i].sold); printf("\n"); }
  return 0;
}
