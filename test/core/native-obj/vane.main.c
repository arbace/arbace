#include <stdio.h>
int point(unsigned char, unsigned char); long swing(long, long), still(long, long, long, long);
int main(void) { for (int w = 0; w < 256; w += 5) printf("%d%d ", point(w, 0), point(w, 1)); printf("%d%d\n", point('n', 0), point('s', 1));
  for (long a = 0; a < 360; a += 47) for (long b = 0; b < 360; b += 71) printf("%ld ", swing(a, b)); printf("\n");
  for (long a = -2; a < 3; a++) for (long b = -2; b < 3; b++) printf("%ld %ld ", still(a, b, b * a, 1), still(b, 1, a, b + a)); printf("\n"); return 0; }
