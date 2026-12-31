/* An object that wants an alignment of 64 by its type, is declared with 8 and lies 48 past a multiple of 64, stands at the end of a chain of pointers: a member of one structure points to the next, two and three times over, and nothing on the way says how the last one lies. The chain begins at a parameter, at a global and at the result of a call; at its end the object is read, written, added to, by a bit-field, a member of a structure inside, an array element, as a whole, and through a member's address that is handed on. After each the low bits of the address are asked: gcc gives 48, where a compiler that believes the type gives 0. The mirrors, of another type, lie as theirs asks: 0.
   An observatory: a society has domes, a dome a telescope, and that an eyepiece and a mirror. Judged with object-align-chain.main.c. Arbace's own, EPL-1.0. */
/* c2r-statics: hill_lens sea_lens */
/* c2r-text: (*(&raw mut (*(*(*(*s).oldest).inside).eye).focus as *mut c2r_rt::Unaligned<i64>)).0 = ( */
/* c2r-mutant: under-type */
/* c2r-mutant: under-through */
struct rim { int width; short screws, dents; };
struct lens { long focus; unsigned tint : 3, grade : 6, cracks : 9; struct rim rim; int marks[7]; } __attribute__((__aligned__(64)));
struct mirror { long curve; int silver, spots[4]; } __attribute__((__aligned__(64)));
struct telescope { int number; struct lens *eye; struct mirror *back; };
struct dome { short steps, windows; struct telescope *inside; };
struct society { struct dome *oldest; int members; };
#define WEDGED __attribute__((__aligned__(8), __section__(".cabinet")))
_Static_assert(sizeof(struct lens) == 64 && sizeof(struct mirror) == 64, "each fills its place");

static struct lens hill_lens WEDGED = { 1200, 1, 10, 0, { 30, 4, 0 }, { 1, 2, 3, 4, 5, 6, 7 } };
static struct lens sea_lens WEDGED = { 1500, 2, 20, 3, { 40, 6, 1 }, { 10, 20, 30, 40, 50, 60, 70 } };
/* a mould of plaster, and the mirrors: all where their types want them */
static struct lens mould;
static struct mirror hill_mirror = { 900, 5, { 1, 0, 2, 0 } }, sea_mirror = { 950, 6, { 0, 3, 0, 4 } };
static struct telescope hill_scope = { 1, &hill_lens, &hill_mirror }, sea_scope = { 2, &sea_lens, &sea_mirror };
struct dome hill = { 90, 2, &hill_scope }, sea = { 12, 5, &sea_scope };
struct society astronomers = { &hill, 31 }, *royal = &astronomers;
unsigned long past;

struct dome *dome_by_the_weather(int clouds) { return clouds > 4 ? &sea : &hill; }

/* two pointers, from a parameter */
long look(struct dome *d)
{
	long focus = d->inside->eye->focus;
	past = (unsigned long)d->inside->eye & 63;
	return focus;
}
/* three, from a parameter */
void grind(struct society *s, int by)
{
	s->oldest->inside->eye->focus -= by;
	s->oldest->inside->eye->focus += s->members;
	past = (unsigned long)s->oldest->inside->eye & 63;
}
/* the bit-fields */
int stain(struct dome *d, int tint)
{
	d->inside->eye->tint = tint;
	d->inside->eye->grade += 7;
	d->inside->eye->cracks++;
	past = (unsigned long)d->inside->eye & 63;
	return d->inside->eye->tint * 100 + d->inside->eye->grade;
}
/* three, from a global; the structure inside */
int tighten(int turns)
{
	royal->oldest->inside->eye->rim.screws += turns;
	royal->oldest->inside->eye->rim.dents = turns / 2;
	past = (unsigned long)royal->oldest->inside->eye & 63;
	return royal->oldest->inside->eye->rim.width;
}
/* two, from the result of a call; an element by a running index */
int count_marks(int clouds, int upto)
{
	int sum = 0;
	for (int i = 0; i < upto; i++) {
		sum += dome_by_the_weather(clouds)->inside->eye->marks[i];
		dome_by_the_weather(clouds)->inside->eye->marks[i] = i * 11;
	}
	past = (unsigned long)dome_by_the_weather(clouds)->inside->eye & 63;
	return sum;
}
/* the whole of it, out and in */
long take_a_cast(int clouds, struct society *s)
{
	mould = *dome_by_the_weather(clouds)->inside->eye;
	mould.focus++;
	*s->oldest->inside->eye = mould;
	past = (unsigned long)s->oldest->inside->eye & 63;
	return mould.focus;
}
/* a member's address handed on */
static int widen(int *width, int by) { *width += by; return *width; }
int fit(struct dome *d, int by)
{
	int width = widen(&d->inside->eye->rim.width, by);
	past = (unsigned long)d->inside->eye & 63;
	return width;
}
/* and the mirrors by the same ways */
long polish(struct dome *d, int spot)
{
	d->inside->back->silver++;
	d->inside->back->spots[spot] = 0;
	royal->oldest->inside->back->curve -= 2;
	past = (unsigned long)d->inside->back & 63;
	return d->inside->back->curve;
}

/* where they lie, for the harness: numbers only */
unsigned long shelf_mark(int which)
{
	switch (which) {
	case 0: return (unsigned long)&hill_lens;
	case 1: return (unsigned long)&sea_lens;
	case 2: return (unsigned long)&hill_mirror;
	default: return (unsigned long)&sea_mirror;
	}
}
