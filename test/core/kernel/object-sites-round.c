/* A walk whose step gives its own element back, and a size asked in the check the step makes (doc/core/SPEC.md §15.55): what the check gives is kept by what is known of its argument, and whether gcc may
   know that one's size hangs on what the step gave the turn before, which is what the check gives. Asked without end before; now such an answer is reckoned anew, not kept. The first element is an
   object here, so gcc may know its size: c2r refuses the check by name, and the two around it stay. gcc 15.2 drops the call at -O1 and -O2. Arbace's own, EPL-1.0. */
/* c2r-refused: sound: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines paint */
/* c2r-no-undef: past */
typedef unsigned long size;
void past(void) __attribute__((__error__("past the end")));
int more(void);
void met(void *);
struct bead { int weight; char hue[8]; };
static inline __attribute__((__always_inline__)) void paint(char *p, size n) { if (__builtin_constant_p(n) && n > __builtin_dynamic_object_size(p, 0)) past(); }
static struct bead *sound(struct bead *b, int least) { if (b->weight < least) return 0; paint(b->hue, 4); return b; }
static struct bead *worn(struct bead *b, int least) { b = sound(b, least); if (!b) return 0; b->weight--; return b; }
int turns(int least)
{
	struct bead first, *b = &first;
	int n = 0;
	met(b);
	while (more()) {
		b = worn(b, least);
		if (!b)
			return -n;
		n++;
	}
	return n;
}
