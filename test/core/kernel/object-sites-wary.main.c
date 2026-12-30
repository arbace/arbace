/* object-sites-wary.c's harness: each function where its number is the one gcc knows and where it is not, and the bell after each. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern int rung;
struct pair { int first, rest[2]; };
int sum(int, int), low(int), third(const int *), pair(const struct pair *), between(int), gap_of(const short *), flagged(int), by_choice(int), told(int), whispered(int), by_name(int), known_four(void), by_table(int), by_alias(void);
int short_of(void), plainly(int), beside(int, int);
static void say(const char *what, int got) { printf("%s %d rung %d\n", what, got, rung); rung = 0; }
int main(void)
{
	int three[3] = { 7, 8, 4 }, other[3] = { 7, 8, 9 };
	struct pair p = { 5, { 6, 4 } }, q = { 5, { 4, 6 } };
	short shorts[4] = { 0 };
	say("sum", sum(1, 3)); say("sum", sum(1, 4));
	say("low", low(12)); say("low", low(13));
	say("third", third(three)); say("third", third(other));
	say("pair", pair(&p)); say("pair", pair(&q));
	say("between", between(4)); say("between", between(5));
	say("gap_of", gap_of(shorts));
	say("flagged", flagged(9)); say("flagged", flagged(8));
	say("by_choice", by_choice(6)); say("by_choice", by_choice(7));
	say("told", told(5)); say("told", told(6));
	say("whispered", whispered(3)); say("whispered", whispered(4));
	say("by_name", by_name(4)); say("by_name", by_name(5));
	say("known_four", known_four()); say("by_table", by_table(4)); say("by_table", by_table(5)); say("by_alias", by_alias());
	say("short_of", short_of());
	say("plainly", plainly(41)); say("plainly", plainly(40));
	say("beside", beside(40, 1)); say("beside", beside(41, 1));
	return 0;
}
