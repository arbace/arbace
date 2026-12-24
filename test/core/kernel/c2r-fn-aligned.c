/* c-words-roads-1224: GNU's aligned(N) on a function over 16 bytes (the checker's :dalign), which ci's link gives since c-words-1224
   (arbace.c.build's fn-id; test/c/run/fn-aligned.c, gcc 15.2's answers) and Rust cannot: no attribute of stable Rust aligns a
   function, and rustc and ci place one at 16. c2r printed each without a word, at an address the program tests (g1 % 256 not 0
   under the c2r route); each is refused by name now. So is g5, aligned by a declaration after its definition (the checker's
   late-aligns!, since c-words-1224's 79d071fad7; under CI_WORDS_MUTANT=alignlate it is lost, and c2r printed g5). One aligned to
   16 or less, and one of none, are no concern. Refused c2r-symbol (C2R_FAULT fn-align: printed, these pins fail). Arbace's own,
   EPL-1.0.
   c2r-expect: g1 c2r-symbol the function g1 aligned to 256 bytes: Rust aligns a function to no more than 16
   c2r-expect: g3 c2r-symbol the function g3 aligned to 64 bytes: Rust aligns a function to no more than 16
   c2r-expect: g5 c2r-symbol the function g5 aligned to 128 bytes: Rust aligns a function to no more than 16
   c2r-refused: c2r-symbol */
#include <stdio.h>
typedef int F (void);
__attribute__ ((aligned (256))) int g1 (void) { return 1; }
__attribute__ ((aligned (16))) int g2 (void) { return 2; }
__attribute__ ((aligned (64))) F g3;
int g3 (void) { return 3; }
int g4 (void) { return 4; }
int g5 (void) { return 5; }
extern __typeof (g5) g5 __attribute__ ((aligned (128)));
int main (void)
{
  int bad = 0;
  if ((unsigned long) g1 % 256) bad |= 1;
  if ((unsigned long) g2 % 16) bad |= 2;
  if ((unsigned long) g3 % 64) bad |= 4;
  if ((unsigned long) g5 % 128) bad |= 16;
  if (g1 () + g2 () + g3 () + g4 () + g5 () != 15) bad |= 8;
  if (bad) printf ("c2r-fn-aligned: %d\n", bad);
  return bad;
}
