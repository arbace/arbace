/* object-bytes-given.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
void all(long *, void *);
int spell(int), address(void *, int);
void *last;
void met(void *p) { last = p; }
int main(void)
{
	long a[13], u[4];
	int i;
	all(a, u);
	for (i = 0; i < 13; i++) printf("%ld ", a[i]);
	printf("%d %d %d %d\n", spell(5), spell(6), address(u, 12), address(u, 13));
	return 0;
}
