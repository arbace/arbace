/* Item 226's fix round (F10, ruled; doc/core/SPEC.md §15.20, K3-D27): a local written before the assertion is no constant to
   gcc -O1 (k = a), so gcc refuses this unit. c2r refuses it by name. Its mutant assert-fold-written takes any local's
   initializer as its value (the review's MB); assert-set-one takes the undecided answer {0, 1} as 1 (the landing's cure, e820.c).
   Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-no-undef: bad */
/* c2r-mutant: assert-fold-written */
/* c2r-mutant: assert-set-one */
#define ASSERT(c) do { __attribute__((__noreturn__)) extern void bad(void) __attribute__((__error__("bad"))); if (!(c)) bad(); } while (0)
int written(int a) { int k = 5; k = a; ASSERT(__builtin_constant_p(k)); return k; }
