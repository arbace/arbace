/* Our own writing: the caller of hosted-volatile.c. */
#include <stdio.h>
long plain(long), unread(long), widths(long), crossed(long), again(long), looped(long), through(volatile long *, volatile int *), shared(long), placed(long);
int main(void) {
  for (long a = -3; a < 200000; a = a * 7 + 100) {
    long p = 1; int q = (int) a; long t = through(&p, &q);
    printf("%ld %ld %ld %ld %ld %ld %ld %ld %d %ld\n", plain(a), unread(a), widths(a), crossed(a), again(a), looped(a & 7), t, p, q, shared(a));
#ifdef SMALL
    printf("%ld\n", placed(a));
#endif
  }
  return 0;
}
