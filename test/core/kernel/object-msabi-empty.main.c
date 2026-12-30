/* object-msabi-empty.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
#define MS __attribute__((ms_abi))
struct none { int a[0]; };
struct bare { };
static int got;
MS struct none told(int a, int b) { struct none n; got = a * 10 + b; return n; }
MS struct bare gone(int a, int b) { struct bare n; got = a * 10 + b; return n; }
MS int first(struct none n, int a, int b) { return a * 10 + b; }
MS int between(int a, struct bare b, int c) { return a * 10 + c; }
int ask(int), leave(int), pass(int), last(void);
MS int taken(int, struct none, int, struct bare, int);
MS struct none given(int, int);
int main(void)
{
	struct none n;
	struct bare b;
	int r = ask(3);
	printf("%d %d\n", r, got);	/* 4 34 */
	r = leave(3);
	printf("%d %d\n", r, got);	/* 5 36 */
	printf("%d\n", pass(3));	/* 3435 */
	printf("%d\n", taken(1, n, 2, b, 3));	/* 123 */
	given(5, 6);
	printf("%d\n", last());	/* 56 */
	return 0;
}
