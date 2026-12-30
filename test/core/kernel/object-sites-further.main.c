/* object-sites-further.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct locker { long number; short hooks[6]; char note[28]; };
struct corridor { int doors; const struct locker *at[3]; };
extern struct locker own;
int ask(int n) { return n; }
int visited(const struct corridor *), home(void), door(int);
int main(void)
{
	const struct locker row[3] = { { 1, { 4 }, "gone fishing" }, { 2, { 5 }, "" }, { 3, { 6 }, " a  b c d e f g h i j k l m" } };
	for (int doors = 0; doors < 4; doors++) { const struct corridor c = { doors, { &row[2], row, &row[1] } }; printf("%d ", visited(&c)); }
	for (int day = 0; day < 12; day++) printf("%d ", door(day));
	const int first = home();
	printf("%d %d\n", first, home());
	return 0;
}
