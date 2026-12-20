/* GNU's __label__ and a block's typedef taken plain (doc/core/SPEC.md §14.13, CR4b-Q28; queue task 863), a program of
   bin/core-kernel cgo-sample: each run must equal ci's. A declaration of labels local to a block emits nothing; cstruct keeps
   it as its C form (core.form), the one cause of the census's 12 functions :unraised before. Plain when the labels are the
   function's own; machine by name, :local-label, when a nested function jumps to the enclosing one's label (outer). Two blocks
   labelling one name are :local-label too, and no fixture: cf2g's Go of such a function labels it twice (gc refuses it, the
   raiser aside). */
#include <stdio.h>

/* 980526-1's shape: labels as values, declared */
static int table(int x) {
  __label__ one, two;
  static void *const jump[2] = {&&one, &&two};
  goto *jump[x];
one:
  return 10;
two:
  return 20;
}

static int looped(int n) {
  __label__ again, done;
  typedef int count;
  typedef struct { count a, b; } pair;
  pair p = {n, 0};
again:
  if (p.a <= 0)
    goto done;
  p.b += p.a--;
  goto again;
done:
  return p.b;
}

static int outer(int n) {
  __label__ found;
  int hit = 0;
  void look(int k) {
    if (k == n)
      goto found;
  }
  for (hit = 0; hit < 9; hit++)
    look(hit);
  return -1;
found:
  return hit;
}

int main(void) {
  printf("%d %d %d\n", table(0), table(1), looped(4));
  printf("%d\n", outer(6));
  return 0;
}
