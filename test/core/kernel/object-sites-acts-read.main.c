/* object-sites-acts-read.c's harness: NULL where gcc's answer 0 keeps the read away, a number below and above the bound; N never 0. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct cell { int used, left; };
int first(struct cell *), both(struct cell *), turned(struct cell *), part(int, int);
int main(void)
{
	struct cell low = { 1, 2 }, high = { 9, 20 };
	printf("%d %d\n", first(&low), first(&high)); printf("%d %d %d\n", both(&low), both(&high), both(0));
	printf("%d %d\n", turned(&low), turned(&high)); printf("%d %d %d\n", part(100, 3), part(5, 5), part(7, 0));
	return 0;
}
