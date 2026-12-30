/* object-alias-static.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef unsigned long pair __attribute__((vector_size(16)));
struct entry { pair at; int size; };
extern struct entry table_too[2], table_three[2], shared, shared_too;
extern int plain_too;
int sizes(void), at(int), same(void), named(void);
void grow(int);
int main(void)
{
	printf("%d %d %d %d\n", sizes(), at(0), at(1), same());	/* 4837 23 43 3 */
	grow(1);
	printf("%d %d %d %d %d\n", sizes(), table_too[1].size, table_three[1].size, shared.size, plain_too);	/* 5046 10 10 20 6 */
	table_three[0].size = 1; shared_too.size = 3; plain_too = 9;
	printf("%d %d\n", sizes(), &shared == &shared_too);	/* 2015 1 */
	printf("%d\n", named());	/* 97 */
	return 0;
}
