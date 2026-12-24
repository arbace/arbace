/* A right cgo program that go1.27.1 compiles wrong on amd64 (bin/narrowspill's header; cgo-unused-1224, from seed 118 of the family unused):
   the wide side of less's comparison is spilled over the call of id in two bytes. c-diff --controls asks that its row is the
   compiler's, by the scan and by the unoptimized build. When the toolchain's pin moves and the fault is gone, the control fails: take it out. */
#include <stdio.h>
/* seed 1, family kept */
static unsigned short a = 1;
static unsigned long b = 1ul << 63;
static short id(short x) { return x < 0 ? id(x + 1) : x; } /* (recursive: Go inlines no such) */
static __attribute__((noinline)) void show(int less, short z) { printf("%d %d\n", less, z); }
int main(void) {
  show(a > b, id(a));
  return 0;
}
