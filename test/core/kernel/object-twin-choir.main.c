// object-twin-choir.c's harness, with the other unit's choir_lent. Arbace's own, EPL-1.0.
#include <stdio.h>
struct choir { long hall; int voice[]; };
static _Alignas(16) char stage[512];
void *seats(unsigned long bytes) { return bytes <= sizeof(stage) ? stage : 0; }
unsigned int tuned(unsigned int n) { return n * 5 % 7; }
void told(const char *what, long all, long part) { printf("%s: %ld %ld\n", what, all, part); }
struct choir *choir_lent(unsigned int singers)
{
	struct choir *c = seats(sizeof(struct choir) + singers * sizeof(int));

	if (!c)
		return 0;
	c->hall = singers * 3 + tuned(singers);
	if (tuned(c->hall) > 4)
		c->hall += tuned(singers + 1) * 7;
	return c;
}
void sung_made(unsigned int singers);
void sung_twice_made(unsigned int singers);
void sung_lent(unsigned int singers);

int main(void)
{
	for (unsigned int n = 0; n < 200; n += 37) {
		sung_made(n);
		sung_twice_made(n + 1);
		sung_lent(n + 2);
	}
	return 0;
}
