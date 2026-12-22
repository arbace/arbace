/* K3-S6's harder shims, item 350's second finding (doc/core/SPEC.md §15.18 item 14): an outlined statement's operand
   declared by typeof_unqual. outline-stmt refuses an operand declared by typeof (865-D2: the shim's parameter `T *` would
   name what the shim does not declare), but typeof-tag? read GNU's spellings, not repr/c's own heads (`typeof`,
   `typeof-unqual`, GNU's spelling their :c/gnu mark), so it missed typeof_unqual: at f9bda4c54 (and 02d8cd7e4) typed_u's
   statement was outlined as `c2r_stmt_U_typed_u_0(__typeof_unqual__(g) *c2r_p0)`, g the Rust's and undeclared in the shim
   (ci's checker refuses that shim: run=refused). Now it is refused by name, as c2r-asm-refusals.c's typed is. ci prints
   `3.000`. Expected: refused c2r-asm, typed_u's reason pinned.
   c2r-expect: typed_u c2r-asm the asm operand r of a type naming the object g: not yet outlined
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static double g = 2.0;

static double plain(double v) { return v + 1.0; }

static double typed_u(double v) {
  __typeof_unqual__(g) r;
  __asm__("fsqrt" : "=t"(r) : "0"(v));
  return plain(r);
}

int main(void) {
  printf("%.3f\n", typed_u(4.0));
  return 0;
}
