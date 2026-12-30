/* a64-inlined-written.c's harness: 41 and 70 + k come of the constant's arm, the rest of far_off. Arbace's own, EPL-1.0. */
#include <stdio.h>
int far_off(int n) { return n * 5 - 2; }
int one(void), two(int); unsigned long three(int), four(unsigned long);
int main(void) { printf("%d %d %d", one(), two(20), two(-3)); for (int k = 0; k < 3; k++) printf(" %lu %lu", three(k), four(247 + k)); printf("\n"); return 0; }
