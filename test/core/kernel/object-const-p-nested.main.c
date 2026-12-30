/* object-const-p-nested.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
void slow(int n) { printf(" %d", n); }
extern void chooses(int), joins(int), sizes(int), steps(int), holds(int), nests(int);
int main(int argc, char **argv)
{
	(void) argv;
#define ROW(f) printf(#f ":"), f(argc + 6), puts("")
	ROW(chooses); ROW(joins); ROW(sizes); ROW(steps); ROW(holds); ROW(nests);
	return 0;
}
