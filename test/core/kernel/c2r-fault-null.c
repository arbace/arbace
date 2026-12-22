/* Queue 887 (after-tag 292; doc/core/SPEC.md §15.5): a call through a null function pointer, no abort defined. ci's run of the
   C faults, "cirun: fault: call of a non-function at 0x0" and status 139; the Rust's c2r_rt::null_call raises SIGSEGV, status
   139 and no fault line (crt's raise ends the run as an exit). The run judge takes a fault by its status and the program's
   standard output, a runner's fault line on ci's side alone no difference: both-fault.
   c2r-run: both-fault
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static void (*hook)(void);

int main(void) {
  printf("before\n");
  hook();
  printf("after\n");
  return 0;
}
