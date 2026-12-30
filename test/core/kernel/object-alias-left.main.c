/* object-alias-left.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
#define MS __attribute__((ms_abi))
int outer(int), outer_too(int), inner_too(int), inner_three(int), plain_too(int), stir(int), wiped(int), use(int), look(void), *ends(int);
void put(int);
extern int both_too, mine_too;
extern const int fixed_too[3];
long MS far_rust(long, long, long, long, long);
long cross(long);
typedef long (MS *far_t)(long, long, long, long, long);
far_t pick(int);
int main(void)
{
	printf("%d %d %d %d %d\n", outer(1), outer_too(2), inner_too(3), inner_three(4), plain_too(5));	/* 3 5 10 13 4 */
	printf("%d", stir(1));
	printf(" %d %d\n", both_too, mine_too);	/* 213 2 9 */
	printf("%d %d %d\n", use(1), wiped(1), look());	/* 30362 50 20218 */
	put(3);
	printf("%d %d %d %d\n", both_too, mine_too, ends(0) == ends(1), ends(0) == &both_too);	/* 3 4 1 1 */
	both_too = 8; mine_too = 9;
	printf("%d %d %d\n", look(), fixed_too[0], fixed_too[2]);	/* 80818 11 13 */
	printf("%ld %ld %ld\n", cross(1), pick(0)(1, 2, 3, 4, 5), pick(1)(1, 2, 3, 4, 5));	/* 12346 12345 54322 */
	return 0;
}
