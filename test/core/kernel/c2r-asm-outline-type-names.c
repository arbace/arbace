/* K3-S6's harder shims, item 355 (doc/core/SPEC.md §15.18 item 16; item 350's finding): an outlined asm statement's
   operand whose declared type names an object outside a typeof. The shim's function takes each operand by its address,
   its parameter `T *` of the type as its declaration writes it, so `int arr[sizeof gk / sizeof gk[0]]` became `int
   (*c2r_p0)[sizeof gk / sizeof gk[0]]`, gk the Rust's and undeclared in the shim (gcc's "'gk' undeclared here (not in a
   function)", main's answer to item 350's f3); 865-D2's refusal (typeof-tag?) read typeof's head only, so a file-scope
   object's array size (gs) slipped by too, and a typeof of a type naming nothing was refused. Now the operand's declaration's
   type is read as the checker resolved it (cstruct's :c.sub, type-names): one naming an object or a function, a local
   or a parameter included, is refused by name, as an operand declared by typeof was (865-D2, ruled); a typeof of a type
   names nothing and is outlined (typed_type, refused by typeof-tag? before: no longer among the refused). Each function
   calls plain, the Rust's, so the shim holds none whole.
   ci prints `5 6 7 8 9`.
   c2r-expect: sized c2r-asm the asm operand arr of a type naming the object gk: not yet outlined
   c2r-expect: typed_param c2r-asm the asm operand t of a type naming the object v: not yet outlined
   c2r-expect: names_fs c2r-asm the asm operand gs of a type naming the object gk: not yet outlined
   c2r-expect: param_typed c2r-asm the asm operand m of a type naming a parameter: not yet outlined
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static long gk[3];
static long gs[sizeof gk / sizeof gk[0]];

static int plain(int v) { return v + 1; }

static int sized(int v) {
  int arr[sizeof gk / sizeof gk[0]] = {v, 0, 0};
  asm goto("jmp %l[y]" : : "m"(arr) : : y);
  return 0;
y:
  return plain(arr[0]);
}

static int typed_param(int v) {
  __typeof__(v) t = v;
  asm goto("jmp %l[y]" : : "m"(t) : : y);
  return 0;
y:
  return plain(t);
}

static int names_fs(int v) {
  gs[0] = v;
  asm goto("jmp %l[y]" : : "m"(gs) : : y);
  return 0;
y:
  return plain((int)gs[0]);
}

static int typed_type(int v) {
  __typeof__(int) t = v;
  asm goto("jmp %l[y]" : : "m"(t) : : y);
  return 0;
y:
  return plain(t);
}

static int param_typed(int n, __typeof__(n) m) {
  asm goto("jmp %l[y]" : : "m"(m) : : y);
  return 0;
y:
  return plain(m + n - 1);
}

int main(void) {
  printf("%d %d %d %d %d\n", sized(4), typed_param(5), names_fs(6), typed_type(7), param_typed(1, 8));
  return 0;
}
