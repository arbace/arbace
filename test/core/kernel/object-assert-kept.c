/* Item 226's fix round (F10, ruled; doc/core/SPEC.md §15.20, K3-D27): assertions c2r cannot decide, refused by name. In later,
   the local is written after the assertion, which K3-D27's "never written" excludes (gcc -O1 folds it: the read comes before
   the write). In stored, the answer is stored and the error function is declared inside the then-block, which is not the
   assertion's shape. Without the refusal, the object would leave bad and bad2 undefined (the mutant assert-undecided).
   Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-no-undef: bad */
/* c2r-no-undef: bad2 */
/* c2r-mutant: assert-undecided */
#define ASSERT(c) do { __attribute__((__noreturn__)) extern void bad(void) __attribute__((__error__("bad"))); if (!(c)) bad(); } while (0)
int later(void) { int k = 5; ASSERT(__builtin_constant_p(k)); k++; return k; }
int stored(void) { int k = 5; int c; if (!(c = __builtin_constant_p(k))) { extern void bad2(void) __attribute__((__error__("bad2"))); bad2(); } return c; }
