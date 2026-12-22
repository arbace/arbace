/* 864-D5 as the user ruled it (2026-12-21; queue 887's fix round, the non-author review's finding 3): two GNU nested functions
   of one name in different enclosing functions, valid GNU C, fail only Rust's one item a name (rustc's E0428): not yet, until
   c2r renames them, never c2r-nested (a shape that cannot be translated). Expected (gcc, ci): "1 2", status 0.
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
