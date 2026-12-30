/* Our own writing: asks.c's other side. */
#include <stdio.h>
struct week { short days[7]; char moon; }; int moons(const struct week *, int), text(const char *, int), harvest(int);
int main(void)
{
	static const struct week year[4] = { { { 1 }, 1 }, { { 2, [6] = 9 }, 0 }, { { 3 }, 2 }, { { 4 }, 1 } };
	printf("%d %d %d %d\n", moons(year, 4), moons(year, 1), text("abcd", 0), text("abcd", 2));
	printf("%d %d\n", harvest(1), harvest(22));
	return 0;
}
