/* object-sites-storing.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef unsigned long size;
struct rule { size (*by)(size), (*before)(size); int times; };
size right(size), through(struct rule *), kept(struct rule *), both(struct rule *);
static size twice(size n) { return 2 * n; }
static size cube(size n) { return n * n * n; }
int main(void)
{
	struct rule some = { twice, cube, 3 }, idle = { 0, 0, 0 };
	size a = both(&some), b = through(&some), c = through(&idle), d = both(&some), e = through(&some), f = kept(&some);
	printf("%lu %lu %lu %lu %lu %lu %lu %d\n", right(1), a, b, c, d, e, f, some.before == twice);
	return 0;
}
