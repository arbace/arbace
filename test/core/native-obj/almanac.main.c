/* Our own writing. */
#include <stdio.h>
long season(long, long, long, long *);
long tide(long n) { return n * 5 - (n >> 7); }
int main(void) {
  for (long i = 0; i < 6; i++) { long d[8] = { 3, 1, 4, 1, 5, 9, 2, 6 }; long r = season(i, 7 - i, i * i, d); printf("%ld %ld %ld\n", r, d[1], d[i + 2]); }
  return 0; }
