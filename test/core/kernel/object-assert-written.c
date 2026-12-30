/* Item 226's fix round (F10, ruled; doc/core/SPEC.md §15.20, K3-D27): a local written before the assertion on one of two ways
   is no constant to gcc -O1 (k = a), so gcc refuses this unit. c2r refuses it by name. Under assert-undecided the call is
   printed and bad left undefined.
   Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-no-undef: bad */
/* c2r-mutant: assert-undecided */
/* c2r-gcc-refuses: call to 'bad' declared with attribute error: bad */
void bad(void) __attribute__((__error__("bad")));
#define ASSERT(c) if (!(c)) bad()
int written(int a) { int k = 5; if (a > 3) k = a; ASSERT(__builtin_constant_p(k)); return k; }
