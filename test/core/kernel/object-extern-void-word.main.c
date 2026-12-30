/* object-extern-void-word.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
extern const int shelf[4];
__asm__(".globl shelf_from, shelf_to\n.set shelf_from, shelf\n.set shelf_to, shelf + 16\n");
const int shelf[4] = { 41, 42, 43, 44 };
int spare, lamp;
extern const char shelf_to[];
unsigned long long_is(void);
int on_it(const void *), first(void), found(const void *);
void fill(int);
int main(void)
{
	fill(6);
	printf("%lu %d %d %d %d\n", long_is(), on_it(&shelf[3]), on_it(shelf_to), first(), spare);	/* 16 1 0 41 6 */
	printf("%d %d %d %d %d\n", found(shelf), found(shelf_to), found(&spare), found(&lamp), found(main));	/* 1 2 3 4 0 */
	return 0;
}
