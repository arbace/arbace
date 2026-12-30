/* Item 226's fix round (F10, ruled; doc/core/SPEC.md §15.20, K3-D27): a volatile local is never a constant, since its read is an
   access (gcc refuses this unit at any -O). c2r refuses it by name. Its mutant: assert-undecided, where the call is printed and bad
   left undefined. (assert-fold-volatile, where the local is taken as a constant, no longer prints this unit: a local set once has a
   number only by the proof of gcc's own object, §15.56, and there is none of a unit gcc refuses. Its control is
   object-assert-pointer's.) Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion that fails */
/* c2r-no-undef: bad */
/* c2r-mutant: assert-undecided */
/* c2r-gcc-refuses: call to 'bad' declared with attribute error: bad */
void bad(void) __attribute__((__error__("bad")));
#define ASSERT(c) if (!(c)) bad()
int vol(void) { volatile int k = 5; ASSERT(__builtin_constant_p(k)); return k; }
