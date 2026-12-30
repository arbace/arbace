/* ci-run verdict: exit 0. A ferry's hold measured in a type's name, where C evaluates what the size says each time it comes by: the array that a pointer to a function
   gives a pointer to, the type of a `static` pointer (each time its declaration is reached), a member's array of a structure defined in a type; and a `return`, a `break`, a `goto`
   in the size of a cast's, a literal's and a va_arg's type (gcc 15.2's, doc/core/SPEC.md §15.72). Checks itself. */
#include <stdarg.h>
#include <stdio.h>
static int book;
static int note(int n) { book = book * 10 + n; return n; }
static int horn(void *p) { book = 0; p = (void *)(char (*(*)(void))[note(1)][note(2)])p; return book + (p == 0) * 100; }
static int horns(void *p) { book = 0; char (*(*f[2])(void))[note(4)] = { 0 }; return book * 10 + (f[1] == 0) + (p == 0); }
static int anchor(int n) { static char (*held)[4]; int sum = 0; for (int i = 0; i < 3; i++) { static int (*rows)[1 + 0 * 1]; static char (*at)[({ if (i == n) return sum + 100; 4; })]; sum += 1 + (at != 0) + (rows != 0) + (held != 0); } return sum; }
static int drift(void) { book = 0; for (int i = 1; i < 4; i++) { static int (*rows)[note(1)]; if (rows) return -1; } return book; }
static char cells[8] = "abcdefg";
static char row(int n) { static char (*at)[({ n; })]; at = (void *)cells; return at[1][0]; }
static long loft(int n, void *p) { return (long)(char (*)[({ if (n != 3) return 0; 4; })])p; }
static int sail(int n, void *p) { int trips = 0; for (int i = 0; i < 5; i++) { p = (char (*)[({ if (i == n) break; 4; })])p; trips++; } return trips; }
static int moor(int n, void *p) { p = (char (*)[({ if (n > 2) goto quay; 4; })]){ p }; return p == 0; quay: return 7; }
static int hail(int n, ...) { va_list l; va_start(l, n); void *p = va_arg(l, typeof(char (*)[({ if (n == 0) { va_end(l); return 9; } 4; })])); va_end(l); return p == 0; }
static int crew(int n, void *p) { book = 0; p = (struct { char a[note(n)]; } *)p; struct { int k; char (*b)[note(n + 1)]; } *q = p; return book + (q == 0) * 100; }
int main(void)
{
	int bad = 0;
#define IS(what, x) do { int got = (what); if (got != (x)) { printf("%s: %d, not %d\n", #what, got, (x)); bad = 1; } } while (0)
	IS(horn(cells), 21); IS(horns(cells), 41);
	IS(anchor(0), 100); IS(anchor(2), 102); IS(anchor(5), 3); IS(drift(), 111);
	IS(row(2), 'c'); IS(row(3), 'd');
	IS(loft(2, cells) == 0, 1); IS(loft(3, cells) == (long)cells, 1);
	IS(sail(2, cells), 2); IS(sail(9, cells), 5); IS(moor(3, cells), 7); IS(moor(1, cells), 0);
	IS(hail(0, cells), 9); IS(hail(1, cells), 0); IS(crew(3, cells), 34);
	return bad;
}
