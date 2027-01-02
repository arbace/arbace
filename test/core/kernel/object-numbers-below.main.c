/* object-numbers-below.c's harness: what each gives, and what it called. Arbace's own. */
#include <stdio.h>
#include <stdlib.h>
struct hold { unsigned long crates : 40; };
static int told, given;
void cold(int n) { told += n; }
char *shelf(unsigned long n) { given = (int)n; return malloc(n); }
void clear(char *p) { free(p); }
int cellar(short), porch(signed char);
long room(struct hold *), next(struct hold *);
int main(void)
{
	static const int degs[] = { -128, -8, -7, -6, -5, -1, 0, 5, 127 };
	static const unsigned long rows[] = { 0, 1, 0xfffffffffe, 0xffffffffff };
	for (int i = 0; i < 9; i++) {
		told = 0; int a = cellar((short)degs[i]), t = told;
		told = 0; int b = porch((signed char)degs[i]);
		printf("%d: %d told %d, %d told %d\n", degs[i], a, t, b, told);
	}
	for (int i = 0; i < 4; i++) {
		struct hold h = { rows[i] };
		long a = room(&h); int g = given; long b = next(&h);
		printf("%lx: %ld of %d, %ld of %d\n", rows[i], a, g, b, given);
	}
	return 0;
}
