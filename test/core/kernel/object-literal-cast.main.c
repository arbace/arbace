/* object-literal-cast.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own. */
#include <stdio.h>
unsigned long lock(int);
int opens(unsigned), halves(void), second(void);
unsigned pair(int), named(void);
int main(void)
{
	printf("%lx %lx %lx %lx\n", lock(1), lock(2), lock(4), lock(8));	/* cd 494d 544e494d 4d41524f4a52414d */
	printf("%d %d %d\n", opens(0x4c4c4944), opens(0x21455552), opens(0x44));	/* 1 1 0 */
	printf("%x %x %x\n", pair(0), pair(1), pair(2));	/* 41424546 49534e4e 534c4c45 */
	printf("%d %x %c\n", halves(), named(), second());	/* 17058 656d616e M */
	return 0;
}
