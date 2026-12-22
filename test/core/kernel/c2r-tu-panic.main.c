/* The harness of c2r-tu-panic.c (queue 831): the kernel's panic() as a stand-in, writing its argument to standard error and
   aborting; a Rust panic of the TU (its __builtin_abort, the kernel profile's panic) reaches it through the demo's panic
   handler, whose argument names it (`c2r: a Rust panic`). ci's run aborts in the TU, the Rust's in the stand-in: both
   fault alike (c2r-both-fault), and the handler judge finds the stand-in's line in the Rust run's standard error.
   Expected: `7 16`, then an abort. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdlib.h>
int tu_checked(int x);
int tu_verify(int x);
__attribute__((noreturn)) void panic(const char *msg) {
  fprintf(stderr, "stand-in panic: %s\n", msg);
  abort();
}
int main(void) {
  printf("%d %d\n", tu_checked(2) + 1, tu_verify(5));
  fflush(stdout);
  return tu_checked(-1);
}
