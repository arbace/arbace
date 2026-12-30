/* object-reach-forms.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
extern struct pair { int a, b; } first_pair;
extern enum side { LEFT = 3, RIGHT } side_now;
extern int counted, settled, settled_too[3];
int whole_of(int), add_one(int), near_end(void), plain(int), plain_too(int), tight_size(void);
int main(void)
{
	first_pair.b = 2; side_now = RIGHT; counted = 3; settled = 4; settled_too[2] = 5;
	printf("%d %d %d %d %d\n", first_pair.b, side_now, counted, settled, settled_too[2]);
	printf("%d %d %d %d %d %d\n", whole_of(4), add_one(4), near_end(), plain(4), plain_too(4), tight_size());
	return 0;
}
