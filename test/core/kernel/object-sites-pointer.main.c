/* object-sites-pointer.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef unsigned long size;
struct ops { int kind; size (*check)(size); };
size right(size), elsewhere(const struct ops *), tabled(void), any_of(int), member(void), either(int), given(void), result(void);
static size twice(size n) { return 2 * n; }
int main(void)
{
	struct ops o = { 1, twice };
	printf("%lu %lu %lu %lu %lu %lu %lu %lu\n", right(9), elsewhere(&o), tabled(), any_of(0), member(), either(0), given(), result());
	return 0;
}
