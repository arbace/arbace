/* object-type-jumps.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int log_book, deck[4];
volatile int tide = 4;
int note(int n) { log_book = log_book * 10 + n; return n; }
long loft(int, void *);
int sail(int, void *), skip(int, void *), moor(int, void *), berth(int, void *), crate(int, void *), crates(int, void *), hailed(int, void *), order(int, void *), horn(int, void *), stow(int, void *);
int counted(void), sounding(void *), soundings(int, void *), empty_hold(int), watch(int, void *), both(int, void *), idle(int, void *);
int main(void)
{
	char hold[64] = { 0 }, full[4] = { 1 };
	for (int n = 0; n < 5; n++) {
		printf("%d %d %d %d %d", loft(n, hold) == (long)hold, sail(n, hold), skip(n, hold), moor(n, hold), empty_hold(n));
		printf(" %d %d %d %d\n", crate(n - 1, hold), crates(n - 1, hold), hailed(n, hold), watch(n, hold));
		printf("%d %d %d %d\n", horn(n + 1, hold), stow(n + 1, hold), both(n, hold), idle(n, hold));
	}
	printf("%d %d %d %d\n", berth(1, hold), berth(1, full), berth(2, hold), counted());
	printf("%d %d %d %d\n", order(1, hold), order(7, hold), sounding(hold), soundings(1, hold));
	return 0;
}
