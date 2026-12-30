/* A pointer's first value that is asked for in finding itself (doc/core/SPEC.md §15.83). `climb` goes round a small tree, from a node to one below it and to that one's `up`: what `n->up` holds from the start hangs on which node `slot[at]` is, so on the number `at`; the call that gives `at` is handed `in`, and what is
   known of a call's argument is also the size behind it; `in` is `n->up`. Before 2026-12-28 each round began a search of its own, and the unit was not printed at all: java.lang.StackOverflowError. Now the inner question says that nobody knows, so the size asked in `climb` is one that gcc may know and c2r doesn't.
   Written from that idea alone. Under first-none the inner question says that there is no first value, and nothing is said to be lost. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-lost: climb */
/* c2r-mutant: first-none */
struct node { struct node *up; unsigned long key; struct node *slot[2]; char tag[8]; };
static struct node low;
static struct node top = { &low, 1, { &low, &low }, "top" };
static struct node low = { &top, 2, { &top, &top }, "low" };
static int visits;
extern int sum(const char *from, unsigned long n);
static inline __attribute__((__always_inline__)) int tell(const char *from, unsigned long n) { return __builtin_object_size(from, 0) < n ? -1 : sum(from, n); }
static inline unsigned long side(unsigned long key, struct node *in) { if (__builtin_object_size(in, 0) < 8) return 0; return (key ^ in->key) & 1; }
static inline struct node *seen(struct node *n) { visits++; return n; }
static int climb(struct node *n, int turns)
{
	int all = tell(n->up->tag, 4);
	struct node *in = n->up;
	unsigned long at = side(n->key, in);
	while (turns-- > 0) { n = seen(n); n = in->slot[at]; in = n->up; }
	return all * 3 + tell(in->tag, 4);
}
int from_low(int turns) { return climb(&low, turns); }
int from_top(int turns) { return climb(top.slot[1], turns) + visits; }
