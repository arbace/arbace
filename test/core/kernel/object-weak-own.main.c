/* object-weak-own.c's harness (core-kernel c2r-objects-judge): the strong definitions of half its objects. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct crew { short size; long pay[2]; const char *name; };
static int twice(int n) { return n * 2; }
int (*knock)(int) = twice;
int draught = 50;
struct crew day = { 1, { 1000, 200 }, "sun" };
const char title[] = "port";
int answer(int), water(void), behind(int), one(const int *), letters(void), mark(int), moor(void);
long wages(int);
extern int tide;
int main(void)
{
	int w = water();
	printf("%d %d %d %d\n", answer(21), w, behind(0), behind(1));
	printf("%d %d %ld %ld\n", one(&tide), one(&draught), wages(0), wages(1));
	printf("%d %d %d\n", letters(), mark(1), moor());
	return 0;
}
