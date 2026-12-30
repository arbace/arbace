/* `p->a->b` where a is an array (doc/core/SPEC.md §15.3): its first element's member, C's conversion on the way, for a read, a write, an update whose
   value is a call's, an address. One of a single element is C's way to an object that is named as a pointer is. Was refused by name, "an array value".
   Judged against gcc's object of this file (object-arrow-array.main.c). Arbace's own, EPL-1.0. */
/* c2r-mutant: arrow-array */
struct tally { unsigned n; long *at; long own[3]; };
struct layer { int k; struct tally one[1], two[2]; const struct tally *fixed; volatile struct tally live[1]; };
struct game { char c; struct layer now[1]; struct layer *before; union { struct { struct tally deep[1]; }; long pad; }; };
extern long roll(int);
extern long (*turn)(int, long *);
/* set, stepped, each through one array or two */
void start(struct game *g, struct layer *l)
{
	g->before = l;
	g->now->k = 3;
	g->now->one->n = 4;
	g->now->one->at = g->now->two->own;
	g->now->fixed = g->now->two + 1;
	*g->deep = *g->now->one;
	l->two->own[1] = 5;
}
void play(struct game *g, long *m)
{
	g->now->one->n += roll(1);
	g->now->one->at[0] |= turn(2, m);
	g->now->one->at[1] &= ~turn(3, m);
	g->before->two->own[1] <<= roll(1);
	g->now->two->own[2]--;
	++*g->now->one->at;
	g->now->live->n = roll(2);
	g->deep->n = g->now->live->n + g->now->live->n;
}
/* read, one after a member that is a pointer; the second element beside the first */
long score(const struct game *g) { return g->now->k + g->now->one->n * 10 + g->now->fixed->n + (g->now->two + 1)->own[0] + g->before->two->own[1] * 100 + g->deep->n; }
unsigned *place(struct game *g, int i) { return i ? &g->now->two[i].n : &g->now->two->n; }
/* at a place that steps, once */
long next(struct game **g) { return (*g)++->now->one->n; }
