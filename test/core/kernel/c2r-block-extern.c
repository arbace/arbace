/* K2's c2r, a block-scope extern object (doc/core/SPEC.md §15.3; 777's H1, queue 767): `extern int g;` in a block declares
   no object of the block's but names the file-scope g (C23 6.2.2), so its uses are the static's and no `let` is printed (it
   was a fresh local set to 0: text 6 100 against ci's text 106 105). Each shape: at a function's top, in an inner block
   written, in a loop's body, beside a local that shadows the global in the enclosing block, and in main (777's t15b, t15,
   t15c, t20). Arbace's own, EPL-1.0. */
#include <stdio.h>

int g = 100;
int total = 3;

static int top(void) { extern int g; g += 5; return g + 1; }

static int inner(void) { int s = 1; { extern int g; s += g; g = 7; } return s; }

static void add(int n) { for (int i = 0; i < n; i++) { extern int total; total += i; } }

static int shadow(void) {
  int g = 2;
  int s = g;
  { extern int g; s += g; }
  { int g = 30; s += g; }
  return s + g;
}

int main(void) {
  int r = top();
  printf("top %d %d\n", r, g);
  printf("inner %d %d\n", inner(), g);
  add(5);
  printf("loop %d\n", total);
  printf("shadow %d\n", shadow());
  { extern int total; total *= 2; }
  printf("main %d\n", total);
  return 0;
}
