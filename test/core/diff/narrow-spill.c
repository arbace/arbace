/* A right cgo program that go1.27.1 compiles wrong on amd64 (bin/narrowspill's header; cgo-unused-1224, from seed 118 of the family unused):
   the wide side of a comparison is spilled over the call of p1_id in two bytes. c-diff --controls asks that its row is "read", by the
   scan and by the unoptimized build, and a difference in four cases. Its line and its functions carry their seed, as gen.py's do.
   When the toolchain's pin moves and the fault is gone, the control fails: take it out. */
#include <stdio.h>
/* seed 1, family kept */
static unsigned short p1_a = 1;
static unsigned long p1_b = 1ul << 63;
static short p1_id(short x) { return x < 0 ? p1_id(x + 1) : x; } /* (recursive: Go inlines no such) */
static __attribute__((noinline)) void p1_show(int less, short z) { printf("1.1 %d %d\n", less, z); }
static __attribute__((noinline)) void p1_main(void) { p1_show(p1_a > p1_b, p1_id(p1_a)); }
int main(void) {
  p1_main();
  return 0;
}
