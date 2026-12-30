/* Our own writing: places.c's other side. */
#include <stdio.h>
int near_var = 5, plain_var = 9;
int near_fn(int x) { return x << 2; }
int both(int), often(int), seldom(int);
extern int left_over, kept; const void *no_one(int);
int main(void)
{
	for (int i = -3; i < 4; i++) printf("%d ", both(i));
	printf("%d %d %d %d\n", often(7), seldom(8), left_over, kept);
	printf("%d\n", no_one(1) == no_one(0));
	return 0;
}
