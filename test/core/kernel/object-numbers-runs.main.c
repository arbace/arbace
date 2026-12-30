/* object-numbers-runs.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef unsigned long size;
struct shop { long sold[3], baked; _Bool open[3]; }; struct sack { unsigned char flour; size rye, salt; };
static long *lent;
int ask(int n) { if (lent && n == 50) *lent *= 5; return n; }
/* some days more is sold than was baked */
void deliver(long *baked, int day, long *sold) { *baked = 20 + day % 4; *sold = day * 3; }
long plain(long, long), shelves(void *), delivered(int), rounded(long, int, long), week(void), change(const long *, int), kneaded(struct sack *, size), monday(long), friday(long, long), ordered(long, long), trays(int, long);
long told(long, long), left_out(long *), sent(int);
int swept(int), two_left(size), owed(int), passed(size); void noted(const long *), settle(long);
int main(void)
{
	for (int n = -50; n < 60; n += n < -5 || n > 34 ? 9 : 1) {
		struct shop corner = { { 10, 7, n }, 20, { 1, 0, 1 } };
		struct sack full = { 250, 3, 4 };
		const long coins = n * 2;
		long crate = 1;
		const long book[8] = { 12, 30, 30, 12, n, 25, 7, 7 };
		noted(book); settle(n / 2);
		printf("%d: %ld %ld, %ld %ld", n, plain(n, 20), plain(20, n), shelves(&corner), corner.sold[1]);
		printf(" | %ld %ld %ld | %ld", delivered(n % 8), rounded(9, 3, n), rounded(n, 1, 9), week());
		printf(" | %ld %ld %ld %ld | %ld %ld", change(0, 0), change(0, 1), change(&coins, 0), change(&coins, n & 1), kneaded(&full, 80), kneaded(&full, n + 100));
		printf(" | %ld %ld %ld | %ld %ld | %ld", monday(n), friday(n, 11), friday(-n, n), ordered(20, n), ordered(20, -1), trays(n % 7, n));
		printf(" | %d %d %d %d", swept(n), two_left(n), owed(n), passed(n));
		lent = 0; printf(" | %ld %ld", told(n, 12), left_out(&crate)); lent = &crate; printf(" %ld %ld", left_out(&crate), crate);
		printf(" | %ld\n", sent(n));
	}
	return 0;
}
