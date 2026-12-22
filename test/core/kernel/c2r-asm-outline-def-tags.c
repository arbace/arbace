/* K3-S6's harder shims, item 361 (doc/core/SPEC.md §15.18 item 17; items 356-357's finding n2): an outlined asm
   statement's operand whose type is a struct, union or enum tag a function's definition declares in its own data, the
   return type or a parameter's type. The shim prints no definition it does not hold, so `static struct R { int x; }
   ret_struct(int v)`'s operand r was outlined as `struct R *c2r_p0`: in the shim a `struct R` declared in the parameter
   list, another type and incomplete, which gcc only warns about ("'struct R' declared inside parameter list will not be
   visible outside of this definition or declaration"; main's gcc answer to data/357's k5), a silent type mismatch: F9's
   :btypes read the type.tag ops inside a function, not its definition's :c.data, as item 356's :benums does. Now such an
   operand is refused by name: a struct, a union and an enum tag of the return type (ret_struct, ret_union,
   ret_enum_tag), a struct tag of a parameter's type (param_ptr's lp, its type `struct P *`), the return type's tag in
   another function (other_fn: the tag is of file scope, but the shim lacks it), and a file-scope typedef naming one
   (typedefd: the shim prints `typedef struct R RT;`, whose struct R is incomplete there). A file-scope declaration's tag
   is the shim's, so file_struct is outlined, not among the refused. Each function calls plain, the Rust's, so the shim
   holds none whole.
   ci prints `5 6 2 5 6 7 8`.
   c2r-expect: ret_struct c2r-asm the asm operand r of a type a function's definition declares, struct R: not yet outlined
   c2r-expect: ret_union c2r-asm the asm operand u of a type a function's definition declares, union U: not yet outlined
   c2r-expect: ret_enum_tag c2r-asm the asm operand e of a type a function's definition declares, enum E: not yet outlined
   c2r-expect: param_ptr c2r-asm the asm operand lp of a type a function's definition declares, struct P: not yet outlined
   c2r-expect: other_fn c2r-asm the asm operand r of a type a function's definition declares, struct R: not yet outlined
   c2r-expect: typedefd c2r-asm the asm operand r of a type a function's definition declares, struct R (by RT): not yet outlined
   Arbace's own, EPL-1.0. */
#include <stdio.h>

struct F { int x; };

static int plain(int v) { return v + 1; }

static struct R { int x; } ret_struct(int v) {
  struct R r = {v};
  asm goto("jmp %l[y]" : : "m"(r) : : y);
  return r;
y:
  r.x = plain(r.x);
  return r;
}

static union U { int x; char c; } ret_union(int v) {
  union U u = {v};
  asm goto("jmp %l[y]" : : "m"(u) : : y);
  return u;
y:
  u.x = plain(u.x);
  return u;
}

static enum E { EA = 1, EB } ret_enum_tag(int v) {
  enum E e = EB;
  asm goto("jmp %l[y]" : : "m"(e) : : y);
  return EA;
y:
  return (enum E)plain(e + v - 6);
}

static int param_ptr(struct P { int x; } *pp, int v) {
  struct P *lp = pp;
  asm goto("jmp %l[y]" : : "m"(lp) : : y);
  return 0;
y:
  return plain(v + (lp == 0));
}

static int other_fn(int v) {
  struct R r = ret_struct(v);
  asm goto("jmp %l[y]" : : "m"(r) : : y);
  return 0;
y:
  return plain(r.x);
}

typedef struct R RT;

static int typedefd(int v) {
  RT r = ret_struct(v);
  asm goto("jmp %l[y]" : : "m"(r) : : y);
  return 0;
y:
  return plain(r.x + 1);
}

static int file_struct(int v) {
  struct F f = {v};
  asm goto("jmp %l[y]" : : "m"(f) : : y);
  return 0;
y:
  return plain(f.x);
}

int main(void) {
  printf("%d %d %d %d %d %d %d\n", ret_struct(4).x, ret_union(5).x, (int)ret_enum_tag(5), param_ptr(0, 3), other_fn(4),
         typedefd(4), file_struct(7));
  return 0;
}
