/* The tracer's options (doc/core/SPEC.md §15.64): the unit is read and printed with them, and its row names what the Rust lacks beside gcc's object,
   the call of __fentry__ at each function's entry and its address in __mcount_loc. Judged against gcc's object of this file, built with the same
   options, linked with object-tracer.main.c, whose __fentry__ returns. Arbace's own, EPL-1.0. */
/* c2r-flags: -pg -mfentry -mrecord-mcount */
/* c2r-options: -pg -mfentry -mrecord-mcount */
/* c2r-mutant: tracer-silent */
static int seen;
int note(int n) { seen += n; return seen; }
__attribute__((no_instrument_function)) int quiet(int n) { return seen * n; }
