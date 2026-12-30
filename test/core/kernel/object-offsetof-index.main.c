#include <stdio.h>
int shelves(int, int);
unsigned long at(int, unsigned char, long), mixed(int), whole(void), once(int);
int called(void);
int main(void)
{
	int i;
	for (i = 0; i < 9; i++) printf("books %d: %d %d\n", i, shelves(i, 1), shelves(5 * i, 3));
	printf("at: %lu %lu %lu\n", at(0, 0, 0), at(2, 4, 3), at(-1, 200, -5));
	printf("mixed: %lu %lu whole: %lu\n", mixed(0), mixed(3), whole());
	{ unsigned long a = once(6); printf("once: %lu calls %d\n", a, called()); }
	printf("below: %ld\n", (long)once(-20));
	return 0;
}
