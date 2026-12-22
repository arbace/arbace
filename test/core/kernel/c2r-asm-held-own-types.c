/* K3-S6's harder shims, item 357 (doc/core/SPEC.md §15.18 item 14; item 354's finding n2): file-scope objects and a
   function that a function the C shim holds whole names only in its own parameters' types and its return type, no other
   function naming them. Those types are the definition's own data (cstruct's :c.sub of the unit.defn), and census/walk
   leaves out its root, so at 1e484edbb held-refs read none of them: the shim printed held as written, gz, gr and gq
   undeclared, and held names_calc whole, calc (the Rust's, no prototype) undeclared (ci's checker refuses that shim:
   run=refused). item 350's c2r-asm-held-types.c held_param passed only because held_types names gu too. Now held-refs
   reads the definition itself with its tree: gz, gr and gq are the shim's, owned with their aliases (865-D5), and
   names_calc is kept from the shim (`it names the function calc in a type`), its asm statement outlined.
   ci prints `5 5 6`.
   c2r-run: equal
   c2r-shim: static int gz = 5;
   c2r-shim: static long gr = 1;
   c2r-shim: static short gq = 7;
   c2r-shim: _names_calc_0(
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static int gz = 5;
static long gr = 1;
static short gq = 7;

static int calc(int x) { return x * 3; }

/* a parameter's typeof, an array parameter's size, the return type's typeof */
static __typeof__(gq) held(__typeof__(gz) v, int a[sizeof gr]) {
  asm goto("jmp %l[y]" : : "r"(v) : : y);
  return 0;
y:
  return v + a[0];
}

/* a parameter's type naming the Rust's function */
static int names_calc(__typeof__(calc(1)) v) {
  int z = v;
  asm goto("jmp %l[out]" : : "r"(z) : : out);
  return 0;
out:
  return z + 1;
}

int main(void) {
  int a[8] = {2};
  printf("%d %d %d\n", held(3, a), names_calc(4), calc(2));
  return 0;
}
