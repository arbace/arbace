/* The harness of object-sites-acts-stored.c, which is never printed whole. Arbace's own, EPL-1.0. */
#include <stdio.h>
int tally;
int ask(int n) { return n; }
int tallied(void), written(int *), asked(void), reckoned(unsigned);
int main(void) { int w = 0, s = tallied() + written(&w) + asked() + reckoned(3); printf("sum %d, tally %d, written %d\n", s, tally, w); return 0; }
