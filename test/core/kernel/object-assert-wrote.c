/* Item 226's landing, the review of c8b6d83ef (its MEDIUM; the review's rv-written.c, winc): a local written besides its
   initializer is no known value in an assertion's sets. y++ makes gcc's y 41, so the condition
   holds and gcc refuses the unit. c2r cannot know y and refuses by name. The mutant assert-set-written, which takes the load
   of any local as its initializer (y as 40), folds the assertion away. Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-no-undef: bad */
/* c2r-mutant: assert-set-written */
/* c2r-gcc-refuses: call to 'bad' declared with attribute error: bad */
void bad(void) __attribute__((__error__("bad")));
int winc(int a) { int k = 5; k = a; int y = 40; y++; if (__builtin_constant_p(k) < 2 && y != 40) bad(); return k; }
