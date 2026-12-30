/* A size that nobody can say, and one that only a caller can (doc/core/SPEC.md §15.55). `board` and `reload` ask what stands behind a pointer that a function of the unit has just put into the ferry: c2r can't say what gcc 15.2 knows there, and its text hands `stows` the unknown, which has room for any number of crates. So the text, which comes
   there by its own answer about the tide, never comes to `sinks`: gcc's number is open there, the text's is not. `refit` has a body of its own and hands `stows` a size that it takes as a parameter more; each of its calls hands one with room enough, the last through two functions more. In `trim` gcc's body knows no size either, but the text
   is handed the 8 bytes of either boat there, and would come to `scrapes`: refused by name. `astern` could take a size as a parameter more too, but its one call can say none, so it takes none, and what it asks behind the hatch is the unknown in the text: nothing is open there. The task is this file's own: crates of 16 bytes stacked in a hold, boats of 8 laid side by side in a berth. Each helper says first what comes of it where there is room, and asks about its number only where there is none. a64-handed-lost.o is gcc's object of this very text, its sums beside it. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-handed-lost.o */
/* c2r-refuses: trim an assertion c2r cannot decide: the call of scrapes under a condition that asks __builtin_constant_p, where gcc inlines clears */
/* c2r-printed: astern board charter clears nearest refit refit_any refit_barge refit_raft refit_twice reload stows tow trim_any trim_near */
/* c2r-accepted: stows sinks left board reload - */
/* c2r-mutant: text-number */
/* c2r-mutant: text-own */
/* c2r-mutant: text-takes */
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
typedef unsigned long size;
void sinks(void) __attribute__((__error__("more crates than the hold has places")));
void scrapes(void) __attribute__((__error__("more boats than the berth is long")));
struct ferry { unsigned tide; void *hold; int crew; };
extern long skiff[1], dory[1];
int sound(void *, int);
void *hire(size) __attribute__((__alloc_size__(1)));
void haul(void *, size);
/* how many tiers of three the crates make */
ALWAYS int stows(size hold, size crates)
{
	size places = hold / 16;
	if (places >= crates) return (crates + 2) / 3;
	if (KNOWN(crates)) sinks();
	return 0;
}
/* on which side the last boat lies */
ALWAYS int clears(size boats, size berth)
{
	int side = 2;
	if (boats * 8 <= berth) side = boats & 1;
	else if (KNOWN(boats)) scrapes();
	return side;
}
static void charter(struct ferry *f, size n) { f->hold = hire(n); sound(f, 1); }
int board(struct ferry *f) { charter(f, 48); if (KNOWN(f->tide)) return f->crew; return sound(f->hold, stows(__builtin_object_size(f->hold, 0), 2)); }
int reload(struct ferry *f) { charter(f, f->crew); if (KNOWN(f->tide)) return 2; sound(f, 0); haul(f, stows(__builtin_object_size(f->hold, 0), 5)); return f->crew; }
/* behind the hatch, four bytes on, stands the crate towed last */
ALWAYS int astern(char *deck, int turns) { int n = stows(__builtin_object_size(deck + 4, 0), 1); return turns > n ? sound(deck + 4, turns) : n; }
int tow(struct ferry *f) { if (KNOWN(f->tide)) return 5; return astern(f->hold, f->crew); }
/* long enough that gcc keeps a body of it */
static int refit(void *deck, struct ferry *f)
{
	int i, n;
	if (KNOWN(f->tide)) return 3;
	n = stows(__builtin_object_size(deck, 0), 1);
	for (i = 0; i < f->crew; i++) { n += sound(deck, i); if (n > 7) haul(deck, 1); if (n > 9) haul(deck, 2); if (n > 11) haul(deck, 3); if (n > 13) haul(deck, 4); }
	haul(deck, 5); haul(deck, 6); haul(deck, 7); haul(deck, 8); haul(deck, 9);
	return n;
}
/* (noclone: else gcc inlines the front of it into `trim_near`, and finds what the text would) */
static __attribute__((__noclone__)) int trim(void *deck, struct ferry *f)
{
	int i, n;
	if (KNOWN(f->tide)) return 4;
	n = clears(3, __builtin_object_size(deck, 0));
	for (i = 0; i < f->crew; i++) { n -= sound(deck, i); if (n < 7) haul(deck, 11); if (n < 5) haul(deck, 12); if (n < 3) haul(deck, 13); if (n < 1) haul(deck, 14); }
	haul(deck, 15); haul(deck, 16); haul(deck, 17); haul(deck, 18); haul(deck, 19);
	return n;
}
static inline void *nearest(int n) { return n > 2 ? skiff : dory; }
static long barge[4], raft[3];
int refit_barge(struct ferry *f) { return refit(barge, f); }
int refit_any(void *deck, struct ferry *f) { return refit(deck, f); }
static int refit_twice(void *deck, struct ferry *f) { return refit(deck, f) + refit(deck, f); }
int refit_raft(struct ferry *f) { return refit_twice(raft, f); }
int trim_any(void *deck, struct ferry *f) { return trim(deck, f); }
int trim_near(struct ferry *f) { return trim(nearest(f->crew), f); }
