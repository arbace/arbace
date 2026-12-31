/* A structure that wants a large alignment (64) only because it holds, by value, another that does; objects of it are declared with a smaller `aligned` (8), and lie 48 past a multiple of 64. A pointer to the inner structure, made by numbers from an ordinary member's address, is written through; and whole objects are copied through pointers, out of such an object, into one, and out of one as a function's value. Each time the low bits of the address that was used are asked: gcc gives them as they are, 48, where a compiler that believes the type gives 0; the last three functions do the same with objects aligned as the type asks: 0.
   Clocks at a clockmaker's, each with its movement inside, on a long shelf with a bracket every 64 marks; a clock is wound, and copied piece by piece. Each function has clocks of its own, so that each is judged alone.
   Judged with object-align-nested.main.c. Arbace's own, EPL-1.0. */
/* c2r-statics: hall mantel porch tower */
/* c2r-text: (*(&raw mut (*m).ticks as *mut c2r_rt::Unaligned<i64>)).0 = ( */
/* c2r-mutant: under-type */
/* c2r-mutant: under-part */
/* c2r-mutant: under-whole */
struct movement { long ticks; int teeth; unsigned char engraved[20]; } __attribute__((__aligned__(64)));
struct clock { short hour, minute; int chimes; struct movement works; unsigned char maker[10]; };
struct ledger { unsigned long clock[2], past_bracket[2]; };
#define CROWDED __attribute__((__aligned__(8), __section__(".long_shelf")))
_Static_assert(__builtin_offsetof(struct clock, chimes) == 4 && __builtin_offsetof(struct clock, works) == 64 && sizeof(struct clock) == 192, "the marks counted below");

static struct clock mantel CROWDED = { 1, 11, 21, { 1000, 31, "a wheel for mantel" }, "Ashdown" };
static struct clock hall CROWDED = { 2, 12, 22, { 2000, 32, "a wheel for halls.." }, "Birch&Co" };
static struct clock porch CROWDED = { 0 };
static struct clock tower CROWDED = { 4, 14, 24, { 4000, 34, "a wheel for towers." }, "Drummond" };
/* the workbench, where every clock stands at a bracket */
static struct clock hall_twin, tower_twin, pier_twin, quay_twin;
static struct clock porch_model = { 3, 13, 23, { 3000, 33, "a wheel for porches" }, "Coppard" };
static struct clock court = { 5, 15, 25, { 5000, 35, "a wheel for courts." }, "Eastlake" };
static struct clock pier = { 6, 16, 26, { 6000, 36, "a wheel for piers.." }, "Fairlie" };
static struct clock quay = { 7, 17, 27, { 7000, 37, "a wheel for quays.." }, "Garrod" };

/* 1. the movement begins 60 marks behind the chimes */
void wind_mantel(int turns, struct ledger *l)
{
	int *chimes = &mantel.chimes;
	struct movement *m = (struct movement *)((char *)chimes + 60);
	m->ticks += turns;
	l->past_bracket[0] = l->past_bracket[1] = (unsigned long)m & 63;
	l->clock[0] = l->clock[1] = (unsigned long)&mantel;
}

/* 2. a whole clock, off the shelf to the bench */
void copy_hall(int chimes, struct ledger *l)
{
	struct clock *from = &hall, *to = &hall_twin;
	from->chimes = chimes;
	*to = *from;
	l->past_bracket[0] = (unsigned long)from & 63;
	l->past_bracket[1] = (unsigned long)to & 63;
	l->clock[0] = (unsigned long)&hall;
	l->clock[1] = (unsigned long)&hall_twin;
}
/* from the bench onto the shelf */
void copy_porch(int chimes, struct ledger *l)
{
	struct clock *from = &porch_model, *to = &porch;
	from->chimes = chimes;
	*to = *from;
	l->past_bracket[0] = (unsigned long)from & 63;
	l->past_bracket[1] = (unsigned long)to & 63;
	l->clock[0] = (unsigned long)&porch_model;
	l->clock[1] = (unsigned long)&porch;
}
/* off the shelf, as the value of a function */
static struct clock take_down(struct clock *from, int chimes, unsigned long *past)
{
	from->chimes = chimes;
	*past = (unsigned long)from & 63;
	return *from;
}
void copy_tower(int chimes, struct ledger *l)
{
	tower_twin = take_down(&tower, chimes, &l->past_bracket[0]);
	l->past_bracket[1] = (unsigned long)&tower_twin & 63;
	l->clock[0] = (unsigned long)&tower;
	l->clock[1] = (unsigned long)&tower_twin;
}

/* 3. the same on the bench alone */
void wind_court(int turns, struct ledger *l)
{
	int *chimes = &court.chimes;
	struct movement *m = (struct movement *)((char *)chimes + 60);
	m->ticks += turns;
	l->past_bracket[0] = l->past_bracket[1] = (unsigned long)m & 63;
	l->clock[0] = l->clock[1] = (unsigned long)&court;
}
void copy_pier(int chimes, struct ledger *l)
{
	struct clock *from = &pier, *to = &pier_twin;
	from->chimes = chimes;
	*to = *from;
	l->past_bracket[0] = (unsigned long)from & 63;
	l->past_bracket[1] = (unsigned long)to & 63;
	l->clock[0] = (unsigned long)&pier;
	l->clock[1] = (unsigned long)&pier_twin;
}
static struct clock hand_over(struct clock *from, int chimes, unsigned long *past)
{
	from->chimes = chimes;
	*past = (unsigned long)from & 63;
	return *from;
}
void copy_quay(int chimes, struct ledger *l)
{
	quay_twin = hand_over(&quay, chimes, &l->past_bracket[0]);
	l->past_bracket[1] = (unsigned long)&quay_twin & 63;
	l->clock[0] = (unsigned long)&quay;
	l->clock[1] = (unsigned long)&quay_twin;
}
