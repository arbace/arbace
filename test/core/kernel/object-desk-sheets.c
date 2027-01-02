// Fixture of c2r's objects: a choir's loft. The desks stand in an array with its count (`counted_by`), each with a sheet of music in it; an inline function
// gives the address of one, and its sheet is handed to another, which folds it into a bag and asks what lies from the sheet on: what the count leaves of the
// array, as with gcc. A function that steps the pointer back itself, or hands it to one that does, is told nothing (`lost`). SPEC: doc/core/SPEC.md §15.83. Arbace's own.
/* c2r-flags: -O2 -fstrict-flex-arrays=3 */
/* c2r-gcc-object */
/* c2r-rows: lost one_before */
/* c2r-mutant: run-gone-counted-on */
/* c2r-mutant: run-counted-ahead */

#define ALL(p) ((long)__builtin_dynamic_object_size(p, 0))

struct sheet { short bars; unsigned char notes[30]; };
struct desk { int singers; int lamp; struct sheet sheet; long scratches; };
struct loft { const char *name; int dark; int desks; struct desk desk[] __attribute__((counted_by(desks))); };

void looked(const char *what, const void *from, long room);
void covers(const char *what, unsigned long all, unsigned long there);
void lit(int desk);

/* the desk of a number; in a dark loft its lamp first */
static inline struct desk *desk_at(struct loft *l, int number)
{
	if (l->dark)
		lit(number);
	return &l->desk[number];
}

/* what is left of the bag's room with the sheet's bars in it, two bytes each; below 0 it doesn't go in */
static inline __attribute__((__always_inline__)) long folded(const struct sheet *const s, long room)
{
	looked("into the bag", s, ALL(s));
	return room - 2 * s->bars;
}

/* a desk nobody sings at keeps its sheet, and the bag its room */
static inline long taken(const struct sheet *s, int singers, long room)
{
	return singers ? folded(s, room) : room;
}

/* from which desk on the sheets stay behind, when those from the desk FROM on go into a bag of ROOM bytes */
int bag_filled(struct loft *l, int from, long room)
{
	int number;

	for (number = from; number < l->desks; number++) {
		struct desk *d = desk_at(l, number);

		room = taken(&d->sheet, d->singers, room);
		if (room < 0)
			break;
	}
	return number;
}

/* the conductor's sheet alone, whether or not there is a desk */
long front_sheet(struct loft *l, long room)
{
	struct desk *d = desk_at(l, 0);

	return folded(&d->sheet, room);
}

/* asked where it stands: any desk, one behind the last too */
void desk_asked(struct loft *l, int number)
{
	struct desk *d = desk_at(l, number);

	looked("a desk", d, ALL(d));
	looked("its sheet", &d->sheet, ALL(&d->sheet));
}

/* the last desk is carried out once this one is known */
void desk_left(struct loft *l, int number)
{
	struct desk *d = desk_at(l, number);

	l->desks--;
	looked("known before", d, ALL(d));
	d = desk_at(l, number);
	looked("known after", d, ALL(d));
}

/* a function that goes back from a desk to the one in front */
static inline __attribute__((__always_inline__)) void one_before(const struct desk *d, unsigned long there)
{
	const struct desk *before = d - 1;

	covers("the one before", ALL(before), there);
}

static inline __attribute__((__always_inline__)) void handed_on(const struct desk *d, unsigned long there)
{
	one_before(d, there);
}

void desk_before(struct loft *l, int number)
{
	handed_on(desk_at(l, number), (l->desks - number + 1) * sizeof(struct desk));
}
