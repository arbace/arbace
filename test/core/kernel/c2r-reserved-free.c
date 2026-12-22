/* Queue 887 (after-tag 294; doc/core/SPEC.md §15.3): a TU defining free, external, that counts its calls and frees nothing.
   Linked with its hosted harness (c2r-reserved-free.main.c) it is the program's free: in the TU shape an external definition
   is `#[unsafe(no_mangle)]`, so c2r_rt's release of alloca's blocks, which frees them by the symbol free, would reach this one
   where ci's alloca frees nothing. A reserved identifier of the library (C17 7.1.3) in a hosted program; refused by name:
   c2r-expect: tu/(free) c2r-reserved free defined, a function of external linkage
   Arbace's own, EPL-1.0. */
int tu_frees;

void free(void *p) { tu_frees++; }
