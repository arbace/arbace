// Fixture of c2r's objects: a jeweller's beads. A pointer made a number as wide as it is and a pointer again leads to the same object, and
// gcc knows its bytes as if nothing had been done: a new block's, with a step before or after; a member's; those of the one that `?:`
// chose; those of one kept in a member and handed on. Of a number that was reckoned with, or that went through 32 bits, nothing is known.
// Of one that was kept in a local first c2r says nothing, though gcc knows, so no number is printed there.
// SPEC: doc/core/SPEC.md §15.83. Arbace's own, EPL-1.0.
/* c2r-flags: -O2 -fstrict-flex-arrays=3 */
/* c2r-gcc-object */
/* c2r-rows: unknown box_opened beads_moved beads_noted */
/* c2r-mutant: run-through-number */

#define ALL(p) ((long)__builtin_dynamic_object_size(p, 0))
#define PART(p) ((long)__builtin_dynamic_object_size(p, 1))

typedef unsigned long number;
struct box { int lid; char gems[12]; char pins[20]; };
struct order { int due; char *beads; };

void *beads(unsigned long bytes) __attribute__((__alloc_size__(1), __malloc__));
void told(const char *what, long all, long part);
void covers(const char *what, unsigned long all, unsigned long part, unsigned long there);

/* a new block, a step before the cast and after it */
void beads_strung(unsigned long n, unsigned int from)
{
	char *b = beads(n);

	if (!b)
		return;
	told("beads", ALL((char *)(number)b), PART((char *)(number)b));
	told("step before", ALL((char *)(number)(b + from)), PART((char *)(number)(b + from)));
	told("step after", ALL((char *)(number)b + from), PART((char *)(number)b + from));
}

/* by way of a signed number, and of two */
void pearls_strung(unsigned long n)
{
	int *p = beads(n * sizeof(int));

	if (!p)
		return;
	told("by long", ALL((int *)(long)p), PART((int *)(long)p));
	told("by two", ALL((int *)(number)(long)p), PART((int *)(number)(long)p));
}

/* a member of an object that the file defines, and of one it was handed */
static struct box shop_box = { 1, "ruby", "steel" };

void shop_box_opened(void)
{
	shop_box.lid++;
	told("shop's gems", ALL((char *)(number)shop_box.gems), PART((char *)(number)shop_box.gems));
	told("shop's pins", ALL((char *)(number)&shop_box.pins[3]), PART((char *)(number)&shop_box.pins[3]));
}

void box_opened(struct box *b)
{
	told("gems", ALL((char *)(number)b->gems), PART((char *)(number)b->gems));
}

/* one of two blocks */
void metal_chosen(unsigned long n, int gold)
{
	char *g = beads(n), *s = beads(n + 9);

	if (!g || !s)
		return;
	told("metal", ALL((char *)(number)(gold ? g : s)), PART((char *)(number)(gold ? g : s)));
}

/* kept in a member, whose value goes to a function that is inlined */
static inline __attribute__((__always_inline__)) void order_weighed(const char *b)
{
	told("order", ALL(b), PART(b));
}

void order_taken(unsigned long n, int due)
{
	struct order o;
	long *b = beads(n * sizeof(long));

	if (!b)
		return;
	o.due = due;
	o.beads = (char *)(number)b;
	order_weighed(o.beads);
}

/* the number is reckoned with, or cut */
void beads_moved(unsigned long n)
{
	char *b = beads(n + 32);

	if (!b)
		return;
	told("four on", ALL((char *)((number)b + 4)), PART((char *)((number)b + 4)));
	told("aligned", ALL((char *)((number)b & ~7UL)), PART((char *)((number)b & ~7UL)));
	told("cut", ALL((char *)(number)(unsigned int)(number)b), PART((char *)(number)(unsigned int)(number)b));
}

/* the number is kept first */
void beads_noted(unsigned long n)
{
	char *b = beads(n + 5);
	number note;

	if (!b)
		return;
	note = (number)b;
	covers("noted", ALL((char *)note), PART((char *)note), n + 5);
}
