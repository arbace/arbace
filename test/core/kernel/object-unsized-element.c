/* the address of an element of an extern array of no written size in a static's initializer (doc/core/SPEC.md §15.39): the first and
   the fourth, of structures, cast to void *, moved by a constant; and a member of such an element.
   Judged against gcc's object of this file, linked with object-unsized-element.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: static-parts */
struct pair { int a, b; };
extern const int limits[];
extern struct pair pairs[];
struct row { const char *name; void *low, *high; };

static struct row rows[] = {
	{ "depth", (void *)&limits[0], (void *)&limits[3] },
	{ "width", (void *)(&limits[1] + 1), &pairs[2] },
};
const int *last = &limits[3];
static int *inside = &pairs[1].b;

const struct row *table(void) { return rows; }
int span(int i) { return (int)((char *)rows[i].high - (char *)rows[i].low); }
int peek(void) { return *(const int *)rows[0].high * 100 + *(const int *)rows[1].low * 10 + ((struct pair *)rows[1].high)->b; }
int within(void) { return *inside; }
