#include <stdio.h>
/* the hosted harness of object-pointer-constant.c (doc/core/SPEC.md §15.39). Arbace's own, EPL-1.0. */
struct link { struct link *next, *prev; long n; };
extern unsigned long word;
extern _Bool set;
extern short *deep;
struct link *next(void), *prev(void);
void renew(struct link *);
char *mark(int);
void *step(void);
int column(int, int), order(int);
int main(void)
{
	printf("%lx %lx\n", (unsigned long)next(), (unsigned long)prev());
	for (int i = 0; i < 4; i++)
		printf("%lx ", (unsigned long)mark(i));
	printf("\n%lx %d %lx\n", word, set, (unsigned long)deep);
	step();
	printf("%lx\n", (unsigned long)step());
	renew(0);
	printf("%d\n", next() == 0);
	for (int i = 0; i < 5; i++) printf("%c: below zero %d, bits %d\n", column(i, 0) < 0 ? '-' : column(i, 0), column(i, 1), column(i, 2));
	for (int i = 0; i < 8; i++) printf("%d", order(i));
	puts("");
	return 0;
}
