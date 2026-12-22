/* The harness of c2r-tu-dupdef.c (queue 828's fix round): the second definition of `g'. Refused, never run. Arbace's own,
   EPL-1.0. */
#include <stdio.h>
int g = 2;
int tu_g(void);
int main(void) { printf("%d %d\n", g, tu_g()); return 0; }
