/* object-const-p-local.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int by_hand(int n) { return n + 2; }
extern int own(void), sum(void), hands(int);
int main(int argc, char **argv) { (void) argv; printf("%d %d %d\n", own(), sum(), hands(argc)); return 0; }
