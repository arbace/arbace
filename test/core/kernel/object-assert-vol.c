/* Item 226's fix round (F10, ruled; doc/core/SPEC.md §15.20, K3-D27): a volatile local is never a constant, since its read is an
   access (gcc refuses this unit at any -O). c2r refuses it by name. Its mutants: assert-fold-volatile, where the local is taken
   as a constant, and assert-undecided, where the call is printed and bad left undefined. Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-no-undef: bad */
/* c2r-mutant: assert-fold-volatile */
/* c2r-mutant: assert-undecided */
#define ASSERT(c) do { __attribute__((__noreturn__)) extern void bad(void) __attribute__((__error__("bad"))); if (!(c)) bad(); } while (0)
int vol(void) { volatile int k = 5; ASSERT(__builtin_constant_p(k)); return k; }
