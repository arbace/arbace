/* K3 (doc/core/SPEC.md §15.20): a constructor nothing names, which c2r dropped without a word: refused by name. Its harness prints what
   it did. Arbace's own, EPL-1.0. */
/* c2r-refused: its attribute constructor */
/* c2r-mutant: constructor */
static int ready = 1;
static __attribute__((constructor)) void before(void) { ready = 7; }
int is_ready(void) { return ready; }
