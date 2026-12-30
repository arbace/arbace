/* object-opaque's calls */
int printf(const char *, ...);
struct link { struct link *next, *prev; };
struct odd { char a; struct { unsigned b; } __attribute__((aligned(16))); long c; struct link l; } __attribute__((packed, aligned(8)));
struct wide { long x __attribute__((aligned(16))); };
struct tight { char c; struct wide w; } __attribute__((packed));
struct outer { int n; struct odd o; int last; };
struct skew { char c; struct tight t; int last; };
struct few { struct odd *first; struct odd two[2]; };
extern struct odd odds[3]; extern struct outer outer; extern struct skew skew;
int null(int), gripped(struct tight *), ends(struct outer *), skewed(struct skew *), member(struct odd *), local(int), taken(struct skew);
struct odd *same(struct odd *), *item(struct link *), *inner(struct outer *), *head(struct few *), *step(struct odd *, int), *element(struct few *);
unsigned long size(void); struct outer *next(struct outer *); void shown(struct odd *), copied(struct odd *, struct odd *);
struct link *item_of_member(struct odd *); long by_value(struct odd), gap(struct odd *, struct odd *), field(struct outer *), tight_first(struct tight *);
void whole(struct outer *, struct outer *), set_all(struct few *);
void note(long v) { printf(" n%ld", v); }
struct odd *give(struct odd *p) { return p; }
struct tight *grip(struct tight *p) { return p; }
int main(void) {
  struct outer two[2] = { outer, outer }; struct few few = { odds, { odds[1], odds[2] } };
  printf("%d %d %d %lu\n", null(1), same(odds + 1) == odds + 1, gripped(&skew.t), size());
  printf("%d %d\n", item(&odds[2].l) == odds + 2, item(item_of_member(odds + 1)) == odds + 1);
  printf("%d %d %d %d %d\n", ends(two), inner(two) == &two[0].o, next(two) == two + 1, skewed(&skew), head(&few) == odds);
  shown(odds + 1); copied(odds, odds + 2); shown(odds);
  printf("\n%d %ld %d %d %ld %ld\n", member(odds), by_value(odds[1]), local(3), step(odds, 2) == odds + 2, gap(odds + 2, odds), field(two));
  two[1].n = 77; two[1].o.c = 78; whole(two, two + 1);
  printf("%d %ld %d %ld %d\n", two[0].n, two[0].o.c, element(&few) == &few.two[1], tight_first(&skew.t), taken(skew));
  set_all(&few); printf("%d %ld\n", head(&few) == &few.two[1], few.two[0].c);
  return 0;
}
