/* ci-run verdict: exit 0. `typeof (int[n++]);` declares nothing and evaluates its sizes all the same, a structure's too, once each time it is reached; and a
   declaration by such a typeof evaluates them before its variable is laid out. ci lost the ++. Checks itself. */
#include <stdio.h>

static int bad;
static void want(const char *what, int got, int is) { if (got != is) { printf("%s: %d, not %d\n", what, got, is); bad = 1; } }

int main(void)
{
	int n = 4, turns = 0, picks = 0;
	typeof(int[n++]);
	want("an array", n, 5);
	typeof(struct { char a[n++]; short b[++n]; });
	want("a structure's two members", n, 7);
	typeof(union cup { char a[n++]; });
	want("a union with a tag", n, 8);
	const typeof(int (*)[n++]);
	want("a pointer to an array, const", n, 9);
	do { typeof(char[n--]); turns++; } while (n > 5);
	want("each time around", turns, 4);

	typeof(struct { char a[n++]; }) one, two;
	one.a[4] = 1, two.a[4] = 2;
	want("two variables, one evaluation", n, 6);
	want("their size", sizeof two, 5);
	want("each its own", one.a[4] + two.a[4], 3);

	struct row { int cell[n]; } rows[2], *row = rows;
	typeof(row[picks++]) copy;
	want("an expression whose type is of variable size", picks, 1);
	want("its size", sizeof copy, 24);
	typeof(picks++);
	want("one whose type is not", picks, 1);
	return bad;
}
