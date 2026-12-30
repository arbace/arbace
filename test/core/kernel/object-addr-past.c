/* The address of what lies behind an index that may be past its array (doc/core/SPEC.md §15.43): C as gcc compiles it reads nothing at
   `&shelf[n].part.hi`, it adds; so n may be the length, an end pointer's, or a number before the first. c2r printed Rust's checked index under the
   address, and the end pointer panicked. A place read or written keeps its check. A library's shelves. Judged by core-kernel c2r-objects-judge
   against gcc's object of this file, linked with object-addr-past.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: addr-check */
typedef unsigned char u8; typedef unsigned short u16;
struct part { u16 lo, hi; };
struct shelf { int height; struct part p; u8 rows[3]; union { long whole; struct part q; }; };
struct room { int doors; struct shelf s[4]; struct shelf *more; int after; };
struct shelf shelves[4]; static const struct part marks[3] = { { 1, 2 }, { 3, 4 }, { 5, 6 } };
static u8 plan[3][4]; static struct room hall;
extern int hold(void *);
#define AT(p, q) ((long)((const char *)(p) - (const char *)(q)))

long first(int n) { return AT(&shelves[n].height, shelves); }
long inner(int n) { return AT(&shelves[n].p.hi, shelves); }
long decayed(int n) { return AT(shelves[n].rows, shelves); }
long element(int n) { return AT(&shelves[n].rows[1], shelves); }
long twice(int n, int m) { return AT(&shelves[n].rows[m], shelves); }
long row(int n) { return AT(plan[n], plan); }
long cell(int n) { return AT(&plan[n][0], plan); }
long within(int n) { return AT(&plan[1][n], plan); }
long behind(struct room *r, int n) { return AT(&r->s[n].p, r); }
long whole(struct room *r, int n) { return AT(&r->s[n], r) + AT(r->s + n, r); }
long far(struct room *r, int n) { return AT(&r->more[n].p.hi, r->more); }
long in_hall(int n) { return AT(&hall.s[n].p.lo, &hall); }
long in_union(int n) { return AT(&shelves[n].q.hi, shelves); }
long mark(int n) { return AT(&marks[n].hi, marks); }
long own(int n) { struct part l[3]; hold(l); return AT(&l[n].hi, l); }
long stepped(int *n) { long r = AT(&shelves[(*n)++].p.hi, shelves); return r + 100 * *n; }
int walk(int n)
{
	int r = 0; struct part *p = &shelves[0].p, *end = &shelves[n].p;
	for (; p != end; p = (struct part *)((struct shelf *)p + 1)) r = r * 10 + p->lo;
	return r;
}
int get(int n) { return shelves[n].p.hi; }
void put(int n, int v) { shelves[n].p.hi = v; }
