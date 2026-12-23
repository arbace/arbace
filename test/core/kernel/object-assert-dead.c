/* Item 226's landing, the review of c8b6d83ef (its LOW 3; the review's rv-dead.c): an assertion true for every answer of
   __builtin_constant_p, inside `if (0) { ... }`. gcc removes the block and compiles the unit. c2r does not remove it, so it
   refuses the function, and the reason now says so instead of claiming gcc refuses the unit.
   The mutant assert-undecided, which prints it, is no control here: rustc's optimizer removes the call as gcc's does and the two
   objects are equal (the landing's judge, 2026-12-22); the refusal is the careful side. Arbace's own, EPL-1.0. */
/* c2r-refused: unless its optimizer removes the block around it */
/* c2r-no-undef: bad */
#define ASSERT_NOT(c) do { extern void bad(void) __attribute__((__error__("bad"))); if (c) bad(); } while (0)
int dead(int a) { int k = 5; k = a; if (0) { ASSERT_NOT(1 || __builtin_constant_p(k)); } return k; }
