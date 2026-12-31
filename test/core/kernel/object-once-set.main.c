/* object-once-set.c's harness: what each function gives, how often the keeper was woken and with what. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct lamp { int worn, oil; };
int evening(int), alone(struct lamp *, int), trim(struct lamp *), midnight(struct lamp *, int), dawn(struct lamp *, int);
void bells(struct lamp *, int);
int again(int), by_storm(int, int), by_storm_later(int, int), lent(int), lent_before(int), leaves(int, int), by_hand(int), by_rounds(int), all_night(const int *, int), by_day(struct lamp *, int), by_night(struct lamp *);
static int woken; static long told;
void wake(int n) { woken++; told = told * 7 + n; }
/* (nobody counts these: a function whose answer stays 0 calls it where gcc's program may not) */
void nod(int n) { (void)n; }
void (*whom)(int) = nod;
int ask(int n) { return n * 2 + 1; }
void lend(int *hours) { *hours += 3; }
static void say(const char *who, int r) { printf("%s %d, woken %d times: %ld\n", who, r, woken, told); woken = 0; told = 0; }
int main(void)
{
	static const int logs[] = { 3, 1, 0, 2 };
	for (int n = 0; n < 12; n += 3) {
		struct lamp l = { n, 100 - n }, m = l, k = l; /* (a lamp for each that must tell its own) */
		say("evening", evening(n));
		say("trim", trim(&l));
		bells(&l, n / 6); say("bells", l.worn * 1000 + l.oil);
		say("midnight", midnight(&l, n / 3)); say("dawn", dawn(&m, 100 - n > 94));
		say("alone", alone(&k, n < 5));
		say("again", again(n));
		say("by_storm", by_storm(n, 1) * 100 + by_storm(n, 0));
		say("by_storm_later", by_storm_later(n, 1) * 100 + by_storm_later(n, 0));
		say("lent", lent(n)); say("lent_before", lent_before(n));
		say("leaves", leaves(n, 0) * 100 + leaves(n, 5));
		say("by_hand", by_hand(n)); say("by_rounds", by_rounds(n));
		say("all_night", all_night(logs + n / 3, 4 - n / 3) * 1000 + all_night(logs, 2));
		say("by_day", by_day(&k, n / 3)); say("by_night", by_night(&k));
	}
	return 0;
}
