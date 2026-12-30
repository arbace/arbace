/* object-plain-labels.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int single(int), leaves(int), across(int), inside(int), retried(int);
int main(void) { for (int i = 0; i < 9; i++) printf("%d %d %d %d %d\n", single(i), leaves(i), across(i), inside(i % 4), retried(i)); return 0; }
