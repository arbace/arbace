/* a static's pointer made of a constant integer (doc/core/SPEC.md §15.39): cast, moved by a constant, cast to another pointer, back to
   an integer and to a _Bool; a negative one; in an array and in a structure; two compared, a
   constant; a block's static. Judged against gcc's object of this
   file, linked with object-pointer-constant.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: static-cptr */
/* c2r-mutant: cptr-cmp */
struct link { struct link *next, *prev; long n; };

static struct link spent = { .prev = (struct link *)0x7f000 - 5, .next = (void *)0x300 + 0xabc0000, .n = 1 };
static char *marks[] = { (char *)16, 0, (char *)-1L, (char *)(unsigned char)-1 };
unsigned long word = (unsigned long)(void *)0x1234567;
_Bool set = (void *)8;
short *deep = (short *)(int *)(void *)64 + 3;

struct link *next(void) { return spent.next; }
struct link *prev(void) { return spent.prev; }
void renew(struct link *l) { spent.next = l; }
char *mark(int i) { return marks[i]; }

void *step(void)
{
	static char *at = (char *)0x1000;
	return at++;
}

struct column { const char *name; _Bool below_zero; short bits; };
/* two less than nothing: below 1, or far above */
#define COLUMN(name, type) { #name, (type)-2 < (type)1, 8 * sizeof(type) }
static const struct column columns[] = {
	COLUMN(place, void *), COLUMN(count, int), COLUMN(kind, unsigned char), COLUMN(away, long),
	{ 0 }
};
/* what k asks of row i: 0 its name's first letter, 1 whether it goes below zero, else its bits */
int column(int i, int k)
{
	const struct column *c = columns;
	while (c->name && i--)
		c++;
	if (!c->name)
		return -1;
	return k == 0 ? c->name[0] : k == 1 ? c->below_zero : c->bits;
}
static const int orders[] = { (void *)8 > (void *)0, (char *)8 <= (char *)8, (char *)-1L >= (char *)1, (void *)4 == (void *)4, (void *)4 != (void *)4, !(void *)-1L, !(char *)0, (char *)0 == (void *)0 };
int order(int i) { return orders[i]; }
