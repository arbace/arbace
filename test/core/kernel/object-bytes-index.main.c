/* object-bytes-index.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own. */
#include <stdio.h>
typedef unsigned long size;
void answers(size *);
void use(void *p) { __asm__ volatile("" : : "r"(p) : "memory"); }
int main(void)
{
	size a[12];
	int i;
	answers(a);
	for (i = 0; i < 12; i++) printf("%ld ", (long)a[i]);
	printf("\n");
	return 0;
}
