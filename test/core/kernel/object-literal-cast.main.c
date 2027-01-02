/* object-literal-cast.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own. */
#include <stdio.h>
unsigned long seal(unsigned long), sown(unsigned);
int halves(void), second(void), inside(void);
unsigned pair(int), named(void);
int main(void)
{
	printf("%lx %lx\n", seal(0), seal(1957));	/* afcac291026e79ab afcac2910270c63e */
	printf("%lx %lx %lx %lx %lx\n", sown(1), sown(2), sown(4), sown(8), sown(13));	/* 45474153 4c4c4944 4b45454c 454c414b 18d6475c3a */
	printf("%x %x %x\n", pair(0), pair(1), pair(2));	/* 41424546 49534e4e 534c4c45 */
	printf("%d %x %c %x\n", halves(), named(), second(), inside());	/* 17058 656d616e M 43 */
	return 0;
}
