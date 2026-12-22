/* Queue 883 (875's review, finding 4; doc/core/SPEC.md §15.3): a TU defining abort, external and returning, as a kernel may.
   Linked with its hosted harness (c2r-abort-null.main.c) it is the program's abort: in the TU shape an external definition is
   `#[unsafe(no_mangle)]`, so c2r_rt's null_call, `-> !`, which raises SIGSEGV and then calls abort by its symbol, would reach
   this one and return. A reserved identifier of the library (C17 7.1.3) in a hosted program; refused by name:
   c2r-expect: tu/(abort) c2r-reserved abort defined, a function of external linkage
   Arbace's own, EPL-1.0. */
int tu_aborts;

void abort(void) { tu_aborts++; }
