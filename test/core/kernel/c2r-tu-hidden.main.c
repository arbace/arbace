/* The hosted harness of c2r-tu-hidden.c (queue 828; 817's review, s1b): the TU's objects by their declarations, written
   through the pointers it exports, linked by symbol. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern const int tu_k;
extern int tu_x;
extern int *tu_px;
extern int *tu_ph;
int tu_get(void);

int main(void) {
  *tu_px = 9;
  *tu_ph = 20;
  printf("%d %d %d\n", tu_k, tu_x, tu_get());
  return 0;
}
