/* The hosted harness of c2r-tu-initcall.c (queue 817, K3-D2 (a)): the TU's table declared as an extern array of no size, walked
   to its null, as do_initcalls walks a level. Arbace's own, EPL-1.0. */
#include <stdio.h>

typedef int (*initcall_t)(void);
extern initcall_t tu_initcalls[];
int tu_count(void);
int tu_late(void);

int main(void) {
  int n = 0, bad = 0;
  for (initcall_t *fn = tu_initcalls; *fn; fn++) { bad += (*fn)(); n++; }
  printf("initcalls %d, failed %d, count %d\n", n, bad, tu_count());
  printf("late %d, count %d\n", tu_late(), tu_count());
  return 0;
}
