/* An assertion on a number of the running program (doc/core/SPEC.md §15.55): it may well be true when the program runs, but __builtin_constant_p is 0, since on no way to it does a constant
   make it true and no condition over it leaves the number, or the comparison, one value. gcc 15.2 drops each call at -O1, -O2 and -Os. Where a way or a condition does, gcc keeps
   it: object-numbers-refused.c. A baker's loaves.
   Of what c2r once printed `ordered` (a number that two ways give), `kneaded` (one read from memory after a store or a call), `passed` and `rounds` (one asked for in a loop) and `told` (one that a condition named before) are refused too: gcc 15.2 has no number there either, but without its object c2r has to show that ("0 only where it is shown"), and does not there. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow */
/* The rule for these is not written yet (N: a number of the running program is no constant to gcc, whatever it is): until it is, c2r leaves these functions in C by name, where gcc drops the call; then every one is printed. */
/* c2r-refused: shelves: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines day_shelf */
/* c2r-refused: week: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines day_week */
/* c2r-refused: change: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines day_change */
/* c2r-refused: capped: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines day_capped */
/* c2r-refused: swept: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines crumbs */
/* c2r-refused: two_left: an assertion c2r cannot decide */
/* c2r-refused: owed: an assertion c2r cannot decide */
/* c2r-refused: left_out: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines day_left */
/* c2r-refused: sent: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines day_sent */
/* c2r-refused: kneaded: an assertion c2r cannot decide */
/* c2r-refused: ordered: an assertion c2r cannot decide */
/* c2r-refused: passed: an assertion c2r cannot decide */
/* c2r-refused: rounds: an assertion c2r cannot decide */
/* c2r-refused: told: an assertion c2r cannot decide */
/* c2r-printed: day_plain day_shelf day_round day_week day_change day_capped day_usual day_trays day_told day_left day_sent plain delivered rounded noted halved refill monday friday settle trays crumbs */
#define SEEN(x) __builtin_constant_p(x)
#define INTO static inline __attribute__((__always_inline__))
typedef unsigned long size;
void past(void) __attribute__((__error__("past the end"), __noreturn__));
int ask(int);
void deliver(long *baked, int day, long *sold);
#define OVER(n, room) do { if ((n) > (room) && SEEN(n)) past(); } while (0)
/* the day's sum; more sold than baked must not be known. A function for each that asks, so that a reason names the shape */
#define DAY(name) INTO long name(long baked, long sold) { if (SEEN(sold > baked) && sold > baked) past(); return baked * 1000 + sold; }
DAY(day_plain) DAY(day_shelf) DAY(day_round) DAY(day_week) DAY(day_change) DAY(day_capped) DAY(day_usual) DAY(day_trays) DAY(day_told) DAY(day_left) DAY(day_sent)

/* parameters */
long plain(long sold, long baked) { return day_plain(baked, sold); }
/* members loaded through a pointer that was a void *, one of them set to 0 a turn before */
struct shop { long sold[3], baked; _Bool open[3]; };
long shelves(void *corner)
{
	struct shop *s = corner;
	long sum = 0;
	for (int i = 0; i < 3; i++) if (s->open[i]) sum += day_shelf(s->baked, s->sold[i]); else s->sold[i] = 0;
	return sum;
}
/* the caller's locals, which another unit fills; and parameters */
static long rounds(const long sold, const long baked, int days) { long sum = days; for (; days > 0; days--) sum += day_round(baked, sold) ^ days; return sum; }
long delivered(int days) { long sold, baked, sum = 0; for (int day = 1; day <= days; day++) { deliver(&baked, day, &sold); if (sold != baked * 2) sum += rounds(sold, baked, 2) * day; } return sum; }
long rounded(long baked, int days, long sold) { return rounds(sold, baked, days); }
/* a file's own arrays, which a function of the unit fills */
static long oven[4], till[4];
void noted(const long *book) { for (int day = 0; day < 4; day++) { till[day] = *book++; oven[day] = *book++; } }
long week(void) { long sum = 0; for (int day = 0; day < 4; day++) sum = sum * 3 + day_week(oven[day], till[day]); return sum; }
/* one number against itself turned round: 40, or 40 less what is loaded, and halved by an inlined function on a condition of its own */
INTO long halved(long due, int stale) { if (stale) due /= 2; return due; }
long change(const long *coins, int stale) { long due = 40; if (coins) due -= *coins; due = halved(due, stale); return day_change(due, -due); }
/* loaded behind a call, and behind a store that gcc sees, of the running program's number */
struct sack { unsigned char flour; size rye, salt; };
static void refill(struct sack *s, size rye) { s->salt = 12; s->rye = rye; }
long kneaded(struct sack *s, size rye) { if (rye & 1) refill(s, rye); ask(2); if (SEEN(s->flour) && s->flour >= 256) past(); OVER(s->rye, 50); OVER(s->salt, 50); return s->flour * 10000 + s->rye * 100 + s->salt; }
/* no more is sold than there is, 10 at least: one way by its condition, the other by what it writes */
static long capped(long baked, long sold) { if (baked < 10) baked = 10; if (sold > baked) sold = baked; return day_capped(baked, sold); }
long monday(long order) { return capped(24, order); }
long friday(long order, long baked) { return capped(baked, order); }
/* a file's own number where nobody said how many */
static long usual = 15;
void settle(long n) { usual = n; }
long ordered(long baked, long sold) { if (sold == -1) sold = usual; return day_usual(baked, sold); }
/* what one round leaves is what the next begins with, and one way gives a constant */
long trays(int shelves, long full) { long sum = 0; for (int i = 0; i < shelves; i++) { long next = full - ask(i); if (ask(i + 1) % 3 == 0) next = 2; sum += day_trays(full, next) * (i + 1); full = next; } return sum; }
/* a `?:`'s own condition says something of the number and leaves it more than one value; so does one that leaves two, of any sign */
#define FEW(n) ((n) > 9 ? 9 : (n))
INTO int crumbs(int n) { if (SEEN(FEW(n)) && (unsigned)FEW(n) > 9) past(); return FEW(n) + 1; }
int swept(int n) { return crumbs(12) * 400 + crumbs(7) * 20 + crumbs(n); }
int two_left(size loaves) { if (loaves >= 33) loaves = 4; OVER(loaves, 30); return loaves * 3; }
int owed(int coins) { if (coins > -1) return 5; const int due = coins < 30 ? coins : 30; OVER((size)due, 30); return due - 1; }
/* compared before, and both ways come here */
long told(long baked, long sold) { const int more = sold > baked ? ask(8) : 1; return day_told(baked, sold) * more; }
int passed(size loaves) { int log = 0; if (loaves == 31) log = ask(31); OVER(loaves, 30); return log + loaves; }
/* what a constant was, till another unit had the address */
long left_out(long *crate) { *crate = 12; ask(50); return day_left(9, *crate); }
long sent(int day) { long baked = 6, sold = 9; deliver(&baked, day, &sold); return day_sent(baked, sold); }
