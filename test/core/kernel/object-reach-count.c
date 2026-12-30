/* A text the preprocessor has still to count in (doc/core/SPEC.md §15.40): the item left out would take a number of __COUNTER__'s, so the
   text is read whole. Arbace's own, EPL-1.0. */
/* c2r-whole: not a preprocessed text's: __COUNTER__ */
/* c2r-mutant: reach-whole */
static int first(void) { return __COUNTER__; }
int second(void) { return __COUNTER__ + 40; }
