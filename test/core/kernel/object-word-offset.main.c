#include <stdio.h>
/* the hosted harness of object-word-offset.c (doc/core/SPEC.md §15.39). Arbace's own, EPL-1.0. */
int outside(void) { return 1; }
long at(int);
void move(void);
int main(void)
{
	for (int i = 0; i < 7; i++)
		printf("%ld ", at(i));
	move();
	printf("%ld\n", at(1));
	return 0;
}
