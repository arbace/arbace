/* The hosted harness of c2r-tu-heap.c (queue 817's review, M3). Arbace's own, EPL-1.0. */
#include <stdio.h>

int tu_vla(int n);
int tu_alloca(int n);
int tu_param(int n, int a[n]);

int main(void) {
  int a[3] = { 1, 2, 3 };
  printf("%d %d %d\n", tu_vla(4), tu_alloca(8), tu_param(3, a));
  return 0;
}
