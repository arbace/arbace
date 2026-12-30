/* object-asm-call.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct ops { long (*op)(long); };
extern volatile int noted;
void note(void);
unsigned share(unsigned sweets, unsigned children, unsigned *left);
long apply(long x);
unsigned char twice_byte(unsigned char);
unsigned short twice_short(unsigned short);
unsigned twice_int(unsigned);
unsigned long twice_long(unsigned long);

int main(void)
{
	unsigned each, left;
	note();
	note();
	printf("note: %d\n", noted);
	printf("twice: %d %d %u %lu\n", twice_byte(200), twice_short(21000), twice_int(42), twice_long(1UL << 40));
	each = share(100, 7, &left);
	printf("share: %u, left %u\n", each, left);
	each = share(3000000000u, 4000000000u, &left);
	printf("share: %u, left %u\n", each, left);
	printf("apply: %ld\n", apply(14));
	return 0;
}
