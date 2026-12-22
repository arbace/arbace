/* The hosted harness of c2r-tu-array.c (queue 817, K3-D2 (a)): main, the objects the TU declares extern, its calls of the TU's
   functions through their declarations. A struct before the shared typedef, so the checker's keys differ between the units.
   Arbace's own, EPL-1.0. */
#include <stdio.h>

struct other { long a; };
typedef struct { int key; int val; } entry;

entry table[] = { { 1, 10 }, { 2, 20 }, { 5, 50 } };
int table_len = 3;

int tu_lookup(int key);
int tu_sum(void);
void tu_bump(int key, int by);

int main(void) {
  struct other o = { 7 };
  printf("lookup %d %d %d, sum %d, other %ld\n", tu_lookup(2), tu_lookup(9), tu_lookup(5), tu_sum(), o.a);
  tu_bump(5, 4);
  table[0].val = 11;
  printf("after %d %d %d, sum %d\n", table[2].val, tu_lookup(5), tu_lookup(1), tu_sum());
  return 0;
}
