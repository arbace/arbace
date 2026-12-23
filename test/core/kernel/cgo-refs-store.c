// cgo's reference rungs through a units' store (doc/core/SPEC.md §15.7.3, §39.6): set's parameter is declined in the raise's
// round (a union's member is no Go place: ref-address), get's printed. A round with printed parameters goes past the store: its
// declines are kept in the round's own atoms, which an entry taken from the store would not replay. Raised with no store, then
// cold and warm with one, the three print the same.
#include <stdio.h>

union u { int i; float f; };
struct pt { int x, y; };

static void set(int *p) { *p = 7; }
static int get(const struct pt *q) { return q->x * 10 + q->y; }
static void bump(int *p) { ++*p; }

int main(void) {
  union u v = { 0 };
  struct pt s = { 3, 4 };
  int k = 1;
  set(&v.i);
  bump(&k);
  printf("%d %d %d\n", v.i, get(&s), k);
  return 0;
}
