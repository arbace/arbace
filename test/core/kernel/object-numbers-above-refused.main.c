/* object-numbers-above-refused.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
int ask(int n) { return n; }
struct posts { const long *near; long far; };
long swapped(long, long), flagged(long, long), loaded(const struct posts *), planed(long, long), stepped(long, long, long), by_wall(long, long), after_all(long, long);
long gone_home(long), within(long), under_ground(long), driven(long *);
int main(void)
{
	long post[2] = { 8, 8 }; const struct posts p = { post, 8 };
	printf("%ld %ld %ld %ld %ld %ld\n", swapped(8, 8), flagged(8, 8), loaded(&p), planed(8, 8), stepped(8, 8, 8), by_wall(8, 8));
	printf("%ld %ld %ld %ld %ld\n", after_all(8, 8), gone_home(8), within(8), under_ground(8), driven(post));
	return 0;
}
