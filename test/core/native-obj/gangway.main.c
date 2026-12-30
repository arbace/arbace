#include <stdio.h>
#include <stdlib.h>
long ashore(long, long), manifest(long, long, long), hoist(long), spread(long), lashed(long, long), bollards(long), moved(int, int), (*lit(int))(long); void loaded(int, long), idle(void);
long toll(long n) { return n * 5 + 1; }
long crane(long a, long b, long c, long d, long e, long f, long g, long h) { return a * b - c * d + e * f - g * h; }
int main(void) {
  for (long g = -2; g < 7; g++) for (long c = 0; c < 6; c++) printf("%ld ", ashore(g, c));
  for (long c = 0; c < 5; c++) printf("\n%ld %ld %ld %ld", manifest(c, 3, -c), hoist(c), spread(30 + c * 9), bollards(c));
  printf("\n%ld %ld %ld\n", lashed(4, 5), lashed(-9, 2), lashed(-1, 1));
  loaded(0, 3); loaded(2, 5); printf("%ld %ld\n", moved(0, 1), moved(2, 0)); idle();
  printf("%ld %ld\n", lit(1)(6), lit(0)(6)); return 0; }
