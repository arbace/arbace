/* What a text left to the C shim names in an arm that __builtin_constant_p opens (C2R_LEAVE=1, doc/core/SPEC.md §15.81). In a function that is only `inline`, whose caller's
   answer c2r does not hand on as it does an always_inline one's (moored), c2r answers 0, gcc 1 once it has inlined a constant, so the arm runs in gcc's object and each name in it needs its body, however far; one that keeps something (a static local, a static object) is the Rust's own
   or shared with it, never a second. An arm a real constant leaves out needs none. Judged against gcc's object of this file (object-shim-arms.main.c),
   the unit and its shim compiled at -O1 or more: at -O0 gcc inlines no `takings` and its known arms stay closed.
   Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: __builtin_frame_address */
/* c2r-mutant: shim-arm */
/* c2r-mutant-refused: names market, declared there alone */
#define FAR (__builtin_frame_address(1) == (void *)1)	/* what c2r has no form of; 0 always */
#define WIDE_ONLY (sizeof(void *) == 2)

/* a ferry: what a day's crossing brings in */
static int crossings = 3;	/* the arm's and the Rust's */
static const char *bank = "none";
/* keeps a count of its own: one object, whoever calls */
static __attribute__((__noinline__)) int stamp(int step) { static int number = 100; number += step; return number; }
static inline int crate(int kg) { crossings++; return kg * 2 + stamp(1); }
static inline int market(int day) { bank = "far"; return crate(day) + 1000; }
static inline int sunk(int day) { return stamp(day) - 7; }
static __attribute__((__noinline__)) int tide(int day) { return day / 3 + crossings; }

/* the market crosses on the second day of a week, one crate of 5 on the fourth; a day nobody knows goes by the tide */
static inline int takings(int day)
{
	int sum = WIDE_ONLY ? sunk(day) : 0;
	if (__builtin_constant_p(day)) {
		switch (day % 7) {
		case 2:
			sum += market(day);
			break;
		case 4:
			sum += crate(5);
		}
	} else {
		sum -= tide(day);
	}
	return sum * 3;
}
/* crates one after the other, each heavier; of a number nobody knows the ferry takes none */
static inline int loaded(int crates)
{
	if (__builtin_constant_p(crates)) {
		int sum = 0;
		for (int kg = crates; kg > 0; kg--)
			sum += crate(kg);
		return sum - crossings;
	}
	return crossings;
}
static inline __attribute__((__always_inline__)) int moored(int day) { return __builtin_constant_p(day) ? crate(day) + 5 : tide(day) - 5; }

int fixed(void) { int sum = takings(9); sum += loaded(3); return sum + moored(4) * 10000 + FAR; }
int any(int day) { int sum = takings(day); sum += loaded(day); return sum + moored(day) * 100 + FAR; }
/* the Rust's, of the same state */
int issue(int step) { crossings += 10; return stamp(step); }
int crossed(void) { return crossings; }
const char *last_bank(void) { return bank; }
