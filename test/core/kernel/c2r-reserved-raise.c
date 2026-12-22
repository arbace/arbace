/* Queue 887 (after-tag 294; doc/core/SPEC.md §15.3): a TU defining raise, external and returning 0. Linked with its hosted
   harness (c2r-reserved-raise.main.c) it is the program's raise: in the TU shape an external definition is
   `#[unsafe(no_mangle)]`, so c2r_rt's null_call, which raises SIGSEGV by the symbol raise and then calls abort, would get 0
   from this one and abort (134) where ci's run faults (139). A reserved identifier of the library (C17 7.1.3) in a hosted
   program; refused by name:
   c2r-expect: tu/(raise) c2r-reserved raise defined, a function of external linkage
   Arbace's own, EPL-1.0. */
int raise(int s) { return 0; }
