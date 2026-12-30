/* Item 226's fix round (F10, ruled; doc/core/SPEC.md §15.20, K3-D27): an expression that divides by zero is no constant (gcc's
   __builtin_constant_p of 5 / z is 0 with z a zero local, and gcc refuses the unit). A division or a remainder counts as one
   only by a nonzero literal. c2r refuses it by name. Its mutant assert-fold-divz takes it as a constant. Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-no-undef: bad */
/* c2r-mutant: assert-fold-divz */
/* c2r-gcc-refuses: call to 'bad' declared with attribute error: bad */
void bad(void) __attribute__((__error__("bad")));
#define ASSERT(c) if (!(c)) bad()
int divz(void) { int z = 0; ASSERT(__builtin_constant_p(5 / z)); return 1; }
