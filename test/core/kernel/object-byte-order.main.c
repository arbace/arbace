/* object-byte-order.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct wire;
int length_of(const struct wire *);
void set_kind(struct wire *, int);
int main(void)
{
	_Alignas(4) unsigned char b[8] = { 0, 0, 1, 2, 0, 0, 0, 0 };
	printf("%d", length_of((struct wire *)b));	/* 258 */
	set_kind((struct wire *)b, 3);
	printf(" %d %d\n", b[4], b[5]);	/* 0 3 */
	return 0;
}
