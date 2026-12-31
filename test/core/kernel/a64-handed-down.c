/* A can of oil handed down the six floors of a lighthouse as it came (doc/core/SPEC.md §15.55): a call that hands on all that the question hangs on is no step further from it, so whoever gives the can at the top is asked too, and gives enough for five lamps. a64-handed-down.o is gcc 15.2's object of this very
   text, its sums beside it. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-handed-down.o */
/* c2r-mutant: text-deep */
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
typedef unsigned long size;
void dark(void) __attribute__((__error__("no oil for the last lamp")));
extern int tide;
extern long barrel[4], jar[3];
int look(void *, int);
void row(void *, size);
ALWAYS int lasts(size oil, size lamps) { if (oil / 4 > lamps) return 1; if (!KNOWN(lamps)) return 0; dark(); return 3; }
static int floor_0(long *oil, int nights)
{
	int i, n;
	if (KNOWN(tide)) return 2;
	n = lasts(__builtin_object_size(oil, 0), 5);
	for (i = 0; i < nights; i++) { n += look(oil, i + 0); if (n > 7) row(oil, 1); if (n > 9) row(oil, 2); if (n > 11) row(oil, 3); if (n > 13) row(oil, 4); }
	return n;
}
static int floor_1(long *oil, int nights)
{
	int i, n = 0;
	for (i = 0; i < nights; i++) { n += look(oil, i + 1); if (n > 7) row(oil, 1); if (n > 9) row(oil, 2); if (n > 11) row(oil, 3); if (n > 13) row(oil, 4); }
	return n + floor_0(oil, nights) + floor_0(oil, n);
}
static int floor_2(long *oil, int nights)
{
	int i, n = 0;
	for (i = 0; i < nights; i++) { n += look(oil, i + 2); if (n > 7) row(oil, 1); if (n > 9) row(oil, 2); if (n > 11) row(oil, 3); if (n > 13) row(oil, 4); }
	return n + floor_1(oil, nights) + floor_1(oil, n);
}
static int floor_3(long *oil, int nights)
{
	int i, n = 0;
	for (i = 0; i < nights; i++) { n += look(oil, i + 3); if (n > 7) row(oil, 1); if (n > 9) row(oil, 2); if (n > 11) row(oil, 3); if (n > 13) row(oil, 4); }
	return n + floor_2(oil, nights) + floor_2(oil, n);
}
static int floor_4(long *oil, int nights)
{
	int i, n = 0;
	for (i = 0; i < nights; i++) { n += look(oil, i + 4); if (n > 7) row(oil, 1); if (n > 9) row(oil, 2); if (n > 11) row(oil, 3); if (n > 13) row(oil, 4); }
	return n + floor_3(oil, nights) + floor_3(oil, n);
}
static int floor_5(long *oil, int nights)
{
	int i, n = 0;
	for (i = 0; i < nights; i++) { n += look(oil, i + 5); if (n > 7) row(oil, 1); if (n > 9) row(oil, 2); if (n > 11) row(oil, 3); if (n > 13) row(oil, 4); }
	return n + floor_4(oil, nights) + floor_4(oil, n);
}
static int floor_6(long *oil, int nights)
{
	int i, n = 0;
	for (i = 0; i < nights; i++) { n += look(oil, i + 6); if (n > 7) row(oil, 1); if (n > 9) row(oil, 2); if (n > 11) row(oil, 3); if (n > 13) row(oil, 4); }
	return n + floor_5(oil, nights) + floor_5(oil, n);
}
int any(long *oil, int nights) { return floor_6(oil, nights); }
int tower(int nights) { int knots = 6; if (KNOWN(knots)) return knots; return floor_6(barrel, nights); }
int hut(int nights) { int knots = 7; if (KNOWN(knots)) return knots; return floor_3(jar, nights); }
