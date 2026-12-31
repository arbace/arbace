/* Our own writing: machine.c's other side. */
#include <stdio.h>
typedef unsigned long word;
extern long reckon(const unsigned char *, long, word *);
extern word walker(word, word, word);
int main(void)
{
	static const char *const lines[] = { "", "1+", "2* 3+", "12+34+*", "d*", "9(2*)", "5(d3+x-)", "3(2(1+)2*)", "~", "7~-", "1 2 3 x-*", "4?", "9(9(9(1+)))", "\xff", "1\x01" };
	word n;
	for (unsigned i = 0; i < sizeof lines / sizeof *lines; i++) {
		long v = reckon((const unsigned char *)lines[i], 1000 + i, &n);
		printf("%s: %ld in %lu\n", lines[i], v, n);
	}
	for (word i = 0; i < 12; i++)
		printf("%lx %lx\n", walker(0x123456789abcdefUL * (2 * i + 1), 0x500050, i * 5), walker(01234, i, 3));
	printf("%lx\n", walker(0x1111111111111111UL, 7, 1000));
	return 0;
}
