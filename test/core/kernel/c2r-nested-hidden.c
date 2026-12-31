/* A GNU nested function hidden in an inner block by its owner's local of the same name is valid GNU C and fails only Rust's
   one item a name (rustc's E0618). A rename would translate it, so it is "not yet", until c2r renames it, and never c2r-nested,
   the class of the shapes that can't be translated. Expected (gcc, ci): "12", status 0.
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
