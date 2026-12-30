/* kread-1226 (doc/core/SPEC.md §15.19): a static function `used` that nothing of its unit names. gcc keeps it, for a section's walker or
   a debugger's eye; c2r left it out without a word. Rust has no such attribute for a function: an empty item of the assembler names it.
   The harness reads the function out of its section, which holds nothing else, and calls it; one not used and never called is
   in neither object. */
/* c2r-mutant: fn-used */
/* c2r-no-text: never_kept */
int calls;
static int helper(int x) { return x * 3; }
static __attribute__((used, noinline, section("desk_text"))) int kept(int x) { calls++; return helper(x) + 1; }
static int never_kept(int x) { return x; }
int twice(int x) { return 2 * x; }
