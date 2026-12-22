/* K2's c2r, GNU's nested functions (doc/core/SPEC.md §15.3; 768b's review of queue 753, its probe n04): a capturing nested function's
   address returned by its owner and called after it returned (M1; undefined in GNU C, the trampoline on a dead stack: ci
   prints a stale frame's values): refused c2r-nested, a frame outliving its activation; since 777's M5 (§15.3) its class
   c2r-escape (item 482's pin, the class c2r gives).
   c2r-refused: c2r-escape
   Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef int (*fn_t)(void);
static fn_t mk(int v) {
  int x = v;
  int get(void) { return x; }
  return get;
}
int main(void) {
  fn_t a = mk(1);
  fn_t b = mk(2);
  printf("escape %d %d\n", a(), b());
  return 0;
}
