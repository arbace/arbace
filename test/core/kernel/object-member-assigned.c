/* krev-1226 (doc/core/SPEC.md §15.43): the address of a member asked for its number where it is an assignment's value, `(p = &r->link) != 0`,
   or what a statement expression ends in, a place read there. As the plain place its test is gone and the loop never ends.
   Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow -fno-strict-aliasing -fno-delete-null-pointer-checks -ftrivial-auto-var-init=zero -fzero-init-padding-bits=all */
/* c2r-mutant: asked-store */
/* c2r-mutant: asked-place */
#define item_of(l) ((struct item *) ((char *) (l) - __builtin_offsetof(struct item, link)))
struct link { struct link *next; };
struct item { long key; struct link link; };
struct head { struct link *first; };
/* a list's loop by the assignment, bounded so that a fault ends */
int count(struct link *first)
{
	int n = 0; struct link *l;
	while ((l = &item_of(first)->link)) { if (++n > 100) return -1; first = l->next; }
	return n;
}
int compared(struct link *a) { struct link *l; if ((l = &item_of(a)->link) != 0) return 1; return 2; }
int twice(struct link *a) { struct link *l, *k; l = k = &item_of(a)->link; return l ? 1 : 2; }
int chosen(struct link *a) { struct link *l; return (l = &item_of(a)->link) ? 1 : 2; }
int negated(struct link *a) { struct link *l; return !(l = &item_of(a)->link); }
int number(struct link *a) { struct link *l; return (unsigned long) (l = &item_of(a)->link) < 4096; }
int through(struct head *h, struct link *a) { struct link *l; h->first = l = &item_of(a)->link; return h->first ? 1 : 2; }
int in_head(struct head *h, struct link *a) { if ((h->first = &item_of(a)->link)) return 1; return 2; }
int moved(struct link *a) { struct link *l = &item_of(a)->link; return (l += 1) == 0; }
/* a statement expression ending in a local, in a member of another object */
int local(struct link *a) { return ({ struct link *l = &item_of(a)->link; l; }) != 0; }
int member(struct head *h, struct link *a) { return ({ h->first = &item_of(a)->link; h->first; }) ? 1 : 2; }
