/* The harness of c2r-tu-attrs-sfx.c (queue 831's fix round). Arbace's own, EPL-1.0. */
#include <stdio.h>
int tu_bump2(void);
int tu_bump3(void);
int main(void) { int a = tu_bump2(); int b = tu_bump3(); printf("%d %d\n", a, b); return 0; }
