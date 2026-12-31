/* Two GNU nested functions of one name in different enclosing functions are valid GNU C and fail only Rust's one item a name
   (rustc's E0428). A rename would translate them, so they are "not yet", until c2r renames them, and never c2r-nested, the class
   of the shapes that can't be translated. Expected (gcc, ci): "1 2", status 0.
   c2r-expect: bar not-yet shape: the nested function bar's name defined twice
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static int f(void) {
  int bar(void) { return 1; }
  return bar();
}

static int g(void) {
  int bar(void) { return 2; }
  return bar();
}

int main(void) {
  printf("%d %d\n", f(), g());
  return 0;
}
