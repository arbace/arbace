/* object-member-assigned.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct link { struct link *next; };
struct item { long key; struct link link; };
struct head { struct link *first; };
int count(struct link *), compared(struct link *), twice(struct link *), chosen(struct link *), negated(struct link *), number(struct link *);
int through(struct head *, struct link *), in_head(struct head *, struct link *), moved(struct link *), local(struct link *), member(struct head *, struct link *);
int main(void)
{
	struct item a = { 1 }, b = { 2 }; struct head h;
	a.link.next = &b.link;
	printf("%d %d %d\n", count(&a.link), count(&b.link), count(0));
	for (int i = 0; i < 3; i++) {
		struct link *l = i == 0 ? &a.link : i == 1 ? 0 : (struct link *) -8L;
		printf("%d %d %d %d %d %d %d %d %d %d\n", compared(l), twice(l), chosen(l), negated(l), number(l), through(&h, l), in_head(&h, l), moved(l), local(l), member(&h, l));
	}
	return 0;
}
