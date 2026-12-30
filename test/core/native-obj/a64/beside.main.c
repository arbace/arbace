/* Our own writing. */
#include <stdio.h>
long six(long, long, long, long, long, long), five(long, long, long, long, long), words(long, long), round_six(long, long, long, long, long, long), ten(long, long, long, long, long, long, long, long);
static long n;
void call(void) { n++; }
long hang(long a, long b, long c, long d, long e, long f) { return a + b * 3 + c * 5 + d * 7 + e * 11 + f * 13 + n; }
int main(void) {
  printf("%ld %ld %ld %ld\n", six(1, 20, 300, 4000, 50000, 600000), five(1, 2, 3, 4, 5), words(77, 8), round_six(1, 2, 3, 4, 5, 6));
  printf("%ld\n", ten(1, 20, 300, 4000, 50000, 600000, 7000000, 80000000));
  return 0;
}
