/* object-bytes-since.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
typedef unsigned long size;
struct box { long weight; char label[16]; int seal; struct box *under; };
struct crate { long weight; char label[16]; };
struct tin { int kind; union { char label[16]; long number; } u; int lid; };
struct cart { struct box *load; struct crate *crate; struct tin *tin; void *any; int n; };
void loaded(struct cart *), in_place(struct cart *), global(void), called(int), either(struct cart *, struct box *), lowest(struct cart *), next_one(struct cart *), any_one(struct cart *), in_front(struct cart *);
void last(struct cart *), in_union(struct cart *), cast(struct cart *), from_there(struct cart *), nailed_next(size), kept_on(size);
static struct box pile[6]; static struct crate crate; static struct tin tin; static long room[64]; static size atleast;
struct box *spare = &pile[3];
struct box *lifted(int k) { return &pile[k]; }
void *nailed(size n) { return room; }
void stuck(void *p) { }
void torn(int n) { printf("torn %d\n", n); }
/* kept_on's is more than gcc's, by the row `wide`: only that it isn't less is told */
void read_out(const char *s, long bytes) { if (atleast) printf("no less: %d\n", (size)bytes >= atleast); else printf("%s: %ld\n", s, bytes); }
int main(void) {
  for (int i = 0; i < 6; i++) sprintf(pile[i].label, i == 4 ? "--%d" : "box %d", i);
  pile[0].under = &pile[2]; pile[2].under = &pile[4]; strcpy(crate.label, "crate"); strcpy(tin.u.label, "tin");
  for (int n = 0; n < 4; n++) {
    struct cart c = { pile, &crate, &tin, &pile[1], n };
    loaded(&c); in_place(&c); global(); called(n); either(&c, &pile[5]); lowest(&c); next_one(&c); any_one(&c);
    last(&c); in_union(&c); cast(&c); from_there(&c);
    c.any = (char *)&pile[2] + 8; in_front(&c);
  }
  for (size n = 0; n < 100; n += 7) { nailed_next(n); if (n > 24) { atleast = 15; kept_on(n); atleast = 0; } }
  return 0;
}
