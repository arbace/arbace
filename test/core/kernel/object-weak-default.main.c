/* object-weak-default.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct hooks { int (*run)(int); long tag; };
static int triple(int v) { return v * 3; }
const struct hooks busy = { triple, 7 };
const int depth = 9;
int count = 50;
long table[4] = { 10, 20, 30, 40 };
const char *title = "fancy";
int hue = 70;
const struct hooks *which(int);
int call(const struct hooks *, int), over(int), levels(void), bump(int), early(int), even(void), shades(void);
long tags(void), at(int), through(void);
char initial(void);
extern const int limit;
int main(void)
{
	printf("%d %d %d %ld\n", call(which(0), 4), call(which(1), 4), which(2) == 0, tags());	/* -4 12 1 7 */
	printf("%d %d %d %d\n", over(12), over(13), levels(), limit);	/* 0 1 912 12 */
	printf("%d ", bump(2));
	printf("%d %ld ", count, at(1));
	printf("%ld %ld\n", at(3), through());	/* 52 53 40 80 53040 */
	printf("%c %d %d %d\n", initial(), early(2), even(), shades());	/* f 9 1 7040 */
	return 0;
}
