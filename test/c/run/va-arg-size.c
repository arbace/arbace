/* ci-run verdict: exit 0. The type of a va_arg may be variably modified, and its sizes are evaluated once, before the argument is read, as a cast's
   are (6.7.7.1p5, 6.7.7.3p5; gcc's c_build_va_arg after the type's own expressions): ci lost the ++ in `va_arg (l, typeof (int (*)[++i]))` without a word,
   and the pointer had no row size. Checks itself. */
#include <stdarg.h>
#include <stdio.h>

static int bad;
static void want(const char *what, int got, int is) { if (got != is) { printf("%s: %d, not %d\n", what, got, is); bad = 1; } }
static int table[3][4] = { { 1, 2, 3, 4 }, { 5, 6, 7, 8 }, { 9, 10, 11, 12 } };

static void rows(int n, ...)
{
	va_list l;
	int i = 1, j = 0, k = 0;
	va_start(l, n);
	int (*p)[4] = va_arg(l, typeof (int (*)[++i]));
	want("the size counted", i, 2);
	want("the argument read", (*p)[3], 4);
	want("the row", va_arg(l, typeof (int (*)[i++ * 2]))[1][1], 6);
	want("the size counted once", i, 3);
	want("two sizes", va_arg(l, typeof (int (*)[(j++, 3)][(k++, 4)]))[0][2][0], 9);
	want("each counted", j * 10 + k, 11);
	want("the next argument", va_arg(l, int), -5);
	va_end(l);
}

static void casts(void)
{
	void *p = table;
	int i = 0;
	(void) (int (*)[++i]) p;
	want("a cast's", i, 1);
	(void) (typeof (int (*)[++i])) p;
	want("a cast's typeof", i, 2);
	want("a cast's row", ((int (*)[i++ + 2]) p)[1][0], 5);
	want("a cast's, once", i, 3);
}

int main(void)
{
	rows(0, table, table, table, -5);
	casts();
	return bad;
}
