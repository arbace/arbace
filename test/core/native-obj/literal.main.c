/* Our own writing: literal.c's other side. */
#include <stdio.h>
#include <string.h>
extern struct { short jars; struct { const char *name; int ripe; } of; } two, seven;
extern struct spoon { short size; int *stirs; char mark; } three[2], *far;
long get(int); int *which(int);
int main(void)
{
	for (int i = 0; i < 5; i++) printf("%ld ", get(i & 1));
	*which(0) += 40; printf("%ld %d\n", get(0), *which(1));
	printf("%d %s %d, %d %d, %c %d %c %d %d, %d %c\n", two.jars, two.of.name, two.of.ripe, seven.jars, seven.of.name == 0, three[0].mark, three[0].stirs == 0, three[1].mark, three[1].size, three[0].size, far->size, far->mark);
	return 0;
}
