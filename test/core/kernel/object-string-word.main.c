/* object-string-word.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
long call(long a, long b, long c) { return a * 100 + strlen((const char *)b) * 10 + strlen((const char *)c); }
long empty(int);
int second(void), chosen(int), wide(void), both(int);
_Bool truth(void);
int main(void)
{
	printf("%ld %c %c %c %c %d %d %d\n", empty(3), second(), chosen(1), chosen(0), wide(), truth(), both(0), both(1));	/* 304 b y n d 1 10 11 */
	return 0;
}
