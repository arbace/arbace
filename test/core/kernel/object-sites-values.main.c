/* object-sites-values.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
typedef unsigned long size;
struct tray { long sum; short last; int turns; };
int number(const char *, size), either(const char *, int), again(const char *, int), narrow(const char *, int), callers(const char *, int), statement(const char *, int);
int since(int), since_some(int, int), since_asm(int), between(int), two_calls(void), turns(int, int), turned(int), rung(struct tray *, int);
size climbed(int, long *);
static int asked = 6;
int ask(void) { return asked; }
void late(size n) { printf("late %lu\n", n); }
void bring(char *to, const char *from, size n) { memcpy(to, from, n); }
int main(void)
{
	const char *s = "abcdefghijklmnop";
	struct tray t = { 0, 0, 0 };
	long step = 5;
	printf("%d %d %d\n", number(s, 2), number(s, 7), number(s, 400));
	printf("%d %d %d %d\n", either(s, 0), either(s, 1), again(s, 1), again(s, 3));
	printf("%d %d", narrow(s, 0), narrow(s, 1)); asked = 200; printf(" %d\n", narrow(s, 1));
	printf("%d %d %d %d\n", callers(s, 0), callers(s, 1), callers(s, 8), callers(s, 9));
	printf("%d %d\n", statement(s, 0), statement(s, 1));
	asked = 6; printf("%d %d %d %d %d %d %d %d\n", since(4), since_some(4, 0), since_some(4, 1), since_asm(4), between(4), two_calls(), turns(9, 3), turned(3));
	int r = rung(&t, 8); printf("%d %ld %d %d %lu\n", r, t.sum, t.last, t.turns, climbed(3, &step));
	return 0;
}
