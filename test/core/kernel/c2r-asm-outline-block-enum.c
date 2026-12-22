/* K3-S6's harder shims, item 356 (doc/core/SPEC.md §15.18 item 16; item 354's finding n1): an outlined asm statement's
   operand whose declared type names an enumerator its function declares. The shim's function takes the operand by its
   address, its parameter `T *` of the type as written, so `enum { LK = 3 }; int al[LK];` was outlined as `int
   (*c2r_p0)[LK]`, LK undeclared at the shim's file scope (gcc's "'LK' undeclared here (not in a function)"): the checker
   resolves an enumerator to its value, no :entry, so item 355's type-names missed it, and F9's block-type-tag reads tags
   and typedefs only. Now such an operand is refused by name, as an operand whose type names an object is (865-D11): a
   block-scope enum's constant (sized), one an enum written in a local's type defines (in_place), one in sizeof's operand
   (in_sizeof), one a typedef's enum defines (typed), and one the definition's return type defines (ret_enum: of file
   scope, but the shim prints no definition it does not hold). A file-scope declaration's enumerator is the shim's (it
   prints the unit's file-scope declarations), so file_enum is outlined, not among the refused. Each function calls
   plain, the Rust's, so the shim holds none whole.
   ci prints `5 6 7 8 9 10`.
   c2r-expect: sized c2r-asm the asm operand al of a type naming the enumerator LK its function declares: not yet outlined
   c2r-expect: in_place c2r-asm the asm operand bl of a type naming the enumerator MK its function declares: not yet outlined
   c2r-expect: in_sizeof c2r-asm the asm operand dl of a type naming the enumerator QK its function declares: not yet outlined
   c2r-expect: typed c2r-asm the asm operand cl of a type naming the enumerator TK its function declares: not yet outlined
   c2r-expect: ret_enum c2r-asm the asm operand rl of a type naming the enumerator RK its function declares: not yet outlined
   Arbace's own, EPL-1.0. */
#include <stdio.h>

enum { FK = 2 };

static int plain(int v) { return v + 1; }

static int sized(int v) {
  enum { LK = 3 };
  int al[LK] = {v, 0, 0};
  asm goto("jmp %l[y]" : : "m"(al) : : y);
  return 0;
y:
  return plain(al[0]);
}

static int in_place(int v) {
  enum { MK = 2 } e = MK;
  int bl[MK + 1] = {v};
  asm goto("jmp %l[y]" : : "m"(bl) : : y);
  return 0;
y:
  return plain(bl[0] + e - 2);
}

static int in_sizeof(int v) {
  int n = (int)sizeof(enum { QK = 1 });
  int dl[QK] = {v};
  asm goto("jmp %l[y]" : : "m"(dl) : : y);
  return 0;
y:
  return plain(dl[0] + n - 4);
}

static int typed(int v) {
  typedef enum { TK = 2 } E;
  E k = TK;
  int cl[TK] = {v};
  asm goto("jmp %l[y]" : : "m"(cl) : : y);
  return 0;
y:
  return plain(cl[0] + k - 2);
}

static enum { RK = 2 } ret_enum(int v) {
  int rl[RK] = {v};
  asm goto("jmp %l[y]" : : "m"(rl) : : y);
  return 0;
y:
  return plain(rl[0]) + RK - 2;
}

static int file_enum(int v) {
  int fl[FK] = {v};
  asm goto("jmp %l[y]" : : "m"(fl) : : y);
  return 0;
y:
  return plain(fl[0]);
}

int main(void) {
  printf("%d %d %d %d %d %d\n", sized(4), in_place(5), in_sizeof(6), typed(7), file_enum(8), (int)ret_enum(9));
  return 0;
}
