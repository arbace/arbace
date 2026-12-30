/* object-numbers-thrown-size.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct letter { short sheet[3]; }; struct parcel { int side[3]; char tape; };
static int spent;
int stamp(int cents) { return spent += cents; }
int posted(const struct letter *, int), handed(const struct parcel *, int);
int main(void)
{
	const struct letter pile[5] = { { { 1, 2, 3 } }, { { 4, 5, 6 } }, { { 7, 8, 9 } }, { { 1, -9, 1 } }, { { 0, 6, 2 } } }; const struct parcel p = { { 10, 20, 30 }, 1 };
	for (int n = 0; n < 6; n++) { int a = posted(pile, n), b = handed(&p, n); printf("%d %d, spent %d\n", a, b, spent); }
	return 0;
}
