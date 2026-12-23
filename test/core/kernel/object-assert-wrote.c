/* Item 226's landing, the review of c8b6d83ef (its MEDIUM; the review's rv-written.c, winc): a local written besides its
   initializer is no known value in an assertion's sets. y++ makes gcc's y 9601, so y != 9600 && __builtin_constant_p(k) <= 1
   holds and gcc refuses the unit. c2r cannot know y and refuses by name. The mutant assert-set-written, which takes the load
   of any local as its initializer (y as 9600), folds the assertion away. Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-no-undef: bad */
/* c2r-mutant: assert-set-written */
#define ASSERT_NOT(c) do { extern void bad(void) __attribute__((__error__("bad"))); if (c) bad(); } while (0)
int winc(int a) { int k = 5; k = a; int y = 9600; y++; ASSERT_NOT(y != 9600 && __builtin_constant_p(k) <= 1); return k; }
