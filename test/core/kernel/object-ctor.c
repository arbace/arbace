/* K3 (doc/core/SPEC.md §15.20): a constructor nothing names, which c2r dropped without a word: refused by name; since item 226
   (§15.22) built, its entry a #[used] static in .init_array, which the object's link keeps and musl's start code runs. Its harness
   prints what it did. Arbace's own, EPL-1.0. */
/* c2r-text: #[unsafe(link_section = ".init_array")] */
/* c2r-mutant: constructor */
static int ready = 1;
static __attribute__((constructor)) void before(void) { ready = 7; }
int is_ready(void) { return ready; }
