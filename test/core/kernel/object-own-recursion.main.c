/* object-own-recursion.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int depth_of(const int *);
unsigned long power(unsigned long, unsigned);
void hanoi(int, const char *, const char *, void (*)(const char *, const char *));
static void move(const char *a, const char *b) { printf("%s>%s ", a, b); }
int main(void)
{
	static const int tree[8] = { 3, 0, 0, 5, 0, 1 };
	printf("%d %lu %lu\n", depth_of(tree), power(3, 13), power(7, 1));	/* 3 1594323 7 */
	hanoi(3, "left", "right", move);
	printf("\n");
	return 0;
}
