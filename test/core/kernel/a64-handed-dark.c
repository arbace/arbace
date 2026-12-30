/* A call that gcc never makes and the text does (doc/core/SPEC.md §15.55). `buoy` knows its number, says so to gcc and is back at once: what stands behind is gone from gcc's program, `moor` with it. The text answers 0 there and goes on, and hands `moor`, which has a body of its own and takes the size as a parameter more, the 8 bytes
   of a ring, two spans of four where a chain of five links wants more. In `moor` gcc knows no size, so to its program the assertion is false at every call and c2r would count it as read by itself, with no word of it anywhere: the text would stand before the trap. `weighs` is refused by name. `pier` is the same with 32 bytes behind it, which are enough: `fits` stays printed.
   The task is this file's own: a chain that needs a span of ground for each link and one to spare, a keel that needs eight bytes of quay beyond its length. a64-handed-dark.o is gcc 15.2's object of this very text, its sums beside it. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-handed-dark.o */
/* c2r-refuses: weighs an assertion c2r cannot decide: the call of drags, which the Rust comes to by its own answer of __builtin_constant_p: that gcc accepted the unit says nothing of it */
/* c2r-printed: berth berth_any buoy fits moor moor_any pier */
/* c2r-mutant: text-own */
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
typedef unsigned long size;
void drags(void) __attribute__((__error__("the chain is longer than the ground")));
void grinds(void) __attribute__((__error__("the keel is longer than the quay")));
extern long ring[1], quay[4];
int tide(void *, int);
void chain(void *, size);
/* whether the anchor holds */
ALWAYS int weighs(size ground, size links)
{
	if (ground / 4 > links) return 1;
	if (!KNOWN(links)) return 0;
	drags();
	return 3;
}
/* the fenders to hang out */
ALWAYS int fits(size quay_bytes, size keel) { int fenders = keel > 12 ? 4 : 2; if (KNOWN(keel)) { if (keel + 8 > quay_bytes) grinds(); } else fenders = 6; return fenders; }
/* long enough that gcc keeps a body of each */
static int moor(void *at, int turns)
{
	int i, n = weighs(__builtin_object_size(at, 0), 5);
	for (i = 0; i < turns; i++) { n -= tide(at, i); if (n < 7) chain(at, 11); if (n < 5) chain(at, 12); if (n < 3) chain(at, 13); if (n < 1) chain(at, 14); }
	chain(at, n);
	return n;
}
static int berth(void *at, int turns)
{
	int i, n = fits(__builtin_object_size(at, 0), 20);
	for (i = 0; i < turns; i++) { n += tide(at, i); if (n > 7) chain(at, 1); if (n > 9) chain(at, 2); if (n > 11) chain(at, 3); if (n > 13) chain(at, 4); }
	chain(at, n + 1);
	return n;
}
int moor_any(void *at, int turns) { return moor(at, turns); }
int berth_any(void *at, int turns) { return berth(at, turns); }
int buoy(int turns) { int knots = 6; if (KNOWN(knots)) return knots; return moor(ring, turns); }
int pier(int turns) { int knots = 9; if (KNOWN(knots)) return knots; return berth(quay, turns); }
