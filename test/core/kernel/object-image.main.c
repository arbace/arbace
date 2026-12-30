/* object-image.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef unsigned long word;
struct entry { unsigned short maker, model; unsigned rev:4, rare:1; word extra; };
extern const struct entry table[2];
extern word slots[4];
const struct entry *find(int, int);
long gear(int, int), shift(void), still(void), sizes(void), crowded(int), queued(void);
word number(int), swap(int, word);
int bits(int), called(int), none(void);
void tune(long);
int outside(int v) { return v + 1000; }
int main(void)
{
	const struct entry *kept = (const struct entry *)table[1].extra;
	printf("%ld %ld %ld %d\n", gear(1, 2), gear(1, 3), gear(9, 9), find(3, 9) == 0);	/* 10 30 -1 0 */
	tune(55);
	printf("%ld %d %d %d\n", gear(1, 2), bits(0), bits(3), called(5));	/* 55 31 20 1005 */
	printf("%lx %d %d %d\n", number(3), number(2) - number(0) == 8, none(), kept->maker);	/* fee1dead0000 1 6 2 */
	printf("%d %d %d\n", table[1].maker, table[0].extra == 0, kept == find(2, 0));	/* 8 1 1 */
	printf("%d %lu ", slots[2] == (word)&slots[3], swap(3, 5));
	printf("%lu %d\n", swap(3, 6), swap(1, 0) == number(0));	/* 1 77 5 1 */
	printf("%ld ", shift());
	printf("%ld %ld\n", still(), sizes());	/* 16 1527 632 */
	printf("%ld %ld %ld %ld %ld\n", crowded(0), crowded(17), crowded(30), queued(), queued());	/* 610 500 501 1801 1701 */
	return 0;
}
