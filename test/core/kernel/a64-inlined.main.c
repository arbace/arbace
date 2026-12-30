/* a64-inlined.c's harness: each function's calls of `checked` and what it gives. Arbace's own, EPL-1.0. */
#include <stdio.h>
static int seen; static long sum;
void checked(int n) { seen++; sum += n; }
int ask(int n) { sum = sum * 3 + n; sum %= 1000003; return n * 2 + 1; }
int fixed(int), deeper(int), varied(int, int), within(int), both(int), without(int, int);
extern int (*const table[1])(int);
static void say(const char *name, int r) { printf("%s %d %d %ld\n", name, r, seen, sum); seen = 0; sum = 0; }
int main(void)
{
	for (int v = 1; v < 4; v++) {
		say("fixed", fixed(v)); say("deeper", deeper(v)); say("varied", varied(v, v));
		say("table", table[0](v)); say("within", within(v)); say("both", both(v)); say("without", without(v, v));
	}
	return 0;
}
