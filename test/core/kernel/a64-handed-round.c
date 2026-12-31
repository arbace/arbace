/* Four more rounds of a64-handed-ring.c's keepers (doc/core/SPEC.md §15.55), in which no call says where it stands that it hands on something else than it was handed. In `alias`, `pointer` and `back` the can of oil goes round as it came, but there is a lamp more to light the next time: added through a second name of the count, by whoever is
   given its address, and between the call and a `goto` back to it. In `recursion` the keeper calls itself, with a local of its own that is the can less a measure. From some turn on the text would come to the call of `dark`, which gcc, that knows no size there, never makes: each is refused, and the reason names the round. In `same` a `goto` goes
   back too, and can and count stay as they came: that is printed. a64-handed-round.o is gcc 15.2's object of this very text, its sums beside it. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-handed-round.o */
/* c2r-refuses: keep_alias an assertion c2r cannot decide: the call of dark_alias under a condition that asks __builtin_constant_p, where gcc inlines lasts_alias; the calls come round by keep_alias, hand_alias, which hand on something else than they were handed */
/* c2r-refuses: keep_pointer an assertion c2r cannot decide: the call of dark_pointer under a condition that asks __builtin_constant_p, where gcc inlines lasts_pointer; the calls come round by keep_pointer, hand_pointer, which hand on something else than they were handed */
/* c2r-refuses: keep_back an assertion c2r cannot decide: the call of dark_back under a condition that asks __builtin_constant_p, where gcc inlines lasts_back; the calls come round by keep_back, hand_back, which hand on something else than they were handed */
/* c2r-refuses: keep_recursion an assertion c2r cannot decide: the call of dark_recursion under a condition that asks __builtin_constant_p, where gcc inlines lasts_recursion; the calls come round by keep_recursion, which hand on something else than they were handed */
/* c2r-printed: any_alias any_back any_pointer any_recursion any_same hand_alias hand_back hand_pointer hand_same keep_same lasts_alias lasts_back lasts_pointer lasts_recursion lasts_same tower_alias tower_back tower_pointer tower_recursion tower_same */
/* c2r-accepted: lasts_same dark_same left keep_same - */
/* c2r-mutant: text-ring */
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
typedef unsigned long size;
extern int tide;
extern long barrel[4];
int look(void *, int);
void row(void *, size);
void more(unsigned *);
#define ROW { n += look(oil, i); if (n > 7) row(oil, 1); if (n > 9) row(oil, 2); if (n > 11) row(oil, 3); if (n > 13) row(oil, 4); }
#define LASTS(way) \
void dark_##way(void) __attribute__((__error__("no oil for the last lamp"))); \
ALWAYS int lasts_##way(size oil, unsigned lamps, size crew) { if (oil / 4 > lamps) return 1; if (!KNOWN(crew)) return 0; dark_##way(); return 3; }
#define ENDS(way) \
int any_##way(long *oil, int nights) { return keep_##way(oil, 3, nights); } \
int tower_##way(int nights) { int knots = 6; if (KNOWN(knots)) return knots; return keep_##way(barrel, 5, nights); }
#define ROUND(way, ON) \
LASTS(way) \
static int keep_##way(long *oil, unsigned lamps, int nights); \
static int hand_##way(long *oil, unsigned lamps, int nights) \
{ \
	int i, n = 0; \
	for (i = 0; i < nights; i++) ROW \
	ON \
	return n; \
} \
static int keep_##way(long *oil, unsigned lamps, int nights) \
{ \
	int i, n; \
	if (KNOWN(tide)) return 2; \
	n = lasts_##way(__builtin_object_size(oil, 0), lamps, 5); \
	for (i = 0; i < nights; i++) ROW \
	return n + hand_##way(oil, lamps, nights) + hand_##way(oil, lamps, n); \
} \
ENDS(way)
ROUND(alias, unsigned *all = &lamps; *all = *all + 1; if (n > 40) n += keep_alias(oil, lamps, nights - 1);)
ROUND(pointer, more(&lamps); if (n > 40) n += keep_pointer(oil, lamps, nights - 1);)
ROUND(back, again: if (n > 40) n += keep_back(oil, lamps, nights - 1); lamps++; if (n & 1) goto again;)
ROUND(same, again: if (n > 40) n += keep_same(oil, lamps, nights - 1); nights--; if (n & 1) goto again;)
LASTS(recursion)
static int keep_recursion(long *oil, unsigned lamps, int nights)
{
	int i, n;
	long *rest = oil + 1;
	if (KNOWN(tide)) return 2;
	n = lasts_recursion(__builtin_object_size(oil, 0), lamps, 5);
	for (i = 0; i < nights; i++) ROW
	if (n > 40) n += keep_recursion(rest, lamps, nights - 1);
	return n;
}
ENDS(recursion)
