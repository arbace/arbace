/* object-asm-letter.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
long written(long), given(long), high(long), same(long), any(long), one_of(long);
int main(void)
{
	for (long i = 0; i < 4; i++)
		printf("%ld %ld %ld %ld %ld %ld\n", written(i * 259), given(i * 259), high(i * 259), same(i * 259), any(i * 259), one_of(i * 259));
	return 0;
}
