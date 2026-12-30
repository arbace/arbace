/* The harness of object-asm-key-any-reached.c. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern struct stone { long turned; int worn; } stones[4];
int dawn(int), noon(int), midnight(void), nightfall(void);

int main(void)
{
	dawn(5);
	noon(7);
	printf("%d\n", midnight());
	printf("%d\n", nightfall());
	for (int i = 0; i < 4; i++) printf("%d ", stones[i].worn);
	printf("\n");
	return 0;
}
