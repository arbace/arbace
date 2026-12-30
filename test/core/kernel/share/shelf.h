/* The header of three units (depot.c, clerk.c, tally.c), for the shared crate (doc/core/KERNEL-IDIOM-SURVEY.md §10). Arbace's own, EPL-1.0. */
#ifndef SHELF_H
#define SHELF_H
#ifndef LANES
#define LANES 2
#endif
#define always inline __attribute__((__always_inline__))

struct room;                    /* clerk.c alone knows its members */
struct hook { struct hook *beyond; };
struct rail { struct hook *nearest, **end; };
struct count { int n; };
union tag { unsigned int all; struct { unsigned char kind, colour; unsigned short number; }; };
struct shelf {
	struct room *room;
	struct count uses;
	struct hook hook;
	union tag tag;
	unsigned int locked : 1, level : 7;
	const struct shelf_ops *ops;
};
struct shelf_ops { int (*weigh)(const struct shelf *s); void (*drop)(struct shelf *s); };
struct lanes { long lane[LANES]; };      /* one structure in tally.c, another in the two others */

extern int shelves;
extern void shelf_lost(const struct shelf *s);

/* A rail that shelves hang from, the first one nearest the door: `end` is the place where the next hook's address goes */
static inline struct hook **rail_find(struct rail *rail, const struct hook *h)
{
	struct hook **at = &rail->nearest;
	while (*at && *at != h) at = &(*at)->beyond;
	return at;
}
static inline int rail_bare(const struct rail *rail) { return !rail->nearest; }
static inline void rail_hang(struct rail *rail, struct hook *h) { h->beyond = 0; *rail->end = h; rail->end = &h->beyond; }
static inline int rail_unhook(struct rail *rail, struct hook *h)        /* 0: it hung elsewhere */
{
	struct hook **at = rail_find(rail, h);
	if (!*at) return 0;
	if (rail->end == &h->beyond) rail->end = at;
	*at = h->beyond;
	return 1;
}
#define shelf_of(h) ((struct shelf *)((char *)(h) - __builtin_offsetof(struct shelf, hook)))

static always void count_inc(struct count *c) { __asm__ volatile("lock incl %0" : "+m"(c->n) : : "memory"); }
static always int count_dec_and_test(struct count *c)
{
	int zero;
	__asm__ volatile("lock decl %0" : "+m"(c->n), "=@ccz"(zero) : : "memory");
	return zero;
}
static inline struct shelf *shelf_get(struct shelf *s) { if (s) count_inc(&s->uses); return s; }
static inline void shelf_put(struct shelf *s)
{
	if (s && count_dec_and_test(&s->uses)) {
		if (s->ops && s->ops->drop) s->ops->drop(s);
		else shelf_lost(s);
	}
}
static inline unsigned int shelf_order(unsigned int kind, unsigned int number) { return kind << 16 | (number & 0xffff); }
static inline long lanes_sum(const struct lanes *l)
{
	long t = 0;
	for (int i = 0; i < LANES; i++) t += l->lane[i];
	return t;
}
static inline long lanes_first(const struct lanes *l) { return l->lane[0]; }     /* one text everywhere, of two structures */
/* a static of its own in each unit that calls it, so it stays there, as C has it */
static inline int shelf_next_number(void) { static int number; return ++number; }
/* and a function whose code must be somewhere */
static __attribute__((__noinline__, __unused__)) int shelf_refuse(struct shelf *s, int why) { s->locked = 1; shelf_lost(s); return -why; }
/* and one whose code has a place */
static __attribute__((__section__(".text.slow"), __unused__)) int shelf_slow(int n) { return n / 3 + shelves; }
/* a place in the code written into a table of another section, once for each copy the compiler makes of the function (a WARN's shape) */
static inline unsigned int shelf_level(const struct shelf *s)
{
	if (s->level > 99)
		__asm__ volatile("1: ud2\n\t.pushsection __bug_table,\"aw\"\n\t.long 1b - .\n\t.word %c0, 0\n\t.popsection" : : "i"(__LINE__));
	return s->level;
}
/* the same with its file's name: a string is a static, so this one stays in each unit */
static inline void shelf_known(const struct shelf *s)
{
	if (!s->ops)
		__asm__ volatile("1: ud2\n\t.pushsection __bug_table,\"aw\"\n\t.long 1b - .\n\t.long %c0 - .\n\t.popsection" : : "i"(__FILE__));
}
/* a structure that clerk.c alone reaches, and through another, which it names; WIDER: a later header with one member more (§10.4's keys) */
struct cart {
	struct shelf *top;
#ifdef WIDER
	long worn;
#endif
	int load;
};
struct train { struct cart *first; int carts; };
static inline int cart_load(const struct cart *c) { return c ? c->load : 0; }
static inline int train_load(const struct train *t) { return cart_load(t->first) + t->carts; }
/* What c2r leaves to C (C2R_LEAVE=1), in a shim: it has no form of the address of another function's frame. The first one's text is the same in all three units,
   with the function it calls; the second one's is another in tally.c; the third one's is the same, but not the structure it reads,
   which only its body names */
#define FAR (__builtin_frame_address(1) == (void *)1)
static inline int shelf_uses(const struct shelf *s) { return *(const volatile int *)&s->uses.n; }
static always int shelf_bears(const struct shelf *s, long weight) { return weight * shelf_uses(s) < 1000 + shelves - FAR; }
static always long lanes_bear(const struct lanes *l, long weight) { return l->lane[LANES - 1] - weight + FAR; }
/* and one that keeps a number from one call to the next: each unit's shim has its own */
static always int shelf_given(int by) { static int given; given += by; return given + FAR; }
struct spread { char first; struct lanes lanes; long last; };
static always long spread_bears(const void *p, long weight) { const struct spread *s = p; return s->last - weight + FAR; }
#endif
