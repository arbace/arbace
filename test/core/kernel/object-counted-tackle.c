// Fixture of c2r's objects: an angler's tackle, in arrays that each have their count (`counted_by`). What a count leaves of its array is
// known where a pointer in memory leads to the structure, one step deep or two, and is reckoned anew once the count or the pointer has
// changed. It is known of a pointer that was moved on, kept and asked later. Of a kept pointer that a later step takes back, here or in an
// inline function, c2r knows nothing (`lost`), so no number is printed there. SPEC: doc/core/SPEC.md §15.83. Arbace's own, EPL-1.0.
/* c2r-flags: -O2 -fstrict-flex-arrays=3 */
/* c2r-gcc-object */
/* c2r-rows: lost knot_missed fly_before */
/* c2r-rows: wide days_leafed fly_before lure_tied */
/* c2r-mutant: os-counted-far */
/* c2r-mutant: run-counted-on */
/* c2r-mutant: run-counted-back */
/* c2r-mutant: run-counted-led */

#define ALL(p) ((long)__builtin_dynamic_object_size(p, 0))
#define PART(p) ((long)__builtin_dynamic_object_size(p, 1))

struct tin { unsigned char flies; char fly[] __attribute__((counted_by(flies))); };
struct spool { int knots; int knot[] __attribute__((counted_by(knots))); };
struct diary { int days; long grams[] __attribute__((counted_by(days))); };
struct bag { struct tin *tin; struct spool *spool; struct diary *diary; };
struct angler { int age; struct bag *bag; };
struct lure { short size; char colour[6]; };

void told(const char *what, long all, long part);
void part_covers(const char *what, unsigned long part, unsigned long there);
void covers(const char *what, unsigned long all, unsigned long part, unsigned long there);

/* one pointer in memory */
void bag_opened(struct bag *b, unsigned int i)
{
	told("flies", ALL(b->tin->fly), PART(b->tin->fly));
	told("flies from", ALL(&b->tin->fly[i]), PART(&b->tin->fly[i]));
	told("knots", ALL(b->spool->knot), PART(b->spool->knot));
	told("knots from", ALL(&b->spool->knot[i]), PART(&b->spool->knot[i]));
	told("days", ALL(b->diary->grams), PART(b->diary->grams));
	told("days from", ALL(&b->diary->grams[i]), PART(&b->diary->grams[i]));
}

/* two of them */
void angler_asked(struct angler *a, unsigned int i)
{
	told("the angler's flies", ALL(a->bag->tin->fly), PART(a->bag->tin->fly));
	told("the angler's days", ALL(&a->bag->diary->grams[i]), PART(&a->bag->diary->grams[i]));
}

/* the count is changed between two questions */
void fish_caught(struct bag *b, long grams)
{
	told("before the catch", ALL(b->diary->grams), PART(b->diary->grams));
	b->diary->days++;
	b->diary->grams[b->diary->days - 1] = grams;
	told("after the catch", ALL(b->diary->grams), PART(b->diary->grams));
	b->tin->flies -= 2;
	told("two flies lost", ALL(b->tin->fly), PART(b->tin->fly));
}

/* another spool is put in */
void spool_changed(struct bag *b, struct spool *fresh)
{
	told("old spool", ALL(b->spool->knot), PART(b->spool->knot));
	b->spool = fresh;
	told("new spool", ALL(b->spool->knot), PART(b->spool->knot));
}

/* kept at the array's start and moved on by one */
void days_leafed(struct bag *b)
{
	long *day = b->diary->grams;

	day++;
	told("second day", ALL(day), PART(day));
}

/* moved on, kept, asked later */
void flies_kept(struct tin *t, unsigned int i)
{
	char *fly = t->fly + i;

	told("kept fly", ALL(fly), PART(fly));
}

void knots_kept(struct spool *s, unsigned int i)
{
	int *knot = s->knot + i;

	told("kept knot", ALL(knot), PART(knot));
}

void grams_kept(struct diary *d)
{
	long *next = &d->grams[1];

	told("kept day", ALL(next), PART(next));
}

/* kept as another structure, of which a member is asked */
void lure_kept(struct tin *t, unsigned int i)
{
	struct lure *l = (struct lure *)(t->fly + i);

	told("lure's colour", ALL(l->colour), PART(l->colour));
}

/* the same behind a pointer in memory, some way into the member (type 1 alone): the count may end first, so `wide` */
void lure_tied(struct bag *b, unsigned int i, unsigned int tied, unsigned long there)
{
	struct lure *l = (struct lure *)(b->tin->fly + i);

	part_covers("colour untied", PART(l->colour + tied), there);
}

/* a kept pointer goes back by a running number */
void knot_missed(struct spool *s, unsigned int i, unsigned int back)
{
	int *knot = &s->knot[i];

	knot = &knot[-(long)back];
	covers("missed knot", ALL(knot), PART(knot), (s->knots - (long)i + back) * sizeof(int));
}

/* and one that was moved goes back in an inline function */
static inline __attribute__((__always_inline__)) void fly_before(char *fly, unsigned long there)
{
	char *last = &fly[-1];

	covers("dropped fly", ALL(last), PART(last), there + 1);
}

void fly_dropped(struct tin *t, unsigned int i)
{
	fly_before(t->fly + i, t->flies - (unsigned long)i);
}
