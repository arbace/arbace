/* object-copy-type.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct record;
int size_of(const struct record *);
unsigned long bytes(void);
int main(void)
{
	_Alignas(8) unsigned char b[12] = { 1, 2, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0 };
	printf("%d %lu\n", size_of((struct record *)b), bytes());	/* 2 5 */
	return 0;
}
