/* object-bytes-anonymous.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct note; struct card; struct pack; struct pair; union form;
void sizes(long *, struct note *, struct card *, struct pack *, struct pair *, union form *);
int put(struct note *, const char *, int);
int main(void)
{
	static long room[6];
	long a[8];
	int i;
	sizes(a, (struct note *)room, (struct card *)room, (struct pack *)room, (struct pair *)room, (union form *)room);
	for (i = 0; i < 8; i++) printf("%ld ", a[i]);
	printf("%d %d\n", put((struct note *)room, "abc", 3), put((struct note *)room, "abcdefgh", 8));
	return 0;
}
