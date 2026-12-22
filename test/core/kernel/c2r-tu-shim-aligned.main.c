/* The harness of c2r-tu-shim-aligned.c (queue 831's fix round). Arbace's own, EPL-1.0. */
#include <stdio.h>
double tu_ral(void);
double tu_ok(void);
int main(void) { printf("%.3f %.3f\n", tu_ral(), tu_ok()); return 0; }
