/* Our own writing. */
#include <stdio.h>
struct horse { int legs, wins; struct horse *next; };
static int made;
int calls(int n) { made += n; return made; }
#define EACH(X) X(on_turf) X(on_foal) X(on_next) X(doubled) X(ridden) X(after) X(wet) X(won) X(level) X(shod) X(either)
#define TELL(f) long f(int, unsigned, struct horse *, int *);
EACH(TELL)
long climbs(int);
int main(void) {
  struct horse a = { 4, 2, 0 }, b = { 3, 7, &a }; int t[2] = { 12, 9 }, u[2] = { 0, 40 };
#define RUN(f) { made = 0; long p = f(3, 4, &a, t), q = f(8, 3, &b, u); printf("%ld %ld %d\n", p, q, made); }
  EACH(RUN)
  made = 0; printf("%ld %ld\n", climbs(2), climbs(-9));
  return 0;
}
