/* K3-S6's harder shims, item 356 (doc/core/SPEC.md §15.18 item 16): a block-scope enumerator in the type of an asm
   operand of a function the C shim holds whole. The shim prints the function as written, the enum's definition with it,
   so nothing is refused (item 356's refusal is the outlined statement's alone: c2r-asm-outline-block-enum.c).
   ci prints `7`.
   c2r-run: equal
   c2r-shim: enum { HK = 3 };
   c2r-shim: return held_enum(v);
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static int held_enum(int v) {
  enum { HK = 3 };
  int hl[HK] = {v, 1, 2};
  asm goto("jmp %l[y]" : : "m"(hl) : : y);
  return 0;
y:
  return hl[0] + hl[1] + hl[2];
}

int main(void) {
  printf("%d\n", held_enum(4));
  return 0;
}
