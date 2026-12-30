/* object-sites-acts-beside.c's harness: a few stalls, each named by the sum before. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct stall { unsigned char pears; unsigned short plums; };
static struct stall stalls[7] = { { 4, 10 }, { 1, 33 }, { 0, 2 }, { 250, 60000 }, { 12, 7 }, { 9, 0 }, { 2, 91 } };
struct stall *next(unsigned sum) { return &stalls[sum % 7]; }
unsigned rounds(unsigned), sensed(void), told(struct stall *, unsigned);
int main(void)
{
	for (unsigned n = 0; n < 9; n++) printf("%u ", rounds(n));
	printf("%u\n", sensed());
	for (unsigned n = 0; n < 7; n++) printf("%u ", told(&stalls[n], n));
	printf("\n");
	return 0;
}
