/* object-sites-jumps.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int right(int), wrong_case(int), wrong_label(void);
int seen(int n) { return n; }
int main(void) { printf("%d %d %d\n", right(1), wrong_case(1), wrong_label()); return 0; }
