/* arrays of 0 elements (GNU C), an object's (doc/core/SPEC.md §15.39): one whose initializer list is empty, one of 0 by its bound,
   aligned over its type, one of pointers, a structure's member, a table an initializer names; each an object of size 0 with an
   address. Judged against gcc's object of this file, linked with object-array-of-none.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: ; 0] */
/* c2r-mutant: array-of-none */
#define SLOTS 0
struct rule { const char *name; int cost; };
struct tally { long n; };
struct table { const struct rule *rules; unsigned long n; };

static const struct rule rules[] = { };
static int *ends[SLOTS];
struct tally tallies[SLOTS] __attribute__((aligned(64)));
int plain[SLOTS];
struct table all = { rules, sizeof rules / sizeof rules[0] };

int cost(void)
{
	int s = 0;
	for (unsigned long i = 0; i < all.n; i++)
		s += rules[i].cost;
	return s;
}

long total(int upto)
{
	long s = 0;
	for (int i = 0; i < SLOTS && i < upto; i++)
		s += tallies[i].n + *ends[i];
	return s;
}

const void *at(int which)
{
	return which == 0 ? (const void *)rules : which == 1 ? (const void *)tallies : (const void *)ends;
}

unsigned long sizes(void)
{
	return sizeof rules + sizeof ends + sizeof tallies + sizeof plain;
}
