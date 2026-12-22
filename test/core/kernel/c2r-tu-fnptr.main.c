/* The harness of c2r-tu-fnptr.c (queue 828's fix round): defines what the TU's initializers name, reads the TU's objects.
   Expected: `110 5 5 5`, then `112 102`. Arbace's own, EPL-1.0. */
#include <stdio.h>
int h_val = 5;
int h_fn(int x) { return x + 100; }
extern int *tu_ph;
extern int **tu_pph;
extern int (*tu_fp)(int);
extern int *const tu_tab[2];
int tu_get(void);
int main(void) {
  int a = tu_get();
  printf("%d %d %d %d\n", a, *tu_ph, **tu_pph, *tu_tab[1]);
  h_val = 7;
  a = tu_get();
  printf("%d %d\n", a, tu_fp(2));
  return 0;
}
