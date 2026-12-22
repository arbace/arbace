/* The hosted harness of c2r-tu-object.c (queue 817, K3-D2 (a)): the object the TU declares extern, the TU's object written
   through its declaration. Arbace's own, EPL-1.0. */
#include <stdio.h>

struct stats { int calls; long sum; struct { int lo, hi; } range; };
struct stats g_stats = { 0, 0, { 100, -100 } };
extern long tu_total;
void tu_record(int v);
long tu_mean(void);

int main(void) {
  tu_record(3);
  tu_record(4);
  tu_total *= 2;
  tu_record(8);
  printf("calls %d, sum %ld, total %ld, mean %ld, range %d..%d\n", g_stats.calls, g_stats.sum, tu_total, tu_mean(), g_stats.range.lo,
         g_stats.range.hi);
  return 0;
}
