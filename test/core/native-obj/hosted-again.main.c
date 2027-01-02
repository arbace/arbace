/* Our own writing: the caller of hosted-again.c, and the way back it takes (hosted-mark.h). */
#include <stdio.h>
#include "hosted-mark.h"
long told(long, long, long); long inside(long, long, long); long pointed(long, long, long);
static long sum;
long note(long a, long b) { sum = sum * 31 + a * 7 + b; return (sum & 1023) + 1; }
int main(void) {
  printf("%ld %ld\n", told(1, 2, 3), told(9, -8, 7)); printf("%ld %ld\n", inside(1, 2, 3), inside(9, -8, 7)); printf("%ld %ld\n", pointed(1, 2, 3), pointed(9, -8, 7));
  printf("%ld\n", sum); return 0;
}
