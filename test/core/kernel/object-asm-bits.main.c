/* object-asm-bits.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
_Bool bit(long nr, const unsigned long *p);
_Bool bit_nine(const unsigned long *p);
unsigned long first_set(unsigned long x);
int last_set(unsigned long x);
unsigned swap32(unsigned x);
unsigned long multiply(unsigned long a, unsigned long b, unsigned long *high);
unsigned long divide(unsigned long low, unsigned long high, unsigned long by, unsigned long *rest);
unsigned pay(unsigned purse, unsigned price, int *loans);
unsigned long each(unsigned long n, unsigned long lot);

int main(void)
{
	unsigned long words[2] = { 0x21, 0x40 }, w = 0x200, beside = 0x100, low, high, rest;
	printf("bit: %d %d %d\n", bit(5, words), bit(6, words), bit(70, words));
	printf("bit_nine: %d %d %d\n", bit_nine(&w), bit_nine(words), bit_nine(&beside));
	printf("first_set: %lu %lu\n", first_set(0x60), first_set(1));
	printf("last_set: %d %d %d\n", last_set(0x60), last_set(1UL << 63), last_set(0));
	printf("swap32: %x\n", swap32(0x12345678));
	low = multiply(0x8000000000000001, 6, &high);
	printf("multiply: %lu %lu\n", high, low);
	low = divide(1234567, 3, 1000000007, &rest);
	printf("divide: %lx %lu\n", low, rest);
	unsigned purse = 10;
	int loans = 2;
	for (unsigned price = 4; price < 8; price++) { purse = pay(purse, price, &loans); printf("pay: %u %d\n", purse, loans); }
	printf("each: %lu %lu %lu\n", each(3, 8), each(8, 8), each(1UL << 63, 8));
	return 0;
}
