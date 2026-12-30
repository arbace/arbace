/* a64-module-pointers.c's harness: the ropes by the names the ringers know. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct bell { long struck; int tone; };
int tower_peal(struct bell *, int), tower_toll(struct bell *, int);
const char *tower_motto(unsigned);
int main(void)
{
	struct bell great = { 0, 11 };
	for (int n = 1; n < 5; n++) {
		int a = tower_peal(&great, n), b = tower_toll(&great, n);
		printf("%d %d %ld: %s\n", a, b, great.struck, tower_motto(n * 5u));
	}
	return 0;
}
