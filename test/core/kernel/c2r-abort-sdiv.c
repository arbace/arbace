/* Queue 883 (875's review, finding 4; doc/core/SPEC.md §15.3): the TU of a pair whose hosted harness (c2r-abort-sdiv.main.c)
   defines abort, external and returning, and divides by this TU's zero: c2r_rt's sdiv, which raises SIGFPE and then calls
   abort by its symbol as `-> !`, would reach the harness's, printed in the TU shape `#[unsafe(no_mangle)]`. A reserved
   identifier of the library (C17 7.1.3) in a hosted program; refused by name, the harness's (c2r-sample reads this line):
   c2r-expect: (abort) c2r-reserved abort defined, a function of external linkage
   Arbace's own, EPL-1.0. */
int tu_zero;

int tu_get(void) { return tu_zero; }
