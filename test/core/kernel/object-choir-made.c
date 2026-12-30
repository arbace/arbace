// Fixture of c2r's objects: functions that give back a new block, and callers beside them that ask for its bytes. They are reckoned from the
// function's parameter where the only null pointer is the block's own, tested there and given back, also where the function isn't static and
// where the size was first kept in a local. A null pointer that a condition on the parameter gives leaves the size unknown to gcc and to
// c2r, though the caller tests for it (`lost`), but not in a function that is always inlined. Of one that never is, nothing is known. Where
// the local is changed after that, c2r knows nothing (`lost`), so no number is printed there. SPEC: doc/core/SPEC.md §15.83.
// Arbace's own, EPL-1.0.
/* c2r-flags: -O2 -fstrict-flex-arrays=3 */
/* c2r-gcc-object */
/* c2r-rows: lost choir_sung guests_sung */
/* c2r-mutant: run-null-late */
/* c2r-mutant: run-gone-global */
/* c2r-mutant: run-size-kept */

#define ALL(p) ((long)__builtin_dynamic_object_size(p, 0))
#define PART(p) ((long)__builtin_dynamic_object_size(p, 1))

struct choir { long hall; int voice[]; };
struct band { int drums; short horn[]; };
struct organ { int stops; long pipe[]; };

void *seats(unsigned long bytes) __attribute__((__alloc_size__(1), __malloc__));
void told(const char *what, long all, long part);
void covers(const char *what, unsigned long all, unsigned long part, unsigned long there);

/* a null pointer for too many: inlined, but the size stays unknown */
struct choir *choir_made(unsigned int singers)
{
	if (singers > 40)
		return 0;
	return seats(sizeof(struct choir) + singers * sizeof(int));
}

/* a null pointer only where there is no block */
struct organ *organ_made(unsigned char pipes)
{
	struct organ *o = seats(sizeof(struct organ) + pipes * sizeof(long));

	if (!o)
		return 0;
	return o;
}

/* the size is kept in a local */
struct band *band_made(unsigned int horns)
{
	struct band *b;
	unsigned long bytes = sizeof(*b) + horns * sizeof(b->horn[0]);

	b = seats(bytes);
	return b;
}

/* and here changed after that */
struct band *guests_made(unsigned int horns, unsigned int drummers)
{
	struct band *b;
	unsigned long bytes = sizeof(*b) + horns * sizeof(b->horn[0]);

	bytes += drummers;
	b = seats(bytes);
	return b;
}

/* always inlined, with a null pointer for too many */
static inline __attribute__((__always_inline__)) struct choir *children_made(unsigned int singers)
{
	if (singers > 30)
		return 0;
	return seats(sizeof(struct choir) + singers * sizeof(int));
}

/* never inlined */
__attribute__((__noinline__)) struct choir *choir_hired(unsigned int singers, unsigned int children)
{
	if (children > singers)
		return 0;
	return seats(sizeof(struct choir) + (singers * 2 + children) * sizeof(int));
}

void choir_sung(unsigned int singers, unsigned int first)
{
	struct choir *c = choir_made(singers);

	if (!c) {
		told("no choir", 0, 0);
		return;
	}
	told("choir", ALL(c), PART(c));
	told("voices from", ALL(&c->voice[first]), PART(&c->voice[first]));
}

void organ_played(unsigned char pipes, unsigned int first)
{
	struct organ *o = organ_made(pipes);

	if (!o)
		return;
	told("organ", ALL(o), PART(o));
	told("pipes", ALL(o->pipe), PART(o->pipe));
	told("pipes from", ALL(&o->pipe[first]), PART(&o->pipe[first]));
}

void band_played(unsigned int horns, unsigned int first)
{
	struct band *b = band_made(horns);

	if (!b)
		return;
	told("band", ALL(b), PART(b));
	told("horns from", ALL(&b->horn[first]), PART(&b->horn[first]));
}

void guests_sung(unsigned int horns, unsigned int drummers)
{
	struct band *b = guests_made(horns, drummers);

	if (!b)
		return;
	covers("guests", ALL(b), PART(b), sizeof(*b) + horns * sizeof(short) + drummers);
}

void children_sung(unsigned int singers)
{
	struct choir *c = children_made(singers);

	if (!c)
		return;
	told("children", ALL(c), PART(c));
	told("children's voices", ALL(c->voice), PART(c->voice));
}

void hired_sung(unsigned int singers, unsigned int children)
{
	struct choir *c = choir_hired(singers, children);

	if (!c)
		return;
	told("hired", ALL(c), PART(c));
	told("hired voices", ALL(c->voice), PART(c->voice));
}
