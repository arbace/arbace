/* object-union-asked.c's second unit and hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
union word { int whole; char part[8]; struct { short low, high; } half; };
extern union word shared;
int known(union word), inner(union word), both(union word);
unsigned long room(void);
int main(void)
{
	union word w = { .whole = 0x00070009 };
	printf("%d %d %lu %d\n", known(w), inner(w), room(), both(w));
	return 0;
}
