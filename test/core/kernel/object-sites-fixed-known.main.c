/* The harness of object-sites-fixed-known.c. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct card { short room; char kind, key[8], rest[]; };
struct deck { int n; struct card *top; };
extern int punches; int find(struct deck *, int);
int notches(const char *key, unsigned long n) { int deep = 0; while (n--) deep += key[n]; return deep; }
int main(void) {
  struct card a = { 17, 3, { 9 } }, b = { 17, 3, { 8, 2 } }, c = { 18, 3, { 9, 9, 9 } }, e = { 17, 4 };
  struct deck d = { 1, 0 }; printf("%d", find(&d, 9)); d.top = &a; printf(" %d", find(&d, 9)); d.top = &b; printf(" %d", find(&d, 9));
  d.top = &c; printf(" %d", find(&d, 9)); d.top = &e; printf(" %d %d\n", find(&d, 9), punches); return 0; }
