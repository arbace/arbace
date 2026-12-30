/* Item 226's landing (doc/core/SPEC.md §15.20, K3-D27): an assertion whose condition is true for every answer of
   __builtin_constant_p, so the call of the error function stays whatever gcc folds and gcc refuses the unit. c2r refuses it by
   name. Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion that fails for every answer */
/* c2r-no-undef: bad */
/* c2r-mutant: assert-undecided */
/* c2r-gcc-refuses: call to 'bad' declared with attribute error: bad */
void bad(void) __attribute__((__error__("bad")));
#define ASSERT(c) if (!(c)) bad()
int fails(int a) { int k = 5; k = a; ASSERT(0 && __builtin_constant_p(k)); return k; }
