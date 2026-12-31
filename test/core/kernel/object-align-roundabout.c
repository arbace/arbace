/* The address of an object that was declared with a smaller `aligned` (8) than its type's (256), and lies so, goes a roundabout way before it is used as an address of the type: through a local inside a statement expression, a slot written or read as volatile, a slot of the atomic builtins, an empty asm, a pointer to the pointer. At the end the object is written through a pointer of its type and the address's low bits are asked: gcc gives them as they are, 24 for each such object, where a compiler that believes the type gives 0. The two last, `silver` and `gold`, go the same ways and are aligned as the type asks: 0.
   Trunks left in a theatre's cloakroom, with a pillar every 256 spans; the ticket for a trunk passes from hand to hand, and who holds it at last puts coins into the trunk and writes on a slip where it was found. Each way has a trunk and a slot of its own, so that each is judged alone.
   Judged with object-align-roundabout.main.c. Arbace's own, EPL-1.0. */
/* c2r-statics: amber black blue brown green grey ivory olive red white */
/* c2r-text: (*(&raw mut *c2r_q1 as *mut c2r_rt::Unaligned<i64>)).0 = ( */
/* c2r-mutant: under-type */
struct trunk { long coins; int gloves; short hats; unsigned char tag[6]; } __attribute__((__aligned__(256)));
struct slip { unsigned long found, past_pillar; };
#define SQUEEZED_IN __attribute__((__aligned__(8), __section__(".cloakroom")))
_Static_assert(__builtin_offsetof(struct trunk, gloves) == 8 && __builtin_offsetof(struct trunk, hats) == 12 && __builtin_offsetof(struct trunk, tag) == 14, "the steps back below");

static struct trunk red SQUEEZED_IN = { 100, 1, 1, "red" };
static struct trunk green SQUEEZED_IN = { 200, 2, 1, "green" };
static struct trunk amber SQUEEZED_IN = { 300, 3, 1, "amber" };
static struct trunk blue SQUEEZED_IN = { 400, 4, 1, "blue" };
static struct trunk white SQUEEZED_IN = { 500, 5, 1, "white" };
static struct trunk ivory SQUEEZED_IN = { 600, 6, 1, "ivory" };
static struct trunk black SQUEEZED_IN = { 700, 7, 1, "black" };
static struct trunk brown SQUEEZED_IN = { 800, 8, 1, "brown" };
static struct trunk grey SQUEEZED_IN = { 900, 9, 1, "grey" };
static struct trunk olive SQUEEZED_IN = { 1000, 10, 1, "olive" };
/* these stand at a pillar, as a trunk should */
static struct trunk silver = { 1100, 11, 1, "silv" };
static struct trunk gold = { 1200, 12, 1, "gold" };

/* 1. a local inside a statement expression: used at once */
unsigned long tip_red(int coins, struct slip *s)
{
	({ int *hand = &red.gloves; (struct trunk *)((char *)hand - 8); })->coins += coins;
	s->found = (unsigned long)({ struct trunk *hand = &red; hand; });
	s->past_pillar = (unsigned long)({ int *hand = &red.gloves; (struct trunk *)((char *)hand - 8); }) & 255;
	return (unsigned long)&red;
}
/* kept in a variable */
unsigned long tip_green(int coins, struct slip *s)
{
	struct trunk *t = ({ void *hand = &green; hand; });
	t->coins += coins;
	s->found = (unsigned long)t;
	s->past_pillar = (unsigned long)t & 255;
	return (unsigned long)&green;
}
/* returned from an inline function, which was given the tag */
static inline struct trunk *by_tag(unsigned char *tag)
{
	return ({ unsigned char *hand = tag; (struct trunk *)(hand - 14); });
}
unsigned long tip_amber(int coins, struct slip *s)
{
	struct trunk *t = by_tag(amber.tag);
	t->coins += coins;
	s->found = (unsigned long)t;
	s->past_pillar = (unsigned long)t & 255;
	return (unsigned long)&amber;
}

/* 2. a slot written as volatile and read plainly */
static struct trunk *peg;
unsigned long tip_blue(int coins, struct slip *s)
{
	*(struct trunk *volatile *)&peg = &blue;
	struct trunk *t = peg;
	t->coins += coins;
	s->found = (unsigned long)t;
	s->past_pillar = (unsigned long)t & 255;
	return (unsigned long)&blue;
}
/* and written plainly and read as volatile */
static void *hook;
unsigned long tip_white(int coins, struct slip *s)
{
	hook = &white;
	struct trunk *t = *(void *volatile *)&hook;
	t->coins += coins;
	s->found = (unsigned long)t;
	s->past_pillar = (unsigned long)t & 255;
	return (unsigned long)&white;
}

/* 3. a slot of the atomic builtins: stored and loaded */
static struct trunk *shelf;
unsigned long tip_ivory(int coins, struct slip *s)
{
	__atomic_store_n(&shelf, &ivory, __ATOMIC_RELEASE);
	struct trunk *t = __atomic_load_n(&shelf, __ATOMIC_ACQUIRE);
	t->coins += coins;
	s->found = (unsigned long)t;
	s->past_pillar = (unsigned long)t & 255;
	return (unsigned long)&ivory;
}
/* put in by one exchange and taken out by the next */
static struct trunk *drawer;
unsigned long tip_black(int coins, struct slip *s)
{
	if (__atomic_exchange_n(&drawer, &black, __ATOMIC_ACQ_REL))
		return 0;
	struct trunk *t = __atomic_exchange_n(&drawer, (struct trunk *)0, __ATOMIC_ACQ_REL);
	t->coins += coins;
	s->found = (unsigned long)t;
	s->past_pillar = (unsigned long)t & 255;
	return (unsigned long)&black;
}
/* put in by a compare-and-swap; the next one finds the slot taken and says by whom */
static struct trunk *safe;
unsigned long tip_brown(int coins, struct slip *s)
{
	struct trunk *empty = 0, *t = 0;
	__atomic_compare_exchange_n(&safe, &empty, &brown, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
	if (__atomic_compare_exchange_n(&safe, &t, (struct trunk *)0, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST))
		return 0;
	t->coins += coins;
	s->found = (unsigned long)t;
	s->past_pillar = (unsigned long)t & 255;
	return (unsigned long)&brown;
}

/* 4. through an empty asm that gives it back */
unsigned long tip_grey(int coins, struct slip *s)
{
	struct trunk *t;
	__asm__("" : "=r" (t) : "0" (&grey));
	t->coins += coins;
	s->found = (unsigned long)t;
	s->past_pillar = (unsigned long)t & 255;
	return (unsigned long)&grey;
}

/* 5. read by a function that is told where the ticket lies */
static void tip_noted(void **note, int coins, struct slip *s)
{
	struct trunk *t = *note;
	t->coins += coins;
	s->found = (unsigned long)t;
	s->past_pillar = (unsigned long)t & 255;
}
unsigned long tip_olive(int coins, struct slip *s)
{
	void *note = &olive;
	tip_noted(&note, coins, s);
	return (unsigned long)&olive;
}

/* 6. the ways of 1 and 2. These two are aligned; but they are of the same type, so in Rust they are accessed as unaligned ones too */
static struct trunk *silver_peg;
unsigned long tip_silver(int coins, struct slip *s)
{
	struct trunk *t = ({ int *hand = &silver.gloves; (struct trunk *)((char *)hand - 8); });
	*(struct trunk *volatile *)&silver_peg = t;
	t = silver_peg;
	t->coins += coins;
	silver_peg = t;
	t = *(struct trunk *volatile *)&silver_peg;
	t->coins += coins;
	s->found = (unsigned long)t;
	s->past_pillar = (unsigned long)t & 255;
	return (unsigned long)&silver;
}
/* and those of 3 to 5 */
static struct trunk *gold_shelf;
static struct trunk *look_up(void **note) { return *note; }
unsigned long tip_gold(int coins, struct slip *s)
{
	struct trunk *t = 0, *u;
	__atomic_store_n(&gold_shelf, &gold, __ATOMIC_RELEASE);
	__atomic_load_n(&gold_shelf, __ATOMIC_ACQUIRE)->coins += coins;
	if (__atomic_compare_exchange_n(&gold_shelf, &t, (struct trunk *)0, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST))
		return 0;
	t->coins += coins;
	t = __atomic_exchange_n(&gold_shelf, (struct trunk *)0, __ATOMIC_ACQ_REL);
	__asm__("" : "=r" (u) : "0" (t));
	u->coins += coins;
	void *note = u;
	t = look_up(&note);
	t->coins += coins;
	s->found = (unsigned long)t;
	s->past_pillar = (unsigned long)t & 255;
	return (unsigned long)&gold;
}
