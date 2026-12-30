#include <stdio.h>
struct link { struct link *next; };
struct in { int pad; struct link deep; };
struct item { long key; struct link link; struct in in; struct link row[3]; };
int steps(struct link *, long), truth(struct link *), by_local(struct link *), deep(struct link *), row(struct link *), given(struct link *), back(struct link *), number(struct link *);
int at(struct link *, int);
struct far { int k; struct in deep; };
void put(struct far *, struct in **);
struct head { struct link *first; int n; };
int stored(struct head *, struct link *), global(struct link *), in_array(struct link *), by_address(struct link *), begun(struct link *);
int main(void) {
  struct item a = { 1 };
  printf("%d %d %d %d\n", steps((struct link *) 120L, 24), steps((struct link *) -64L, -8), steps((struct link *) 120L, 64), steps(0, 24));
  for (int i = 0; i < 2; i++) { struct link *l = i ? 0 : &a.link; printf("%d %d %d %d %d %d %d %d\n", truth(l), by_local(l), deep(l), row(l), given(l), back(l), number(l), at(l, 2)); }
  printf("%d\n", number((struct link *) -5L));
  { struct far f; struct in *d; put(&f, &d); printf("%d\n", d == &f.deep); }
  for (int i = 0; i < 2; i++) { struct head h; struct link *l = i ? 0 : &a.link; printf("%d %d %d %d %d\n", stored(&h, l), global(l), in_array(l), by_address(l), begun(l)); }
  return 0;
}
