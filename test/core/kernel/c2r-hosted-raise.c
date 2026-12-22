/* Queue 887's fix round (the non-author review's finding 1, its probe h2; doc/core/SPEC.md §15.3): a whole program (the hosted
   shape) defining its own raise and calling it; c2r_rt's own raise (null_call, sdiv) would reach musl's, the program's being a
   private Rust item, so reserved-lib does not refuse it: it translates and runs as ci runs it ("raise 11", "after", status 0).
   c2r-run: equal
   Arbace's own, EPL-1.0. */
#include <stdio.h>
int raise(int sig) { printf("raise %d\n", sig); return 0; }
int main(void) { raise(11); printf("after\n"); return 0; }
