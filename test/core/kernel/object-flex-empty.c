/* Empty braces among the elements an initializer gives an array of no size (GNU's; doc/core/SPEC.md §15.82): they are elements as any other, zero ones, and the object is as long as
   gcc's; at a table's end they are its end mark. No leaf of the list tells of them (`flex-empty`: only the elements with a value counted, the table one short). Judged against gcc's
   object of this file, linked with object-flex-empty.main.c, which asks the length of the section the lines stand in too. Arbace's own, EPL-1.0. */
/* c2r-text: stops: [stop; 2] */
/* c2r-text: stops: [stop; 4] */
/* c2r-text: stops: [stop; 1] */
/* c2r-text: stops: [stop; 3] */
/* c2r-text: bells: [i32; 5] */
/* c2r-mutant: flex-empty */
struct stop { const char *name; unsigned char minute, zone; };
struct line { const char *of; struct stop stops[]; };
#define RAIL __attribute__((__section__("rails"), __used__))
static const struct line shuttle RAIL = { "shuttle", { { "ferry", 4, 1 }, { } } };	/* one stop, the end */
static const struct line harbour RAIL = { "harbour", { { "mole", 2, 1 }, { "crane", 5, 2 }, { }, { } } };	/* two ends */
static const struct line closed RAIL = { "closed", { { } } };	/* the end alone */
static const struct line night RAIL = { .of = "night", .stops = { [2] = { } } };	/* by its place, two before it */
static const struct line ring RAIL = { "ring", .stops = { { "gate", 1, 1 }, { "park", 3, 1 }, { "mill", 8, 2 }, { 0 } } };	/* the end with a value */
struct chime { int n; int bells[]; };
static struct chime chime = { 2, { 5, 6, [4] = { } } };	/* a scalar's empty braces */
static const struct line *const lines[] = { &shuttle, &harbour, &closed, &night, &ring };

int stops(int i) { int n = 0; for (const struct stop *s = lines[i]->stops; s->name; s++) n++; return n; }
int ride(int i) { int m = 0; for (const struct stop *s = lines[i]->stops; s->name; s++) m += s->minute * 10 + s->zone; return m; }
const char *of(int i) { return lines[i]->of; }
int ring_at(int i) { chime.bells[i] += i; return chime.bells[i] * 10 + chime.n; }
