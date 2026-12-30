/* object-addr-end.c's second unit and hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
long member(void), rows(void), cells(void), kept(void);
int main(void)
{
	printf("%ld %ld %ld %ld\n", member(), rows(), cells(), kept());
	return 0;
}
