/* object-reach-both.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int glow(int);
int main(void) { printf("%d %d\n", glow(0), glow(1)); return 0; }
