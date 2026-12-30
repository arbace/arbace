/* object-bytes-left.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef unsigned long size;
size eight(size), nine(size), on_shelf(size), stranger(const char *, size), by_pointer(size);
void use(void *p) { __asm__ volatile("" : : "r"(p) : "memory"); }
int main(void)
{
	size n;
	for (n = 0; n < 10; n += 3) printf("%lu %lu %lu %lu %lu\n", eight(n), nine(n), on_shelf(n), stranger("a", n), by_pointer(n));
	return 0;
}
