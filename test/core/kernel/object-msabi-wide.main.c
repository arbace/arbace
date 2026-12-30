/* object-msabi-wide.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
__attribute__((ms_abi)) long wide(__int128 a, long b);
int main(void)
{
	printf("%ld\n", wide(((__int128)3 << 64) + 5, 7));	/* 3*16 + 7 = 55 */
	return 0;
}
