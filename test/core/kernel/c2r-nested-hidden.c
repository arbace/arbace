/* 864-D5 as the user ruled it (2026-12-21; queue 887's fix round, the non-author review's finding 3): a GNU nested function
   hidden in an inner block by its owner's local of the same name, valid GNU C, fails only Rust's one item a name (rustc's
   E0618, 777's M6): not yet, until c2r renames it, never c2r-nested. Expected (gcc, ci): "12", status 0.
   c2r-expect: g not-yet shape: the nested function g's name defined twice
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static int f(void) {
  int g(void) { return 7; }
  int r = g();
  {
    int g = 5;
    r += g;
  }
  return r;
}

int main(void) {
  printf("%d\n", f());
  return 0;
}
