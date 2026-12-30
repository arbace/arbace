// Fixture of c2r's objects: a whole block's bytes after two steps of the running program's. Back in front of it and forward again gcc keeps
// the first step's nothing, and c2r has the bytes that are there; back twice by a loop c2r says the unknown. Either is no less than gcc's:
// a row `wide`. SPEC: doc/core/SPEC.md §15.83. Arbace's own, EPL-1.0.
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-rows: wide climbed held lowered */
/* c2r-mutant: run-forth */
/* c2r-mutant: run-came */

#define ALL(p) ((long)__builtin_dynamic_object_size(p, 0))

void *rope(unsigned long bytes) __attribute__((__alloc_size__(1), __malloc__));
void knotted(const char *where, int sure, long left);

/* forward again by a number of its own, for certain: it has no sign */
static void climbed(char *hand, unsigned up, int sure)
{
	hand += up;
	knotted("climbed", sure, ALL(hand));
}

void slid(unsigned long bytes, int down, unsigned up)
{
	char *hand = rope(bytes);

	hand -= down;
	climbed(hand, up, down == 0);
}

static inline __attribute__((__always_inline__)) long held(const char *hand)
{
	return ALL(hand);
}

/* two steps back, one a round */
void lowered(unsigned long bytes, const int *by, int start)
{
	char *hand = rope(bytes);

	hand += start;
	for (int i = 0; i < 2; i++)
		hand -= by[i];
	knotted("lowered", 0, held(hand));
}
