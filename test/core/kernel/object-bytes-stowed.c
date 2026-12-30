/* The bytes of a block that a function of the unit allocates by a sum, of a counted array that an inline function gives back, and of what stands in front of a block (doc/core/SPEC.md §15.83), as gcc 15.2 has them at -O2. A static function that gcc's object
   shows inlined at each of its calls gives its block's bytes there, `sizeof *s + n * 4`, though it isn't always_inline. An array with GNU's counted_by has the counter's bytes too where an inline function gives its address. In front of a whole block one step leaves nothing, and a second one is
   reckoned of that nothing: c2r says the unknown there, with the row `wide`, and what is left of the whole block, not of a part in it, where the pointer is still inside. So of a part
   of an element that the running program chose, where the pointer was kept a step before. A shed's sacks, written from that idea alone; judged with object-bytes-stowed.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fstrict-flex-arrays=3 */
/* c2r-gcc-object */
/* c2r-rows: wide dragged_back dragged_out turned */
/* c2r-mutant: run-gone-block */
/* c2r-mutant: run-sum */
/* c2r-mutant: run-gone-counted */
/* c2r-mutant: run-front */
/* c2r-mutant: run-kept-back */
typedef unsigned long size;
#define ALL(p) ((long)__builtin_dynamic_object_size(p, 0))
#define PART(p) ((long)__builtin_dynamic_object_size(p, 1))
#define APART __attribute__((__noinline__))
void *ground(size n) __attribute__((__alloc_size__(1)));
void told(int who, long all, long part);
struct shed { unsigned sacks; unsigned at[]; };
static struct shed *built(size n) { struct shed *s = ground(sizeof *s + n * 4); if (!s) return 0; s->sacks = n; return s; }
APART void stowed(size n) { struct shed *s = built(n + 1); if (s) told(1, ALL(s->at), 0); }
/* a tram of a line, its fares as many as its seats: the array's bytes left by the counter, from its start and behind the first stops */
struct tram { int line; unsigned short seats; int fares[] __attribute__((__counted_by__(seats))); };
struct depot { struct tram *in; int asked; };

static inline int *fares_of(struct depot *d)
{
	struct tram *t = d->in;

	d->asked++;
	return t->fares;
}

APART void fares_told(struct depot *d, unsigned stops)
{
	int *fare = fares_of(d), *later;

	told(20, ALL(fare), 0);
	later = fare + (stops & 3);
	told(21, ALL(later), later[0]);
}
struct stack { int rows; int row[3]; long top; };
APART void dragged(size n, int k) { char *p = ground(n); p -= k; told(4, ALL(p), 0); }
APART void dragged_back(size n, int k) { char *p = ground(n); p += k; p -= 3; told(5, ALL(p), 0); }
APART void dragged_out(int k) { struct stack *s = ground(sizeof *s); char *p = (char *)&s->top; p -= k & 3; p -= 4; told(6, ALL(p), 0); }
struct rack { long id; struct peg { short n; char label[12]; } peg[4]; };
APART void turned(int k) { struct rack *r = ground(sizeof *r); char *p = r->peg[k & 3].label - (k & 3); p = p - 4; p += 4; told(7, 0, PART(p)); }
