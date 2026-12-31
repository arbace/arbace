/* object-bytes-outside.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own. */
#include <stdio.h>
typedef unsigned long size;
void answers(size *);
int main(void)
{
	size a[22];
	int i;
	answers(a);
	for (i = 0; i < 22; i++) printf("%ld ", (long)a[i]);
	printf("\n");
	return 0;
}
