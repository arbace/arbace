/* K2's c2r, C names in c2r's own prefix (doc/core/SPEC.md §15.1; 777's M1, queue 767): every name c2r makes is c2r_-prefixed
   (a temporary c2r_a1, alloca's c2r_mark and c2r_r, a renamed local c2r_l_NAME) and a C name c2r_X is printed c2r_c_c2r_X, so
   none captures another. Each shape: a local c2r_l_g beside a local g renamed for the static g (777's t21: 202 against
   1002), a static c2r_l_g (t22: 4 against 52), a local c2r_mark in a function calling alloca (t25: the Rust run faulted),
   and a local a1 that c2r's argument binding named a1 captured (f(a1, g()) printed { let a1 = g(); f(a1, a1) }).
   And two names of C that one escape made one (rust-name's `_` after self: self and self_ were both self_, and Rust's
   shadowing is legal, so the loss was silent: 4 4 for gcc's 2 3, and f(1) 1 for 4): the word's whole family now gets one more.
   Control names-suffix. Arbace's own, EPL-1.0. */
#include <stdio.h>

int g = 1;
int c2r_l_g = 50;
static int k;

static int pre(void) { int c2r_l_g = 10; int g = 2; return c2r_l_g * 100 + g; }
static int glob(void) { int g = 2; return g + c2r_l_g; }

static int mark(int n) {
  int c2r_mark = n;
  int *b = __builtin_alloca(sizeof(int));
  *b = c2r_mark * 2;
  return *b + c2r_mark;
}

static int next(void) { return ++k; }
static int pair(int a, int b) { return a * 10 + b; }

static int inner(int self) { { int self_ = 2; self_++; self += self_; } return self; }

int main(void) {
  int s = 0;
  for (int i = 0; i < 100; i++) s += mark(i);
  int a1 = 7;
  int t1 = pair(a1, next());
  printf("names %d %d %d %d %d\n", pre(), glob(), s, t1, a1);
  int self = 1, self_ = 2;
  self++; self_++;
  printf("self %d %d %d\n", self, self_, inner(1));
  return 0;
}
