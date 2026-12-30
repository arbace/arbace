/* Our own writing. */
#include <stdio.h>
int mill(int, int), refill(int, int), sift(int, int), wrong_scales(unsigned);
int weigh(int sack) { return sack * 2 + 1; }
int main(void) {
  for (int s = -2; s < 10; s += 3) for (int c = -1; c < 4; c += 2) printf("%d %d %d,", mill(s, c), refill(s, c + 1), sift(s, c));
  printf(" %d %d %d\n", wrong_scales(0), wrong_scales(12), wrong_scales(4000000000u));
  return 0;
}
