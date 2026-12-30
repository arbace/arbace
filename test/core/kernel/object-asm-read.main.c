/* object-asm-read.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
unsigned high(unsigned long *);
void set_high(unsigned long *, unsigned);
int unnamed(void);
int turned(int);
int named(int);
int texts(void);
int texts_too(void), text_reads(void);
int files(void);
void needs_frame(void);
_Bool low(int, int), tied(int);
int in_d(int), scoped(int), both_ways(unsigned long *);
int main(void)
{
	unsigned long a[8] = { 0x1122334455667788, 2, 3, 4, 5, 0x99, 7, 8 }, w;
	printf("%x\n", high(a));
	set_high(a, 0x10);
	for (int i = 0; i < 8; i++)
		printf("%lx ", a[i]);
	printf("\n%d\n", unnamed());
	printf("%d %d %d %d\n", turned(3), turned(0), turned(-2), named(4));
	printf("%d %d %d %d\n", texts(), files(), texts_too(), text_reads());	/* 5 9 6 8 */
	needs_frame();
	printf("%d %d %d %d\n", low(1, 2), low(2, 2), tied(256), tied(257));
	printf("%d %d", in_d(4), scoped(3));
	printf(" %d\n", scoped(0));
	w = 0x500000009UL;
	printf("%d", both_ways(&w));
	w = 0xfffffffb00000009UL;
	printf(" %d\n", both_ways(&w));
	return 0;
}
