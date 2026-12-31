/* Keepers of a lighthouse who hand the oil on from one to the next and back again (doc/core/SPEC.md §15.55): each `keep` asks whether what stands behind the pointer lasts for five lamps, and is called again by the `hand` it calls. In `keep_same` the can goes round as it came, and whoever gives one from outside gives
   enough, `inn` in the midst of the round too: no turn brings another number, and all is printed. In `keep_less` it goes round a measure emptier each time, in `keep_other` the two cans change places: from some turn on, in `keep_other` at every other one, the text would come to the call of `dark`, which gcc, that knows no
   size there, never makes. Each is refused, and the reason names the round. In `keep_cup` a cup is taken out, or none, before the can is handed back: what is left c2r doesn't say, the text hands the unknown, which lasts for all, and that is printed. a64-handed-ring.o is gcc 15.2's object of this very text, its sums beside it. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-handed-ring.o */
/* c2r-lost: hand_cup */
/* c2r-refuses: lasts_less an assertion c2r cannot decide: the call of dark_less, which the Rust comes to by its own answer of __builtin_constant_p: that gcc accepted the unit says nothing of it; the calls come round by keep_less, hand_less, which hand on something else than they were handed */
/* c2r-refuses: lasts_other an assertion c2r cannot decide: the call of dark_other, which the Rust comes to by its own answer of __builtin_constant_p: that gcc accepted the unit says nothing of it; the calls come round by keep_other, hand_other, which hand on something else than they were handed */
/* c2r-printed: any_cup any_less any_other any_same hand_cup hand_less hand_other hand_same inn keep_cup keep_less keep_other keep_same lasts_cup lasts_same tower_cup tower_less tower_other tower_same */
/* c2r-mutant: text-ring */
/* c2r-mutant: text-rings */
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
typedef unsigned long size;
void dark_same(void) __attribute__((__error__("no oil for the last lamp")));
void dark_less(void) __attribute__((__error__("no oil for the last lamp")));
void dark_other(void) __attribute__((__error__("no oil for the last lamp")));
void dark_cup(void) __attribute__((__error__("no oil for the last lamp")));
extern int tide;
extern long barrel[4], jar[3], cup[1];
int look(void *, int);
void row(void *, size);
ALWAYS int lasts_same(size oil, size lamps) { if (oil / 4 > lamps) return 1; if (!KNOWN(lamps)) return 0; dark_same(); return 3; }
static int keep_same(long *oil, int nights);
static int hand_same(long *oil, int nights)
{
	int i, n = 0;
	for (i = 0; i < nights; i++) { n += look(oil, i); if (n > 7) row(oil, 1); if (n > 9) row(oil, 2); if (n > 11) row(oil, 3); if (n > 13) row(oil, 4); }
	if (n > 40) n += keep_same(oil, nights - 1);
	return n;
}
static int keep_same(long *oil, int nights)
{
	int i, n;
	if (KNOWN(tide)) return 2;
	n = lasts_same(__builtin_object_size(oil, 0), 5);
	for (i = 0; i < nights; i++) { n -= look(oil, i); if (n < 7) row(oil, 1); if (n < 9) row(oil, 2); if (n < 11) row(oil, 3); if (n < 13) row(oil, 4); }
	return n + hand_same(oil, nights) + hand_same(oil, n);
}
ALWAYS int lasts_less(size oil, size lamps) { if (oil / 4 > lamps) return 1; if (!KNOWN(lamps)) return 0; dark_less(); return 3; }
static int keep_less(long *oil, int nights);
static int hand_less(long *oil, int nights)
{
	int i, n = 0;
	for (i = 0; i < nights; i++) { n += look(oil, i); if (n > 7) row(oil, 1); if (n > 9) row(oil, 2); if (n > 11) row(oil, 3); if (n > 13) row(oil, 4); }
	if (n > 40) n += keep_less(oil + 1, nights - 1);
	return n;
}
static int keep_less(long *oil, int nights)
{
	int i, n;
	if (KNOWN(tide)) return 2;
	n = lasts_less(__builtin_object_size(oil, 0), 5);
	for (i = 0; i < nights; i++) { n -= look(oil, i); if (n < 7) row(oil, 1); if (n < 9) row(oil, 2); if (n < 11) row(oil, 3); if (n < 13) row(oil, 4); }
	return n + hand_less(oil, nights) + hand_less(oil, n);
}
ALWAYS int lasts_other(size oil, size lamps) { if (oil / 4 > lamps) return 1; if (!KNOWN(lamps)) return 0; dark_other(); return 3; }
static int keep_other(long *oil, long *can, int nights);
static int hand_other(long *oil, long *can, int nights)
{
	int i, n = 0;
	for (i = 0; i < nights; i++) { n += look(oil, i); if (n > 7) row(oil, 1); if (n > 9) row(oil, 2); if (n > 11) row(oil, 3); if (n > 13) row(oil, 4); }
	if (n > 40) n += keep_other(can, oil, nights - 1);
	return n;
}
static int keep_other(long *oil, long *can, int nights)
{
	int i, n;
	if (KNOWN(tide)) return 2;
	n = lasts_other(__builtin_object_size(oil, 0), 5);
	for (i = 0; i < nights; i++) { n -= look(oil, i); if (n < 7) row(oil, 1); if (n < 9) row(oil, 2); if (n < 11) row(oil, 3); if (n < 13) row(oil, 4); }
	return n + hand_other(oil, can, nights) + hand_other(oil, can, n);
}
ALWAYS int lasts_cup(size oil, size lamps) { if (oil / 4 > lamps) return 1; if (!KNOWN(lamps)) return 0; dark_cup(); return 3; }
static int keep_cup(long *oil, int nights);
static int hand_cup(long *oil, int nights)
{
	int i, n = 0;
	for (i = 0; i < nights; i++) { n += look(oil, i); if (n > 7) row(oil, 1); if (n > 9) row(oil, 2); if (n > 11) row(oil, 3); if (n > 13) row(oil, 4); }
	if (n & 1) oil++;
	if (n > 40) n += keep_cup(oil, nights - 1);
	return n;
}
static int keep_cup(long *oil, int nights)
{
	int i, n;
	if (KNOWN(tide)) return 2;
	n = lasts_cup(__builtin_object_size(oil, 0), 5);
	for (i = 0; i < nights; i++) { n -= look(oil, i); if (n < 7) row(oil, 1); if (n < 9) row(oil, 2); if (n < 11) row(oil, 3); if (n < 13) row(oil, 4); }
	return n + hand_cup(oil, nights) + hand_cup(oil, n);
}
int any_same(long *oil, int nights) { return keep_same(oil, nights); }
int tower_same(int nights) { int knots = 6; if (KNOWN(knots)) return knots; return keep_same(barrel, nights); }
int any_less(long *oil, int nights) { return keep_less(oil, nights); }
int tower_less(int nights) { int knots = 6; if (KNOWN(knots)) return knots; return keep_less(barrel, nights); }
int any_other(long *oil, long *can, int nights) { return keep_other(oil, can, nights); }
int tower_other(int nights) { int knots = 6; if (KNOWN(knots)) return knots; return keep_other(barrel, cup, nights); }
int any_cup(long *oil, int nights) { return keep_cup(oil, nights); }
int tower_cup(int nights) { int knots = 6; if (KNOWN(knots)) return knots; return keep_cup(barrel, nights); }
int inn(int nights) { int knots = 7; if (KNOWN(knots)) return knots; return hand_same(jar, nights); }
