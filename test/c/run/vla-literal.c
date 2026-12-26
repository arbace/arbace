/* ci-run verdict: exit 0. A compound literal's type name may be variably modified (a pointer to an array of variable size; the literal itself may not be
   one, 6.5.3.6p1), and its sizes are evaluated each time the literal is, as a cast's are: ci lost the ++ in `(int (*)[++i]){ p }` without a word, and
   the pointer had no row size. Checks itself. */
#include <stdio.h>

static int bad, global;
static int table[3][4] = { { 1, 2, 3, 4 }, { 5, 6, 7, 8 }, { 9, 10, 11, 12 } };
static void want(const char *what, int got, int is) { if (got != is) { printf("%s: %d, not %d\n", what, got, is); bad = 1; } }
static int cell(int (*rows)[4], int r, int c) { return rows[r][c]; }

int main(void)
{
	void *kept;
	int n = 3, k = 0, seen;
	kept = (int (*)[++global]){ table };
	want("assigned", global * 10 + (kept == table), 11);
	(void)(int (*)[++global]){ table };
	want("cast to void", global, 2);
	(int (*)[++global]){ table };
	want("a statement alone", global, 3);
	seen = ((int (*)[++n]){ table })[2][1];
	want("its rows", seen * 10 + n, 104);
	int (**to)[4] = &(int (*)[n]){ table };
	want("its address", (*to)[1][3], 8);
	seen = cell((int (*)[k++ + 4]){ table }, 2, 3);
	want("an argument", seen * 10 + k, 121);
	for (int i = 0; i < 3; i++)
		(void)(int (*)[++k]){ kept };
	want("each time around", k, 4);
	(void)(int (*)[++k]){ (seen = k, table) };
	want("before the initializer", seen, 5);
	want("in a sizeof, not at all", (int)sizeof (int (*)[++k]){ table } + k, (int)sizeof (void *) + 5);
	struct { int (*rows)[4]; } s = { (int (*)[k - 1]){ table } };
	want("in an initializer", s.rows[1][0], 5);
	return bad;
}
