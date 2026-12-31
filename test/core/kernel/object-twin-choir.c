// Fixture of c2r's objects (doc/core/SPEC.md §15.83): a function that isn't static, whose calls gcc sends to another of the same body that the unit leaves to another unit, C99's `inline`
// alone (`choir_lent`). choir_made stands in the object and no call names it, as if each had been inlined; but the block's bytes are known to no caller, for the call goes to
// the other unit's choir_lent. See object-twin-away.c. Arbace's own, EPL-1.0.
/* c2r-flags: -Os -fstrict-flex-arrays=3 */
/* c2r-gcc-object */
/* c2r-mutant: ck-away */

#define ALL(p) ((long)__builtin_dynamic_object_size(p, 0))
#define PART(p) ((long)__builtin_dynamic_object_size(p, 1))
struct choir { long hall; int voice[]; };
void *seats(unsigned long bytes) __attribute__((__alloc_size__(1), __malloc__));
unsigned int tuned(unsigned int n);
void told(const char *what, long all, long part);

inline struct choir *choir_lent(unsigned int singers)
{
	struct choir *c = seats(sizeof(struct choir) + singers * sizeof(int));

	if (!c)
		return 0;
	c->hall = singers * 3 + tuned(singers);
	if (tuned(c->hall) > 4)
		c->hall += tuned(singers + 1) * 7;
	return c;
}

struct choir *choir_made(unsigned int singers)
{
	struct choir *c = seats(sizeof(struct choir) + singers * sizeof(int));

	if (!c)
		return 0;
	c->hall = singers * 3 + tuned(singers);
	if (tuned(c->hall) > 4)
		c->hall += tuned(singers + 1) * 7;
	return c;
}

void sung_made(unsigned int singers)
{
	struct choir *c = choir_made(singers);

	if (!c)
		return;
	told("made", ALL(c), PART(c->voice));
}

void sung_twice_made(unsigned int singers)
{
	struct choir *c = choir_made(singers);

	if (!c)
		return;
	told("made twice", ALL(c), PART(c->voice));
}

void sung_lent(unsigned int singers)
{
	struct choir *c = choir_lent(singers);

	if (!c)
		return;
	told("lent", ALL(c), PART(c->voice));
}
