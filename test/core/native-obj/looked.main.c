/* Our own writing. */
#include <stdio.h>
#include <stdlib.h>
long weigh(const unsigned char *, long);
/* (a loop that should have ended is stopped here) */
long note(long x) { static long n; if (++n > 50) { printf("no end\n"); exit(0); } printf("%ld,", x); return x; }
int main(void) {
  static const unsigned char p[] = {3, 0, 200, 255, 0, 1};
  for (long n = 0; n <= 6; n++) printf(" %ld\n", weigh(p, n));
  return 0;
}
