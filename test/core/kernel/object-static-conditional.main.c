#include <stdio.h>
/* the hosted harness of object-static-conditional.c (doc/core/SPEC.md §15.39). Arbace's own, EPL-1.0. */
struct space { long id; const void *ops; };
extern struct space none, some;
const void *ops_of(int);
int run(void);
int main(void)
{
	for (int i = 0; i < 4; i++)
		printf("%d ", ops_of(i) != 0);
	printf("%d %d\n", none.ops == 0, some.ops == ops_of(0));
	printf("%d\n", run());
	return 0;
}
