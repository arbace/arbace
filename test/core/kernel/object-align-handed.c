/* The address of one member handed on, and another member of the same whole reached from it, where the whole was declared with a smaller `aligned` (8) than its type's (256) and lies so: nothing at the place that reaches says which object it is, and who believes the type there takes the whole's address for a multiple of 256. gcc reads the address as it is: 40 past a multiple of 256 for each such object, 0 for the three that are aligned as the type asks.
   Beehives along a hedge with a post every 256 paces; a beekeeper is given the frames of a hive and puts the honey on its account. Each function has a hive and a helper of its own, so that each is judged alone. After its work each notes twice how many paces past a post the hive stands: asked of the address it reached, and of the hive by its name.
   Judged with object-align-handed.main.c. Arbace's own, EPL-1.0. */
/* c2r-statics: borage clover heather sage thyme */
/* c2r-text: ).0.wrapping_add((*frames).wrapping_mul(each) as i64) */
/* c2r-text: ).0.wrapping_add(each as i64) */
/* c2r-text: ).0.wrapping_sub(50) */
/* c2r-text: (*(&raw mut (*h).honey as *mut c2r_rt::Unaligned<i64>)).0 = honey as i64 */
/* c2r-text: *frames = (*frames).wrapping_add(more) */
/* c2r-mutant: under-type */
struct hive { long honey; short queens; int frames; unsigned char label[5]; } __attribute__((__aligned__(256)));
struct note { unsigned long reached, named; };
#define HEDGE __attribute__((__aligned__(8), __section__(".hedge")))
#define HIVE_OF_FRAMES(f) ((struct hive *)((char *)(f) - __builtin_offsetof(struct hive, frames)))
#define PAST_POST(p) ((unsigned long)(p) & 255)

/* beside the hedge, wherever there was room */
static struct hive clover HEDGE = { 100, 1, 4, { 'c' } };
static struct hive heather HEDGE = { 200, 1, 5, { 'h' } };
static struct hive thyme HEDGE = { 300, 2, 6, { 't' } };
static struct hive sage HEDGE = { 400, 1, 7, { 's' } };
static struct hive borage HEDGE = { 500, 1, 8, { 'b' } };
/* in the orchard, each at a post as the type asks */
static struct hive apple = { 600, 1, 9, { 'a' } };
static struct hive cherry = { 700, 3, 10, { 'c', 'h' } };
static struct hive plum = { 800, 1, 11, { 'p' } };

/* 1. handed as what it is, a pointer to the frames */
static unsigned long harvest(int *frames, int each)
{
	struct hive *h = HIVE_OF_FRAMES(frames);
	h->honey += *frames * each;
	return PAST_POST(h);
}
unsigned long tend_clover(int each, struct note *n)
{
	n->reached = harvest(&clover.frames, each);
	n->named = PAST_POST(&clover);
	return (unsigned long)&clover;
}

/* 2. handed as an untyped pointer */
static unsigned long harvest_blind(void *what, int each)
{
	struct hive *h = HIVE_OF_FRAMES(what);
	h->honey += each;
	return PAST_POST(h);
}
unsigned long tend_heather(int each, struct note *n)
{
	n->reached = harvest_blind(&heather.frames, each);
	n->named = PAST_POST(&heather);
	return (unsigned long)&heather;
}

/* 3. given back untyped, and the caller goes on from there */
static void *lift_thyme(int more) { thyme.frames += more; return &thyme.frames; }
unsigned long tend_thyme(int more, struct note *n)
{
	struct hive *h = HIVE_OF_FRAMES(lift_thyme(more));
	h->honey -= 50;
	n->reached = PAST_POST(h);
	n->named = PAST_POST(&thyme);
	return (unsigned long)&thyme;
}

/* 4. through two functions before it is used so */
static unsigned long settle(void *what, int honey)
{
	struct hive *h = HIVE_OF_FRAMES(what);
	h->honey = honey;
	return PAST_POST(h);
}
static unsigned long carry(int *frames, int each) { return settle(frames, *frames * each); }
unsigned long tend_sage(int each, struct note *n)
{
	n->reached = carry(&sage.frames, each);
	n->named = PAST_POST(&sage);
	return (unsigned long)&sage;
}

/* 5. used only as what it is, an int at an int's alignment; the hive's place is reckoned with numbers */
static unsigned long add_frames(int *frames, int more)
{
	*frames += more;
	return PAST_POST((unsigned long)frames - __builtin_offsetof(struct hive, frames));
}
unsigned long tend_borage(int more, struct note *n)
{
	n->reached = add_frames(&borage.frames, more);
	n->named = PAST_POST(&borage);
	return (unsigned long)&borage;
}

/* 6. as 1 to 3, with hives that stand as their type asks */
static unsigned long pick_apple(int *frames, int each)
{
	struct hive *h = HIVE_OF_FRAMES(frames);
	h->honey += *frames * each;
	return PAST_POST(h);
}
unsigned long tend_apple(int each, struct note *n)
{
	n->reached = pick_apple(&apple.frames, each);
	n->named = PAST_POST(&apple);
	return (unsigned long)&apple;
}
static unsigned long pick_blind(void *what, int each)
{
	struct hive *h = HIVE_OF_FRAMES(what);
	h->honey += each;
	return PAST_POST(h);
}
unsigned long tend_cherry(int each, struct note *n)
{
	n->reached = pick_blind(&cherry.frames, each);
	n->named = PAST_POST(&cherry);
	return (unsigned long)&cherry;
}
static void *lift_plum(int more) { plum.frames += more; return &plum.frames; }
unsigned long tend_plum(int more, struct note *n)
{
	struct hive *h = HIVE_OF_FRAMES(lift_plum(more));
	h->honey -= 50;
	n->reached = PAST_POST(h);
	n->named = PAST_POST(&plum);
	return (unsigned long)&plum;
}
