/* object-labels-apart.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int hedge(void **, void *, int), mirrors(void **, void *, int), stairs(int, int, void **);
void note(int n) { printf("note %d\n", n); }
int main(void) {
  void *d[8]; int alike = 0;
  hedge(d, 0, 0); mirrors(d + 3, 0, 0); int s = stairs(1, 7, d + 5);
  for (int i = 0; i < 8; i++) for (int j = 0; j < i; j++) alike += d[i] == d[j];
  printf("alike %d, none null %d, stairs %d\n", alike, d[0] && d[3] && d[5], s);
  for (int i = 0; i < 3; i++) printf("hedge %d\n", hedge(0, d[i], i));
  for (int i = 3; i < 5; i++) printf("mirrors %d\n", mirrors(0, d[i], i));
  printf("mirrors %d\n", mirrors(0, d[3], 91));
  return 0;
}
