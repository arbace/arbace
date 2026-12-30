/* object-weak-alias.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int over(void) { return 7; }
int limit = 8;
extern int floor_of;
int ask(void), ask_limit(void), kept(void), base(void), ask_gone(int);
int main(void)
{
	printf("%d %d %d %d %d %d\n", ask(), ask_limit(), kept(), base(), floor_of, ask_gone(1));	/* 7111 8 1 1 5 10 */
	return 0;
}
