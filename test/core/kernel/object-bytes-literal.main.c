/* object-bytes-literal.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
void all(long *, int);
int spell(int);
void *last;
void met(void *p) { last = p; }
int main(void)
{
	long a[13];
	int i;
	all(a, 1);
	for (i = 0; i < 13; i++) printf("%ld ", a[i]);
	printf("%d %d\n", spell(5), spell(6));
	return 0;
}
