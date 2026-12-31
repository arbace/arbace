/* A structure that holds, by value, one that wants an alignment of 64, wants 64 itself; objects of it are declared with 8 and lie 48 past a multiple of 64, and each points to the next of its kind. Somebody who walks two or three steps along them reads and writes both the members of the one inside and the holder's own, and has nothing but the type to go by. After each the low bits of the last address are asked, and in count_salt, which walks all the way, those of all four camels in all: gcc gives 48, and there 192, where a compiler that believes the type gives 0. The wells, of another type and linked in the same way, lie as theirs asks: 0.
   A caravan: every camel carries a chest and is tied to the one behind it. Judged with object-align-holder.main.c. Arbace's own, EPL-1.0. */
/* c2r-statics: first fourth second third */
/* c2r-text: (*(&raw mut (*c).name as *mut c2r_rt::Unaligned<i32>)).0 = ( */
/* c2r-mutant: under-type */
/* c2r-mutant: under-through */
struct chest { long salt; int dates, silk[3]; short lock, nails; } __attribute__((__aligned__(64)));
struct camel { int name; short bells, humps; struct camel *behind; struct chest load; long thirst; };
struct well { struct well *further; int buckets, depth; } __attribute__((__aligned__(64)));
#define TIED_CLOSE __attribute__((__aligned__(8), __section__(".caravan")))
_Static_assert(sizeof(struct chest) == 64 && sizeof(struct camel) == 192 && __builtin_offsetof(struct camel, load) == 64, "a camel is three times 64 long");

static struct camel fourth TIED_CLOSE = { 4, 1, 2, 0, { 400, 44, { 7, 8, 9 }, 1, 40 }, 14 };
static struct camel third TIED_CLOSE = { 3, 2, 1, &fourth, { 300, 33, { 4, 5, 6 }, 0, 30 }, 13 };
static struct camel second TIED_CLOSE = { 2, 3, 2, &third, { 200, 22, { 1, 2, 3 }, 1, 20 }, 12 };
static struct camel first TIED_CLOSE = { 1, 4, 1, &second, { 100, 11, { 0, 0, 0 }, 0, 10 }, 11 };
struct camel *leader = &first;
static struct well last_well = { 0, 3, 60 }, middle_well = { &last_well, 5, 40 };
struct well near_well = { &middle_well, 9, 20 };
unsigned long past;

/* two steps: the chest's */
long buy_salt(struct camel *c, int bars)
{
	c->behind->behind->load.salt -= bars;
	past = (unsigned long)c->behind->behind & 63;
	return c->behind->behind->load.salt;
}
/* three steps: the chest's, by an index and by halves */
int pack_silk(struct camel *c, int bale, int more)
{
	c->behind->behind->behind->load.silk[bale] += more;
	c->behind->behind->behind->load.lock = 1;
	c->behind->behind->behind->load.nails--;
	past = (unsigned long)&c->behind->behind->behind->load & 63;
	return c->behind->behind->behind->load.silk[bale];
}
/* two and three steps, from the global: the camel's own */
long water_them(int skins)
{
	leader->behind->behind->thirst -= skins;
	leader->behind->behind->behind->thirst = skins;
	leader->behind->behind->behind->bells += 2;
	past = (unsigned long)leader->behind->behind->behind & 63;
	return leader->behind->behind->thirst + leader->behind->behind->behind->thirst;
}
/* all the way, step by step */
long count_salt(struct camel *c)
{
	long salt = 0;
	past = 0;
	for (; c; c = c->behind) {
		salt += c->load.salt * c->humps;
		c->name += 10;
		past += (unsigned long)c & 63;
	}
	return salt;
}
/* a whole chest from one to another, two steps behind */
int swap_chests(struct camel *c)
{
	struct chest set_down = c->load;
	c->load = c->behind->behind->load;
	c->behind->behind->load = set_down;
	past = (unsigned long)&c->behind->behind->load & 63;
	return c->load.dates - c->behind->behind->load.dates;
}
/* the rope itself: the third goes behind the last */
int tie_anew(struct camel *c)
{
	struct camel *out = c->behind->behind;
	c->behind->behind = out->behind;
	c->behind->behind->behind = out;
	out->behind = 0;
	past = (unsigned long)c->behind->behind->behind & 63;
	return c->behind->behind->behind->name;
}
/* and the wells by the same steps */
int draw(struct well *w, int buckets)
{
	w->further->further->buckets += buckets;
	w->further->depth++;
	past = (unsigned long)w->further->further & 63;
	return w->further->further->depth + w->further->depth;
}

/* where they stand, for the harness: numbers only */
unsigned long track(int which)
{
	switch (which) {
	case 0: return (unsigned long)&first;
	case 1: return (unsigned long)&second;
	case 2: return (unsigned long)&third;
	case 3: return (unsigned long)&fourth;
	case 4: return (unsigned long)&middle_well;
	default: return (unsigned long)&last_well;
	}
}
