/* Our own writing: gotos.c's other side. */
#include <stdio.h>
typedef unsigned long word;
struct pot { const void *at; int i, sum; };
extern int sorter(int, int), cook(struct pot *, int), pick(int, int), beats(int);
extern word relay(const void *, word), loops(word, word);
static int asked;
int ask(int v) { return v * 10 + ++asked; }
int main(void)
{
	for (int k = 0; k < 3; k++) printf("%d %d\n", sorter(k, 7), sorter(k, -40));
	for (word i = 0; i < 3; i++) printf("%lu %lu\n", relay((const void *)relay(0, i), 5), relay((const void *)relay(0, i), 1000));
	struct pot p = { 0, 0, 0 }, q = { 0, 0, 5 };
	for (int i = 1; i < 14; i++) printf("%d %d %d\n", i, cook(&p, i), i % 3 ? cook(&q, 2 * i) : 0);
	for (word n = 0; n < 12; n++) printf("%lx %lx %lx %lx\n", loops(n, 0), loops(n, 1), loops(n, 2), loops(n, 3));
	for (int i = -1; i < 3; i++) printf("%d\n", pick(i, 20 + i));
	for (int i = 0; i < 9; i++) printf("%d ", beats(i));
	printf("\n"); return 0;
}
