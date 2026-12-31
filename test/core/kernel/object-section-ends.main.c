#include <stdio.h>
/* the hosted harness of object-section-ends.c (doc/core/SPEC.md §15.39). Arbace's own. */
struct note { int id, weight; };
struct note third __attribute__((section("notes"))) = { 3, 3000 };
int weigh(void);
long count(void);
int main(void)
{
	printf("%d %ld\n", weigh(), count());
	return 0;
}
