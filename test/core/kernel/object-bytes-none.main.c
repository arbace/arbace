/* object-bytes-none.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct table; struct cell;
void behind(long *, struct table *, struct cell *, int);
int note(struct table *, const char *, int);
int main(void)
{
	static long room[16];
	long a[14];
	int i;
	behind(a, (struct table *)room, (struct cell *)room, 1);
	for (i = 0; i < 14; i++) printf("%ld ", a[i]);
	printf("%d\n", note((struct table *)room, "abcdefgh", 8));
	return 0;
}
