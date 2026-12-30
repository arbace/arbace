// Fixture of c2r's objects: the low bits of an address, asked after memory was read or written through it. gcc makes each test; rustc
// takes the access for a promise that the address is a multiple of the type's alignment. A named object's bits gcc knows: they are 0.
// SPEC: doc/core/SPEC.md §15.91. Arbace's own, EPL-1.0.
/* c2r-flags: -O2 */
/* c2r-mutant: mask-proved */
/* c2r-mutant: mask-kept */

struct crate { int weight; int count; long paid; };

void crooked(int weight);
void never_built(void);		/* defined nowhere */

/* a write, then bit 0 */
void crate_weighed(struct crate *c, int weight)
{
	c->weight = weight;
	if ((unsigned long)c & 1)
		crooked(weight);
}

/* a read of the second member, then the rest by 8 */
int crate_slant(const struct crate *c, int *all)
{
	*all += c->count;
	return (unsigned long)c % 8;
}

/* a number added to the address */
int dial_turned(int *dial, int to)
{
	*dial = to;
	if (((unsigned long)dial + 2) & 3)
		return -to;
	return to;
}

/* the low bits cleared */
unsigned long dial_place(int *dial)
{
	*dial += 3;
	return (unsigned long)dial & ~3ul;
}

/* a crate's address, its lowest bit set for a wet one */
struct hoist { struct crate *load; int lifts; };

void hoist_loaded(struct hoist *h, struct crate *c, int wet)
{
	c->count++;
	h->load = wet ? (struct crate *)((unsigned long)c | 1) : c;
}

long hoist_lifted(struct hoist *h)
{
	unsigned long held = (unsigned long)h->load;
	struct crate *c = (struct crate *)(held & ~1ul);
	long extra = 0;

	h->lifts++;
	if ((unsigned long)h->load & 1)
		extra = 1000;
	c->paid += extra;
	return c->paid + c->count;
}

/* a named object */
static struct crate spare;

int spare_filled(int weight)
{
	spare.weight += weight;
	spare.count++;
	if ((unsigned long)&spare & 7)
		never_built();
	return spare.weight * spare.count;
}

/* the address in a variable before the access, asked after it */
long crate_charged(struct crate *c, long fee)
{
	unsigned long at = (unsigned long)c;

	c->paid += fee;
	if (at & 3)
		fee *= 2;
	return fee;
}

/* the address handed on as a number */
static inline int tilt(unsigned long at)
{
	return at & 6 ? (int)(at & 7) : 0;
}

int crate_shoved(struct crate *c)
{
	c->paid--;
	return tilt((unsigned long)c);
}
