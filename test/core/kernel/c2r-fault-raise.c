/* Queue 887's fix round (the non-author review's finding 2, its probe f1; doc/core/SPEC.md §15.17 887-D1): the C program raises
   SIGSEGV itself after one line, so ci's run ends 139 with no fault line, and so does the Rust's (libc's raise on both sides):
   both-fault. Raised with C2R_FAULT=static-write (c2r-controls' static-write@raise: the static's write dropped) the Rust reads
   through the null static and faults on the load, cirun's fault line on the Rust's side alone: the run judge must say
   differs, since only the Rust's side may lack the line (c2r_same).
   c2r-run: both-fault
   Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <signal.h>

static int *gp;

int main(void) {
  int x = 5;
  gp = &x;
  printf("a\n");
  if (*gp == 5) raise(SIGSEGV);
  printf("b\n");
  return 0;
}
