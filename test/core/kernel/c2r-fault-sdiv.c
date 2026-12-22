/* Queue 887 (after-tag 292; doc/core/SPEC.md §15.5): a division by zero, no abort defined. ci's run of the C faults, "cirun:
   fault: integer division by zero" and status 136; the Rust's c2r_rt::sdiv raises SIGFPE, status 136 and no fault line. The
   run judge takes a fault by its status and the program's standard output: both-fault.
   c2r-run: both-fault
   Arbace's own, EPL-1.0. */
#include <stdio.h>

int zero;

int main(void) {
  int a = 7;
  printf("%d\n", a + 1);
  printf("%d\n", a / zero);
  return 0;
}
