/* object-bytes-constant.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct stamp;
void kept(long *, struct stamp *, int), constant(long *);
int stick(const char *, int);
int main(void)
{
	static long room[8];
	long a[11];
	int i;
	kept(a, (struct stamp *)room, 1);
	for (i = 0; i < 7; i++) printf("%ld ", a[i]);
	constant(a);
	for (i = 0; i < 11; i++) printf("%ld ", a[i]);
	printf("%d %d\n", stick("abcdefghijkl", 12), stick("0123456789012345678901234567890123456789", 40));
	return 0;
}
