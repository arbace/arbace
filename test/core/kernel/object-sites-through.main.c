/* object-sites-through.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct note { int n, m; };
extern int level;
int ask(void) { return 9; }
int t1(int, int), t2(struct note *), t3(void), t4(void), t5(int), t6(void), t7(struct note *, struct note *), t8(struct note *);
int main(void)
{
	struct note a = { 4, 3 }, b = { 5, 6 };
	level = 4; printf("%d %d %d\n", t1(3, 8), t2(&a), t3());
	printf("%d", t4()); level = 4; printf(" %d %d %d %d %d\n", t8(&a), t5(4), t6(), t7(&a, &b), level);
	return 0;
}
