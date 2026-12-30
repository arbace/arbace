/* object-msabi-retaddr.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
__attribute__((ms_abi)) unsigned long whence(unsigned long, unsigned long, void **);
void *plain(int);
__attribute__((noinline)) static int near_to(void *p, void *f) { return (char *)p > (char *)f && (char *)p < (char *)f + 400; }
int main(void)
{
	void *from = 0, *p = plain(1);
	unsigned long n = whence(3, 4, &from);
	printf("%lu %d %d\n", n, near_to(from, (void *)main), near_to(p, (void *)main));	/* 34 1 1 */
	return 0;
}
