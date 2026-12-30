/* object-bytes-statement.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct link { struct link *next; };
struct item { long key; struct link link; char text[6]; short rest; } items[3];
void answers(long *, struct link *, struct item *, int);
int fill(struct link *, int);
int main(void)
{
	long a[11];
	int i;
	answers(a, &items[1].link, items, 1);
	for (i = 0; i < 11; i++) printf("%ld ", a[i]);
	printf("%d %d\n", fill(&items[0].link, 6), fill(&items[0].link, 8));
	return 0;
}
