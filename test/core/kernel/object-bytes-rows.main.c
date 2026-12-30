#include <stdio.h>
int beyond;
static union { long all; char bytes[4096]; } ground;
void *carve(unsigned long bytes, int how) { printf("%lu/%d ", bytes, how); return bytes > sizeof ground ? 0 : ground.bytes; }
int twelve(long *), few(long *), many(unsigned long, long *), trust(int, int, long *), nested(unsigned long, unsigned, long *), halls(int, int, long *), two_halls(long *), inspected(int, long *);
static void say(int got, long *left) { printf("%d: %ld %ld %ld %ld\n", got, left[0], left[1], left[2], left[3]); left[0] = left[1] = left[2] = left[3] = 0; }
int main(void)
{
	long left[4] = { 0 };
	say(twelve(left), left);
	say(few(left), left);
	for (unsigned long n = 0; n < 30; n += 9) say(many(n, left), left);
	say(many(~0ul / 4, left), left);
	say(many(600, left), left);
	say(trust(4, 6, left), left);
	say(trust(9, 1, left), left);
	say(nested(5, 3, left), left);
	say(nested(~0ul, 3, left), left);
	for (int i = 0; i < 4; i++) say(halls(3, i, left), left);
	say(two_halls(left), left);
	say(inspected(6, left), left);
	printf("%d never built\n", beyond);
	return 0;
}
