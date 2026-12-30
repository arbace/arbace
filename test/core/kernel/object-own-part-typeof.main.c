/* object-own-part-typeof.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int far_off(int x) { return x + 1000; }
int far_other(int x) { return x + 1; }
int asked(int);
int main(void) { printf("%d\n", asked(2)); return 0; }
