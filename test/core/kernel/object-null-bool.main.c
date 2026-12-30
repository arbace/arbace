/* object-null-bool.c's second unit and hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct s { int n; } one;
struct flags { _Bool a, b, c, d, e; };
extern _Bool alone, row[6];
extern struct flags part;
_Bool made(void);
int main(void)
{
	printf("%d %d%d%d%d%d %d%d%d%d%d%d %d\n", alone, part.a, part.b, part.c, part.d, part.e, row[0], row[1], row[2], row[3], row[4], row[5], made());
	return 0;
}
