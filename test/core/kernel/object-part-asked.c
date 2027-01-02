// Fixture of c2r's objects: by which way a pointer comes to the question of its size. A call written in the question gets no answer but
// of a function declared to have no effect, what it gave to a variable does; a step by a number that an always_inline function is handed is a number's, by a variable the running program's;
// the static question has none at an index of the running program's. SPEC: doc/core/SPEC.md §15.83. Arbace's own.
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-rows: wide cake_asked layer_named spread_by_two */
/* c2r-mutant: os-asked-call */
/* c2r-mutant: run-told */
/* c2r-mutant: os-static-row */

#define PART(p) ((long)__builtin_dynamic_object_size(p, 1))

struct cake { int guests; char icing[12]; struct { short high; char name[10]; int cut; } layer[3]; long price; };

void *baked(unsigned long bytes) __attribute__((__alloc_size__(1), __malloc__));
void mixed(struct cake *c);
void sliced(const char *what, int sure, long left);

static char *icing_of(struct cake *c)
{
	return c->icing;
}

/* the call in the question, which is unknown, and before it */
void icing_asked(void)
{
	struct cake c;
	char *top;

	mixed(&c);
	sliced("in the question", 1, PART(icing_of(&c)));
	top = icing_of(&c);
	sliced("in a variable", 1, PART(top));
}

/* the call in the question of a function that is declared to have no effect: known, with all that stands behind it, for of a call's result nobody knows a part */
extern struct cake shop[3];

static __attribute__((__pure__)) struct cake *cake_of(int which)
{
	return &shop[which];
}

void cake_asked(int which)
{
	sliced("a cake in the question", 1, PART(cake_of(which)));
}

/* some way in, then back: each its own caller */
static inline __attribute__((__always_inline__)) void spread_by_two(char *top, int in, int back)
{
	sliced("two in", 0, PART(top + in));
	top += in;
	top -= back;
	sliced("two in, back", 0, PART(top));
}

static inline __attribute__((__always_inline__)) void spread(char *top, int in, int back)
{
	sliced("some in", 0, PART(top + in));
	top += in;
	top -= back;
	sliced("some in, back", 0, PART(top));
}

/* the way in a number */
void icing_two_in(unsigned long bytes, int back)
{
	struct cake *c = baked(bytes);

	spread_by_two(c->icing, 2, back);
}

/* the way in the running program's */
void icing_some_in(unsigned long bytes, int in, int back)
{
	struct cake *c = baked(bytes);

	spread(c->icing, in, back);
}

/* the static question */
void layer_named(int which)
{
	struct cake *c = baked(sizeof(*c));

	sliced("which name", 1, (long)__builtin_object_size(&c->layer[which].name[0], 1));
	sliced("second name", 1, (long)__builtin_object_size(&c->layer[1].name[0], 1));
}
