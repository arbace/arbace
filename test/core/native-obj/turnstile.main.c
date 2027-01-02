/* Our own writing: turnstile.c's other side. */
#include <stdio.h>
int closed(int), shut(int), barred(int), locked(int), round_to(int), below(int), band(int), lowest(int), gates(int), arms(int), asked(unsigned long), worn(int), fresh(int), clipped(int), ends(unsigned long);
int main(void)
{
	static const unsigned long tallies[] = { 0, 1, 12, -1, -27, -28, 1ul << 63, (1ul << 63) + 1, (1ul << 63) + 2, (1ul << 63) - 3 };
	static const int tokens[] = { 0, 0x80, 0xff, 0x100, 0x180, -1 };
	printf("%d %d %d %d %d\n", closed(50), shut(50), barred(50), locked(50), round_to(50));
	printf("%d %d %d\n", below(50), band(50), lowest(50));
	printf("%d %d\n", gates(0), arms(0));
	for (unsigned i = 0; i < sizeof tallies / sizeof *tallies; i++)
		printf("%d %d\n", asked(tallies[i]), ends(tallies[i]));
	for (unsigned i = 0; i < sizeof tokens / sizeof *tokens; i++)
		printf("%d %d %d\n", worn(tokens[i]), fresh(tokens[i]), clipped(tokens[i]));
	return 0;
}
