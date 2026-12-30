/* A local whose address goes to a function of the unit that writes nothing through it (doc/core/SPEC.md §15.55): `mark` is empty, `sum` reads, `both` hands it on to them, `outside`
   compares the address as a number, two calls down. gcc sees their
   bodies, so `got` still holds what `read_one` gave, no number gcc knows, and the assertion in `at_most` is never made (15.2, -O1 and -O2). c2r took each address handed to a function of
   the unit for one that is written through, could say nothing of `got`, and refused `at_most`. What must still be refused is in object-sites-quiet-refused.c. Judged with
   object-sites-quiet.main.c. Arbace's own, EPL-1.0. */
/* c2r-same-undef */
/* c2r-no-undef: past */
/* c2r-mutant: sites-quiet */
/* c2r-mutant-refused: an assertion c2r cannot decide */
void past(void) __attribute__((__error__("past the end")));
unsigned long read_one(int);
struct pair { unsigned long a, b; };
#define ALWAYS static inline __attribute__((__always_inline__))
ALWAYS void mark(const void *p, unsigned long n) { }
ALWAYS unsigned long sum(const struct pair *p) { return p->a + p->b; }
static unsigned long both(struct pair *p) { mark(&p->b, sizeof p->b); return sum(p); }
ALWAYS unsigned long at_most(unsigned long n) { if (__builtin_constant_p(n) && n > 32) past(); return n; }
unsigned long small(int k)
{
	unsigned long got = read_one(k);
	mark(&got, sizeof got);
	return at_most(got < 32 ? got : 32);
}
unsigned long pairs(int k)
{
	struct pair p = { read_one(k), 3 };
	unsigned long s = both(&p), t = read_one(k + 1);
	mark(&t, sizeof t);
	return at_most(t) + s + p.b;
}
static int under(const void *p, unsigned long top) { return (unsigned long)p < top; }
static int outside(const void *p) { return !under(p, 4096); }
unsigned long placed(int k)
{
	unsigned long got = read_one(k);
	int up = outside(&got);
	return at_most(got < 32 ? got : 32) + up;
}
