/* K3-S5's attributes judge (queue 831's fix round: the review's M1, after-tag 127; its probe hb2.c): count and xyzw5count
   both in .data.cnt, so that dropping count's section alone (C2R_FAULT attr-section-first) is seen on count's own symbol,
   not passed by xyzw5count's. Hosted. ci prints `2 3`. Arbace's own, EPL-1.0. */
#include <stdio.h>
static int count __attribute__((section(".data.cnt"))) = 1;
static int xyzw5count __attribute__((section(".data.cnt"))) = 2;
int main(void) { count++; xyzw5count++; printf("%d %d\n", count, xyzw5count); return 0; }
