/* object-const-p-under.c's harness: each function on its condition's path and off it. Arbace's own, EPL-1.0. */
#include <stdio.h>
int copied(int), by_case(int), early(int), outward(int), other(int, int), written(int), unsaid(int);
int ask(void) { return 4; }
int main(void)
{
	printf("copied %d %d\n", copied(4), copied(5));
	printf("by_case %d %d\n", by_case(7), by_case(8));
	printf("early %d %d\n", early(11), early(12));
	printf("outward %d %d\n", outward(6), outward(7));
	printf("other %d %d\n", other(4, 4), other(5, 4));
	printf("written %d %d\n", written(4), written(5));
	printf("unsaid %d %d\n", unsaid(5), unsaid(4));
	return 0;
}
