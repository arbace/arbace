/* Our own writing (kclean3-1228) */
#include <stdio.h>
struct scale { int pans[2]; long rest; };
int market(int), lent(const struct scale *, int);
void settle(struct scale *s) { s->pans[0] = 40; s->rest += s->pans[1]; }
int main(void)
{
	const struct scale shop = { { 17, 23 }, 0 };
	for (int k = 0; k < 7; k += 2) printf("%d %d %d %d\n", market(k), lent(&shop, k), lent(0, k), lent(&shop, k + 1));
	return 0;
}
