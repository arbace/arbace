/* ci-run verdict: exit 0. Since C99 a selection statement and an iteration statement are blocks, and so is each substatement (6.8.4p3, 6.8.5p5): a tag
   or an enumerator declared in the controlling expression may be declared again in the substatement, and both end with the statement (ci refused the
   second as a redefinition). Checks itself; the program prints the cases that differ. */
#include <stdio.h>

struct tag { char c[1]; };
enum { WORD = 1 };
#define SIZE(n) sizeof (struct tag { char c[n]; })
#define NAME(n) sizeof (enum { WORD = n })

static int bad;
static void want(int line, int got, int is) { if (got != is) { printf("line %d: %d, not %d\n", line, got, is); bad = 1; } }
#define WANT(got, is) want(__LINE__, got, is)

int main(void)
{
	int a = 0, b = 0, n = 0;
	if ((a = SIZE(2))) b = SIZE(3); else b = SIZE(4);
	WANT(a * 10 + b, 23); WANT(sizeof (struct tag), 1);
	if ((a = SIZE(2)) == 3) b = SIZE(3); else if ((a = sizeof (struct tag)), (b = SIZE(5)) == 5) n = sizeof (struct tag); else n = SIZE(6);
	WANT(a * 100 + b * 10 + n, 255);
	if (NAME(7) && WORD == 7) { a = WORD; enum { WORD = 8 }; b = WORD; }
	WANT(a * 100 + b * 10 + WORD, 781);
	switch (SIZE(4)) { case sizeof (struct tag): a = SIZE(6); break; default: a = 0; }
	WANT(a * 10 + sizeof (struct tag), 61);
	n = 2; while ((a = SIZE(3)), n) b = SIZE(2) + sizeof (struct tag), n--;
	WANT(a * 10 + b, 34);
	n = 0; do b = sizeof (struct tag); while ((a = SIZE(7)), n++ < 2);
	WANT(a * 10 + b, 71);
	for (n = SIZE(3); n > (int)NAME(0) - (int)sizeof (int) + WORD; n--) { a = sizeof (struct tag); b = SIZE(9); }
	WANT(a * 10 + b, 39); WANT(sizeof (struct tag) + WORD, 2);
	return bad;
}
