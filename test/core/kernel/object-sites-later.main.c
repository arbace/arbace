/* object-sites-later.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int lamp(int, unsigned char), level(unsigned char), turns(const unsigned char *, int);
int main(void)
{
	static const unsigned char p[] = { 1, 2, 3, 7 };
	printf("%d %d %d %d\n", lamp(1000, 0), lamp(1000, 2), lamp(1000, 5), level(3));
	printf("%d %d\n", turns(p, 4), turns(p, 0));
	return 0;
}
