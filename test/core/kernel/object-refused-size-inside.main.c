/* object-refused-size-inside.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
int sow(int), pick(const void *, int), plant(int);
int one_more(int *pots) { return *pots += 1; }
int main(void)
{
	struct { int weight; void *layer; } plums = { 5, 0 }, pears = { 8, 0 };
	printf("sow %d %d %d\n", sow(1), sow(4), sow(9));
	printf("pick %d %d %d\n", pick(&plums, 1), pick(&plums, 3), pick(&pears, 2));
	printf("plant %d %d\n", plant(3), plant(12));
	return 0;
}
