/* object-asm-early.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
long after(long), before(long), fixed(long), both(long), none(long);
long given(long a) { return a * 3 + 1; }
int main(void)
{
	for (long i = 0; i < 5; i++)
		printf("%ld %ld %ld %ld %ld\n", after(i * 11), before(i * 11), fixed(i * 11), both(i * 11), none(i * 11));
	return 0;
}
