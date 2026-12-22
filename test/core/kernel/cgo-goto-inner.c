/* A goto into a loop's body inside an outer loop (doc/core/SPEC.md §14.4, CR4b-Q21; queue 822's review L4), a program of
   bin/core-kernel cgo-sample: each run must equal ci's. The opened loop stands in the outer for's body, so its own break
   must be a goto out of it: the raiser's fault open-loop (cgo-controls: an opened loop's breaks kept) then breaks the outer
   for instead, which Go accepts, and the run against ci's refuses it (cgo-goto-loop.c's opened loops stand in no Go loop:
   goi's checker refuses the fault there, a break outside a loop). */
#include <stdio.h>

static int nested_open(int n) {
  int s = 0, k, j;
  for (k = 0; k < n; k++) {
    j = 0;
    if (k == 1)
      goto inner;
    while (j < 4) {
      s += 1;
    inner:
      if (j == 2)
        break;
      s += 10;
      j++;
    }
    s += 100;
  }
  return s * 10 + k;
}

/* the same in a do-while's body, a continue of the opened loop beside its break */
static int nested_do(int n) {
  int s = 0, j;
  do {
    j = n;
    if (n & 1)
      goto mid;
    for (; j < 6; j++) {
      if (j == 4)
        continue;
    mid:
      if (j == 5)
        break;
      s += j;
    }
    s += 1000;
  } while (--n > 0);
  return s;
}

int main(void) {
  printf("nested_open %d %d nested_do %d %d\n", nested_open(3), nested_open(1), nested_do(3), nested_do(4));
  return 0;
}
