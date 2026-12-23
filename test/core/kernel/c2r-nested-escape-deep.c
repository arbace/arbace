/* Item 226's fix round (the review's note on escapes, c2r.ae): a capturing nested function's address carried through ten locals,
   each assigned before the one it reads in the loop's text, into a global, then called after its owner returned (undefined in
   GNU C, as c2r-nested-escape.c). Each of escapes' passes follows one such hop backwards, so the old cap of 8 passes missed the
   store and printed the program. escapes now runs until nothing changes (fault `escapes-cap`: the old cap).
   c2r-refused: c2r-escape
   Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef int (*fn_t)(void);
static fn_t kept;
static void mk(int v) {
  int x = v;
  int get(void) { return x; }
  fn_t a1 = 0, a2 = 0, a3 = 0, a4 = 0, a5 = 0, a6 = 0, a7 = 0, a8 = 0, a9 = 0, a10 = 0, a11 = 0;
  for (int i = 0; i < 12; i++) {
    a11 = a10; a10 = a9; a9 = a8; a8 = a7; a7 = a6; a6 = a5; a5 = a4; a4 = a3; a3 = a2; a2 = a1; a1 = get;
  }
  kept = a11;
}
int main(void) {
  mk(7);
  printf("escape %d\n", kept());
  return 0;
}
