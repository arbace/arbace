#include <stdio.h>
/* the hosted harness of object-unsized-element.c (doc/core/SPEC.md §15.39). Arbace's own, EPL-1.0. */
struct pair { int a, b; };
const int limits[] = { 1, 2, 3, 4 };
struct pair pairs[] = { { 1, 2 }, { 3, 4 }, { 5, 6 } };
struct row { const char *name; void *low, *high; };
extern const int *last;
const struct row *table(void);
int span(int), peek(void), within(void);
int main(void)
{
	const struct row *t = table();
	printf("%s %s %d %d\n", t[0].name, t[1].name, t[0].low == limits, t[1].high == &pairs[2]);
	printf("%d %d %d %d\n", span(0), peek(), *last, within());
	return 0;
}
