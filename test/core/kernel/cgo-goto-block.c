/* CR4b's goto into a block (doc/core/SPEC.md §14.4, CR4b-Q20; queue task 822), a program of bin/core-kernel cgo-sample: each
   run must equal ci's. Go's goto cannot enter a block; C's can. The census's next machine class over C's torture lists after
   the frame builtins (:goto-into-block, 17 functions, 16 by it alone). The raiser opens each if's or plain block between the
   label and the innermost statement list enclosing both into that list (cgo.ae's flatten-into-blocks): `if (e) A else B` as
   `if !e { goto else }`, A, `goto end`, `else:`, B, `end:`. A switch's block on the way stays machine (into_switch; a loop's
   body, cgo-goto-loop.c, CR4b-Q21). The torture tests' shapes: 20030909-1 (into else blocks), pr17078-1 (into if (0)'s body),
   pr43269 (back into an if's body from a loop). Machine before 822 (census :goto-into-block), plain after but into_switch.
   The raiser's fault open-else (cgo-controls: the opened then falling into its else) breaks it. */
#include <stdio.h>

static int trace;

static void note(int x) { trace = trace * 10 + x; }

/* into an else block, then into a nested else (20030909-1) */
static int into_else(int x, int y) {
  int r = 0;
  if (x == y)
    goto a;
  else {
    r += 1;
  a:
    r += 10;
    if (x == y)
      goto b;
    else {
      r += 100;
    b:
      r += 1000;
    }
  }
  return r;
}

/* into a dead branch (pr17078-1) */
static int into_dead(void) {
  int i = 1;
  goto useless;
  if (0) {
  useless:
    i = 0;
  } else
    i = 2;
  return i;
}

/* back into an if's body from a loop (pr43269) */
static int back_in(int b) {
  int n = 0, k;
  if (b) {
  again:
    n += 5;
  }
  for (k = 0; k < 3; k++) {
    if (n > 7)
      return n * 10 + k;
    n += 1;
    goto again;
  }
  return -1;
}

/* into a plain block and into an if of no else, its condition evaluated once */
static int into_plain(int x) {
  int r = 0;
  if (x > 3)
    goto in_block;
  r += 1;
  {
    r += 2;
  in_block:
    r += 4;
  }
  if ((note(x), x) > 5) {
    r += 8;
  in_then:
    r += 16;
  }
  if (r < 40 && x == 0) {
    x = 9;
    goto in_then;
  }
  return r;
}

/* a label in an if inside a loop, its goto in the same loop body */
static int in_loop_body(int n) {
  int i, s = 0;
  for (i = 0; i < n; i++) {
    if (i & 1)
      goto odd;
    s += 1;
    if (i > 100) {
    odd:
      s += 10;
    }
  }
  return s;
}

/* into a switch's block: stays machine */
static int into_switch(int n) {
  int s = 0;
  if (n > 5)
    goto mid;
  switch (n) {
  case 1:
    s += 1;
  mid:
    s += 10;
    break;
  default:
    s += 100;
  }
  return s;
}

int main(void) {
  printf("into_else %d %d\n", into_else(1, 1), into_else(1, 2));
  printf("into_dead %d back_in %d %d\n", into_dead(), back_in(0), back_in(1));
  printf("into_plain %d %d %d %d trace %d\n", into_plain(0), into_plain(4), into_plain(6), into_plain(2), trace);
  printf("in_loop_body %d into_switch %d %d %d\n", in_loop_body(5), into_switch(1), into_switch(2), into_switch(7));
  return 0;
}
