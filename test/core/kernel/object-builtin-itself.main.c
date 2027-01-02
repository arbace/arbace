/* object-builtin-itself.c's hosted harness (core-kernel c2r-objects-judge): the unit's bzero by its address. What its mutant prints never comes back. Arbace's own. */
#include <stdio.h>
void bzero(void *, unsigned long);
extern unsigned long cleared;
int main(void)
{
	void (*volatile wipe)(void *, unsigned long) = bzero;
	unsigned char b[5] = { 1, 2, 3, 4, 5 };
	wipe(b + 1, 3); wipe(b, 0);
	printf("%d %d %d %d %d %lu\n", b[0], b[1], b[2], b[3], b[4], cleared);	/* 1 0 0 0 5 3 */
	return 0;
}
