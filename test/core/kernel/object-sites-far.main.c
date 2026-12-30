/* The harness of object-sites-far.c: each function's number, and each check that runs seen to stop the program. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <setjmp.h>
typedef unsigned long size;
size many(size), sames(size), downs(void), ring(size, int), hand(size);
struct ops { size (*check)(size); };
size stepped(size);
size moved(struct ops *, const struct ops *);
extern size (*const checks[])(size);
static jmp_buf out;
void stop(size have, size want) { printf("stop %lu %lu\n", have, want); longjmp(out, 1); }
#define SHOW(x) do { if (!setjmp(out)) printf(#x " %lu\n", (unsigned long)(x)); } while (0)
int main(void)
{
	SHOW(many(3)); SHOW(many(8)); SHOW(many(9));
	SHOW(sames(1)); SHOW(sames(8)); SHOW(sames(12)); SHOW(downs());
	SHOW(ring(2, 0)); SHOW(ring(16, 5)); SHOW(ring(17, 5));
	SHOW(stepped(1)); SHOW(hand(8)); SHOW(hand(10));
	struct ops a = { 0 }, b = { checks[0] };
	SHOW(moved(&a, &b)); SHOW(a.check == b.check);
	return 0;
}
