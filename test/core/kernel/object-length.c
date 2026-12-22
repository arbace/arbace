/* K3-D21 (doc/core/SPEC.md §15.20): objects aligned over their type in a section walked as an array: Rust's object is as long as a
   multiple of its alignment, C's may be shorter, so the section's end differs: refused by name. In a plain data section it is
   printed (object-path.c). Arbace's own, EPL-1.0. */
/* c2r-refused: 24 bytes aligned to 32 in the section walked */
/* c2r-mutant: over-length */
struct entry { long a, b, c; };
#define ENTRY __attribute__((used, section("walked"), aligned(32)))
struct entry ENTRY one = {1, 2, 3};
struct entry ENTRY two = {4, 5, 6};
struct entry ENTRY three = {7, 8, 9};
long sum(void) { return one.a + two.b + three.c; }
