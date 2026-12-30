/* object-weak-object.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct limits { int low, high; } bounds = { 100, 102 };
const char *const greeting = "hello";
long take(int, long);
int inside(int), letter(int, int), boxes(int);
const int *box(void);
int main(void)
{
	printf("%ld %ld %ld\n", take(0, 3), take(1, 1), take(2, 7));	/* 97 119 146 */
	printf("%d %d %d %d\n", inside(0), inside(102), inside(103), bounds.high);	/* 0 1 1 104 */
	printf("%c%c %d %d\n", letter(1, 0), letter(0, 0), *box(), boxes(40));	/* hn 12 3 */
	return 0;
}
