/* Twenty calls that hand a quay with room enough and one that hands a ring with too little (doc/core/SPEC.md §15.55): what is found of the first says nothing of the last, and `weighs` stays refused.
   a64-handed-alike.o is gcc 15.2's object of this very text, its sums beside it. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-handed-alike.o */
/* c2r-refuses: weighs an assertion c2r cannot decide: the call of drags, which the Rust comes to by its own answer of __builtin_constant_p: that gcc accepted the unit says nothing of it */
/* c2r-printed: buoy moor moor_any pier_10 pier_11 pier_12 pier_13 pier_14 pier_15 pier_16 pier_17 pier_18 pier_19 pier_20 pier_21 pier_22 pier_23 pier_24 pier_25 pier_26 pier_27 pier_28 pier_29 */
/* c2r-mutant: text-key */
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
typedef unsigned long size;
void drags(void) __attribute__((__error__("the chain is longer than the ground")));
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
/* a body of its own in the Rust; gcc takes it into `moor_any`, the one call that is left when the others have folded */
static int moor(void *at, int turns)
{
	int i, n = weighs(__builtin_object_size(at, 0), 5);
	for (i = 0; i < turns; i++) { n -= tide(at, i); if (n < 7) chain(at, 11); if (n < 5) chain(at, 12); if (n < 3) chain(at, 13); if (n < 1) chain(at, 14); }
	chain(at, n);
	return n;
}
int moor_any(void *at, int turns) { return moor(at, turns); }
#define ONE(n) int pier_##n(int turns) { int knots = 6; if (KNOWN(knots)) return knots; return moor(quay, turns); }
#define TEN(n) ONE(n##0) ONE(n##1) ONE(n##2) ONE(n##3) ONE(n##4) ONE(n##5) ONE(n##6) ONE(n##7) ONE(n##8) ONE(n##9)
TEN(1) TEN(2)
int buoy(int turns) { int knots = 6; if (KNOWN(knots)) return knots; return moor(ring, turns); }
