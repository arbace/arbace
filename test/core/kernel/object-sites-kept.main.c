/* object-sites-kept.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int either(int), least(unsigned long), asked(int);
int ask(void) { return 11; }
int main(void)
{
	printf("%d %d %d %d %d %d\n", either(0), either(1), least(2), least(40), asked(0), asked(1));
	return 0;
}
