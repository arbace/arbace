/* object-asm-redzone.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
long leaf(long a, long i);
int main(void)
{
	for (long i = 0; i < 4; i++) printf("%ld\n", leaf(10, i));
	return 0;
}
