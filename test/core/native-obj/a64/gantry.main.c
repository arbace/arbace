#include <stdio.h>
#include <stdlib.h>
long shift(long, long), manifest(long, long, long), hoist(long), spread(long), stack(long), tower(long), lever(long, long), rack(long), gears(long, long, long, long), lashed(long, long), bollards(long), moved(int, int), dial(long), (*lit(int))(long); void loaded(int, long), idle(void);
unsigned long __stack_chk_guard = 0x1122334455667700; void __stack_chk_fail(void) { printf("noticed\n"); exit(1); }
long tally(long n) { return n * 5 + 1; }
long swing(long a, long b, long c, long d, long e, long f, long g, long h, long i, long j) { return a * b - c * d + e * f - g * h + i * j; }
int main(void) {
  for (long g = -2; g < 7; g++) for (long c = 0; c < 6; c++) printf("%ld ", shift(g, c));
  for (long c = 0; c < 4; c++) printf("\n%ld %ld %ld %ld %ld", manifest(c, 3, -c), hoist(c), spread(30 + c * 9), bollards(c), dial(c + 3));
  printf("\n%ld %ld %ld %ld %ld %ld\n", stack(9), tower(11), lever(6, 7), rack(4), rack(5), gears(3, 4, 5, 6)); printf("%ld %ld %ld\n", lashed(4, 5), lashed(-9, 2), lashed(-1, 1));
  loaded(0, 3); loaded(2, 5); printf("%ld %ld\n", moved(0, 1), moved(2, 0)); idle();
  printf("%ld %ld\n", lit(1)(6), lit(0)(6)); return 0; }
