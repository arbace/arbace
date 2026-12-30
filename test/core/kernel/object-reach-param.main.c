/* object-reach-param.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int stepped(int);
int step(int x) { return x + 5; }
int main(void) { printf("%d\n", stepped(4)); return 0; }
