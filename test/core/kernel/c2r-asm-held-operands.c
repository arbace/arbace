/* K3-S6's harder shims, item 340 (doc/core/SPEC.md §15.18 item 13; 865's fix round's new finding n1): file-scope objects
   that a function the C shim holds whole names only in its text, where no place.ref holds them. ci's lowering of an asm
   goto's jump or empty template references no operand, a barrier is built as nothing, and sizeof's operand is
   unevaluated, so obj-refs saw none of them. At 0f5d524ec the shim printed held_jmp, held_empty and held_barrier as
   written, naming gobj, gempty, gbar, grw and gsz, and declared none of them: gcc refuses that shim ("'gobj' undeclared",
   main's answer to n1). ci's checker does not diagnose an undeclared asm operand, and no template ci runs reads one, so the
   run was equal. Now each object is the shim's, as 865-D5 rules for an internal object a held function names: its
   definition as written and its alias, and the Rust names it by that alias (set_gobj writes gobj; main's own asm goto,
   outlined, passes its address). ci prints `1 0 5 7 9`.
   c2r-run: equal
   c2r-shim: static int gobj = 7;
   c2r-shim: static int gempty = 2;
   c2r-shim: static int gbar = 3;
   c2r-shim: static int grw = 4;
   c2r-shim: static long gsz[3];
   c2r-shim: __attribute__((alias("gobj")));
   c2r-shim: __attribute__((alias("gempty")));
   c2r-shim: __attribute__((alias("gbar")));
   c2r-shim: __attribute__((alias("grw")));
   c2r-shim: __attribute__((alias("gsz")));
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static int gobj = 7;
static int gempty = 2;
static int gbar = 3;
static int grw = 4;
static long gsz[3];

/* an asm goto's lone jmp: no operand referenced by ci's lowering */
static int held_jmp(int v) {
  asm goto("jmp %l[y]" : : "r"(v), "r"(gobj) : : y);
  return 0;
y:
  return 1;
}

/* an asm goto of an empty template: it falls through */
static int held_empty(int v) {
  asm goto("" : : "r"(gempty), "r"(v) : : out);
  return 0;
out:
  return 1;
}

/* barriers, a read-write one, an immediate of sizeof's and sizeof's operand in the body, beside a jump */
static int held_barrier(int v) {
  asm volatile("" : : "r"(gbar) : "memory");
  asm volatile("" : "+r"(grw));
  asm volatile("" : : "i"(sizeof(gsz)));
  asm goto("jmp %l[done]" : : "r"(v) : : done);
  return 0;
done:
  return v + (int)(sizeof gsz / sizeof gsz[0]);
}

static void set_gobj(int x) { gobj = x; }

int main(void) {
  int a = held_jmp(3), b = held_empty(4), c = held_barrier(2);
  set_gobj(9);
  asm goto("jmp %l[m]" : : "r"(gobj) : : m);
  gobj = 0;
m:
  printf("%d %d %d %d %d\n", a, b, c, grw + gbar, gobj);
  return 0;
}
