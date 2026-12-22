/* The hosted harness of c2r-tu-addr.c (queue 828; 817's review, t4): the TU's function called through its declaration, its
   objects read and written through theirs, linked by symbol. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern int tu_x;
extern int *tu_px;
int tu_get(void);

int main(void) {
  printf("%d\n", tu_get());
  tu_x = 7;
  printf("%d %d\n", tu_get(), *tu_px);
  *tu_px = 9;
  printf("%d %d\n", tu_x, tu_px == &tu_x);
  return 0;
}
