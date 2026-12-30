/* Our own writing. */
#include <stdio.h>
#include <stdlib.h>
long empty(long), passes(long), some(long), nested(long), rounds(long), kept(long);
/* (a loop that should have ended is stopped here) */
long tick(long x) { static long n; if (++n > 200) { printf("no end\n"); exit(0); } printf("%ld,", x); return x + n; }
int main(void) {
  for (long a = 0; a < 7; a++) printf(" %ld", empty(a)), printf(" %ld", passes(a)), printf(" %ld", some(a)), printf(" %ld\n", nested(a));
  printf(" %ld", rounds(3)); printf(" %ld\n", kept(12));
  return 0;
}
