/* As object-tracer.c, of a unit whose functions are notrace or always inlined: gcc's object has no call of __fentry__ (nothing defines it here), so
   the Rust lacks nothing of these options and the row names none (doc/core/SPEC.md §15.64). Arbace's own, EPL-1.0. */
/* c2r-flags: -pg -mfentry -mrecord-mcount */
/* c2r-options: - */
/* c2r-mutant: tracer-all */
static inline __attribute__((always_inline)) int twice(int n) { return 2 * n; }
__attribute__((no_instrument_function)) int quiet(int n) { return twice(n) + 1; }
