// Fixture of c2r's objects: a parcel's address fields, each written by functions that gcc folds in, one within the other: first the town, then a number in what
// is left. The room of a field, a member behind a pointer that a function elsewhere gave, is known where it is asked, though none of the functions between is
// always_inline: each hands on what it was handed. Of a pointer that was kept and moved on before, gcc has forgotten the member by then, and nothing is known.
// SPEC: doc/core/SPEC.md §15.83. Arbace's own.
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-rows: lost stepped_on told */
/* c2r-mutant: os-late-given */

#define PART(p) ((long)__builtin_dynamic_object_size(p, 1))

struct belt { int speed; };
struct parcel { long grams; char to[20]; char from[26]; char *slip; };

struct parcel *parcel_on(struct belt *b);
void rolled(struct belt *b, int by);
long town_written(char *field, const char *town, long room);
long number_written(char *field, long at, long room, unsigned number);
void room_told(const char *what, const char *from, long room);

/* the bytes of a field behind the first AT; -1 where nobody knows its end */
static inline __attribute__((__always_inline__)) long left_of(const char *const field, long at)
{
	long room = PART(field);

	return room < 0 ? room : room - at;
}

static inline long town_in(char *field, const char *town)
{
	return town_written(field, town, left_of(field, 0));
}

static inline long number_in(char *field, long at, unsigned number)
{
	return number_written(field, at, left_of(field, at), number);
}

/* the town and the number, and the belt moves on by the bytes of both */
static inline void addressed(struct belt *b, char *field, const char *town, unsigned number)
{
	long at = town_in(field, town);

	at += number_in(field, at, number);
	rolled(b, at);
}

/* the two fields on the parcel, and the slip of paper with it, whose size nobody has written down */
void parcel_written(struct belt *b, const char *to, unsigned number, const char *from)
{
	struct parcel *p = parcel_on(b);

	addressed(b, p->to, to, number);
	if (p->grams > 500)
		addressed(b, p->from, from, p->grams);
	addressed(b, p->slip, to, b->speed);
}

/* kept and moved on by one, then handed through two functions */
static inline void told_below(const char *what, const char *from)
{
	rolled((void *)0, *what);
	room_told(what, from, PART(from));
}

static inline void told(const char *what, const char *from)
{
	rolled((void *)0, 1);
	if (from)
		told_below(what, from);
}

void stepped_on(struct belt *b)
{
	const char *from = parcel_on(b)->from;

	from++;
	rolled(b, *from);
	told("from, one on", from);
}
