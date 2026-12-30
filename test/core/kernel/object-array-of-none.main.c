#include <stdio.h>
/* the hosted harness of object-array-of-none.c (doc/core/SPEC.md §15.39). Arbace's own, EPL-1.0. */
struct table { const void *rules; unsigned long n; };
extern struct table all;
extern long tallies[];
int cost(void);
long total(int);
const void *at(int);
unsigned long sizes(void);
int main(void)
{
	printf("%d %ld %lu %lu\n", cost(), total(9), sizes(), all.n);
	printf("%d %d %d %d\n", at(0) != 0, at(1) == (void *)tallies, (int)((unsigned long)at(1) % 64), all.rules == at(0));
	return 0;
}
