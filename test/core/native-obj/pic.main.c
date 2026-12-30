/* Our own writing: pic.c's other side. */
#include <stdio.h>
int theirs[3] = { 7, 8, 9 }; int their_step(int x) { return x * 5; }
extern int shared[4]; extern long total;
const char *text(int); long sum(int); int *place(int), apply(int, int);
int main(void)
{
	for (int i = 0; i < 7; i++) printf("%s ", text(i));
	printf("%ld %ld %ld\n", sum(8), sum(3), total);
	printf("%d %d %d %d\n", *place(-1), *place(9), *place(3), place(9) == shared + 1);
	for (int i = 0; i < 3; i++) printf("%d ", apply(i, 6));
	putchar(10);
	return 0;
}
