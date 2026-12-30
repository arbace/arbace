/* object-assert-pointer.c's harness */
#include <stdio.h>
struct node { struct node *next; int v; };
union word { int i; struct node *n; };
int seen(void *p) { return p != 0; }
int through(struct node *), own(int), qualified(const struct node *), united(union word *), fast(struct node *), plain(int), unsure(int);
int main(void) {
  struct node n = { 0, 5 }; union word w = { 7 };
  printf("through %d own %d qualified %d united %d fast %d plain %d unsure %d\n", through(&n), own(6), qualified(&n), united(&w), fast(&n), plain(3), unsure(1));
  return 0;
}
