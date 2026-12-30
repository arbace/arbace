/* object-bytes-member.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct menu { int prices[6]; } guests_own = { { 2, 4, 6, 8, 10, 12 } };
struct inn { short rooms; struct menu menu; int keys[3]; long owner; };
int torn[3] = { 0, 15, 25 };
long by_day(int), by_board(int), at_inn(int), brought(int), torn_off(int), misread(int), anybodys(const struct menu *, int), our_keys(int), their_keys(const struct inn *, int);
void dearer(int);
int main(void)
{
	static const struct inn far = { 2, { { 1, 2, 3, 4, 5, 6 } }, { 21, 22, 23 }, 9 };
	for (int n = 0; n < 8; n++) {
		printf("%d: %ld %ld %ld %ld ", n, by_day(n), by_board(n), at_inn(n), brought(n));
		printf("%ld %ld %ld %ld %ld\n", torn_off(n), misread(n), anybodys(&far.menu, n), our_keys(n), their_keys(&far, n));
		dearer(n);
	}
	return 0;
}
