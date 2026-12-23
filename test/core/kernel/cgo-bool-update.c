/* A _Bool's compound assignment, ++ and -- store value != 0, not the value's low byte (core-diff-1223, SPEC §50): a parameter's, a
   static's, a member's, a bit-field's, a pointer's, an _Atomic one's; and a static's initializer an address (c2r refuses these two by name). Fault
   bool-byte. */
#include <stdio.h>
static _Bool gb;
static struct { _Bool m; _Bool b : 1; } gs;
static _Bool address = &gb;
static _Atomic _Bool at;

static int mul(_Bool v, int n) { v *= n; return v; }
static int add(_Bool v, int n) { v += n; return v; }
static int bits(_Bool v, int n) { v |= n; v <<= 3; return v; }
static int half(_Bool v) { v *= 0.5; return v; }
static int steps(_Bool v) { int a = v++, b = v--, c = --v; ++v; ++v; return a * 1000 + b * 100 + c * 10 + v; }
static int through(_Bool *p) { *p += 255; int a = *p; *p -= 1; return a * 10 + *p; }

int main(void) {
  _Bool l = 1;
  printf("%d %d %d %d %d\n", mul(1, 6), mul(1, 256), add(1, 1), bits(0, 4), half(1));
  printf("%d %d %d\n", steps(1), steps(0), through(&l));
  gb = 1; gb += 5; printf("%d", gb);
  gb ^= 7; printf(" %d", gb);
  gb--; printf(" %d", gb);
  --gb; printf(" %d\n", gb);
  gs.m = 1; gs.m *= 512; gs.b |= 2; printf("%d %d", gs.m, gs.b);
  gs.b++; gs.m--; printf(" %d %d\n", gs.m, gs.b);
  at = add(0, 256) * 512; printf("%d", at); at = 0; at += 256; printf(" %d", at); at++; printf(" %d %d\n", at, address);
  return 0;
}
