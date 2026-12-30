/* object-bytes-enum.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
void all(long *, void *, int);
int fill(int);
void *last;
void met(void *p) { last = p; }
int main(void)
{
	long a[13], room[9];
	int i;
	all(a, room, 1);
	for (i = 0; i < 13; i++) printf("%ld ", a[i]);
	printf("%d %d\n", fill(12), fill(13));
	return 0;
}
