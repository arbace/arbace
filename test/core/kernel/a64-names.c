/* What the names in gcc's object say of a constant handed on (doc/core/SPEC.md §15.56). `crossing` is `inline` alone and stands in the object nowhere, so each call of it was inlined, which is the proof of its answers; and the names that each caller's code holds are a second one, and a check. A few passengers of a known
   number go by the rowboat, all others by the steamer: `family` holds `rowboat` and no `steam_boat`, `crowd` and `queue` the other way round, for ninety are too many and the queue's length is the running program's; `both` holds both, so its names don't say which of its calls went which way, and the first one is only `alike`.
   `toll` asks too, but both its ways lead to `purse`: no name tells them apart, and the first proof stands alone. Under ck-unsure `queue` hands its number as a constant, which it isn't, and the names take the answer back, while in `both`, whose two calls are then `alike`, they can't; under ck-names nobody asks them.
   A name is a proof only of what nothing else explains: `school` hands two numbers and holds no `steam_boat`, so neither of its calls went that way; `wedding` has two copies of the one call in `couple` and holds both names, so the names don't say which copy is which; and `notice` has the address of `gangway` besides, for its board. `stroll`'s one call goes into `spring`, where the name proves it, and into `summer`, where it proves nothing: its word is the weaker one.
   `tide` hands one number and beside it what it has just compared with six, which gcc knows too; and in `adrift` the bell rings for ever before the pilot is sent for, so that nobody sends for him in `storm` proves nothing.
   Where only the general way calls somebody, his absence is the proof: `barge` hands three bales, and nobody there calls `ask_weigher`, whom every copy with an unknown number would have asked; `market` has him asked for its other bales, so nothing is known of its two. And `notice` holds no `rope_ladder`, though its `gangway` proves nothing. A ferry's landing. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-names.o */
/* c2r-text: crossing(day, 4, true) */
/* c2r-text: crossing(day, waiting, false) */
/* c2r-text: toll(2, true) */
/* c2r-proof: family crossing 1 names rowboat */
/* c2r-proof: crowd crossing 1 copy - */
/* c2r-proof: both crossing 1 alike rowboat */
/* c2r-proof: gate toll 0 copy - */
/* c2r-proof: school crossing 1 names rowboat */
/* c2r-proof: school crossing 1 names rowboat */
/* c2r-proof: couple crossing 1 alike rowboat */
/* c2r-proof: notice boarding 1 lacks rope_ladder */
/* c2r-proof: barge ballast 1 lacks ask_weigher */
/* c2r-proof: market ballast 1 copy - */
/* c2r-proof: stroll crossing 1 alike rowboat */
/* c2r-proof: summer crossing 1 alike rowboat */
/* c2r-proof: tide crossing 1 alike rowboat */
/* c2r-proof: storm adrift 1 alike row_home */
/* c2r-proof: storm adrift 1 alike row_home */
/* c2r-mutant: ck-names */
/* c2r-mutant: ck-unsure */
/* c2r-mutant: ck-param */
/* c2r-mutant: ck-explained */
/* c2r-mutant: ck-by-names */
/* c2r-mutant: ck-endless */
/* c2r-mutant: ck-lacks */
#define FIXED(x) __builtin_constant_p(x)
int rowboat(int, int);
int steam_boat(int, int, int);
int purse(int);
int gangway(int);
int ask_weigher(int, int);
int rope_ladder(int, int);
int pin_up(int (*)(int), int);
void row_home(int, int);
void send_pilot(int, int);
volatile int bell;
/* the minutes a crossing takes: seven sit in the rowboat, and the steamer waits for its coal */
static inline int crossing(int day, int people)
{
	int minutes = 5;
	if (FIXED(people) && people < 8) minutes += rowboat(day, people); else minutes += steam_boat(day, people, day % 7);
	return minutes;
}
static inline int toll(int people) { return FIXED(people) ? purse(people * 3) : purse(people + people + people); }
int family(int day) { return crossing(day, 4); }
int crowd(int day) { return crossing(day, 90); }
int queue(int day, int waiting) { return crossing(day, waiting); }
int both(int day, int waiting) { return crossing(day, 4) - crossing(day + 1, waiting); }
int gate(void) { return toll(2); }
static inline int couple(int day) { return crossing(day, 2) + 1; }
static inline int boarding(int pier, int people) { return FIXED(people) ? gangway(pier) : rope_ladder(pier, people); }
int school(int day) { return crossing(day, 3) ^ crossing(day + 7, 6); }
int wedding(int day, int guests) { return couple(day) * couple(day + 1) + crossing(day + 2, guests); }
int notice(int pier) { return pin_up(gangway, pier) + boarding(pier, 5); }
static inline int stroll(int day) { return crossing(day, 1) + 2; }
int spring(int day) { return stroll(day); }
int summer(int day, int guests) { return stroll(day) - crossing(day, 5) - crossing(day, guests); }
int tide(int day, int people) { return people == 6 ? crossing(day, people) + crossing(day + 1, 2) : steam_boat(day, people, 0); }
/* the stones that a boat takes in against its bales: a table for a few, the weigher for the rest */
static inline int ballast(int boat, int bales)
{
	int stones = boat & 3;
	if (FIXED(bales)) stones += bales > 2 ? 14 - bales : 12; else stones -= ask_weigher(boat, bales);
	return stones;
}
int barge(int boat) { return ballast(boat, 3) * 5; }
int market(int boat, int bales) { return ballast(boat, 2) | ballast(boat + 1, bales); }
static inline void adrift(int day, int people)
{
	if (FIXED(people)) { row_home(day, people); return; }
	for (;;) bell++;
	send_pilot(day, people);
}
void storm(int day) { adrift(day, 3); adrift(day + 1, 5); }
