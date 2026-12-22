/* K3-S5's attributes judge, an item's symbol by its path (queue 831's fix round: the review's M1, after-tag 127; its probe
   hb.c): count in its section beside internal objects whose mangled names end in count's own tail (`5count`), which the
   judge once took for it. Hosted. ci prints `2 3 4`. Arbace's own, EPL-1.0. */
#include <stdio.h>
static int count __attribute__((section(".data.cnt"))) = 1;
static int xyzw5count = 2;
static int a5count = 3;
int main(void) { count++; xyzw5count++; a5count++; printf("%d %d %d\n", count, xyzw5count, a5count); return 0; }
