/* object-reach-held.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
extern int alone, beside, *pointer;
extern struct cell { int v; } boxed;
extern int (*by_name[2])(int);
int names(int), joined(int), sizes(void);
int add_4(int x) { return x + 4; }
int add_6(int x) { return x + 6; }
int add_7(int x) { return x + 7; }
int main(void)
{
	alone = 1; boxed.v = 2; beside = 3; pointer = &beside;
	printf("%d %d %d\n", alone, boxed.v, *pointer);
	printf("%d %d %d %d %d\n", names(2), joined(10), by_name[0](10), by_name[1](10), sizes());
	return 0;
}
