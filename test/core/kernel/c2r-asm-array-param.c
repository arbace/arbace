/* K3-S6's harder shims, 865's fix round (doc/core/SPEC.md §15.18; the non-author review's F3): a parameter written as an
   array (`int a[4]`, or a typedef of one: the kernel's cpumask_var_t without CONFIG_CPUMASK_OFFSTACK) as an asm operand.
   C adjusts the parameter to a pointer; the shim's parameter `int (*c2r_p0)[4]`, the type as written, made `*c2r_p0` an
   array decaying to the address of the Rust's pointer variable, not the array the caller passed (gcc: the review's
   r05-demo.c). At 37575845e both were translated (run=equal: the jmp ignores them); now each is refused by name. ci prints
   `3 5 2`. Expected: refused c2r-asm, each reason pinned.
   c2r-expect: f c2r-asm the asm operand a a parameter written as an array or a function (C adjusts it to a pointer): not yet outlined
   c2r-expect: h c2r-asm the asm operand m a parameter written as an array or a function (C adjusts it to a pointer): not yet outlined
   Arbace's own, EPL-1.0. */
#include <stdio.h>

typedef int mask_t[2];
static int hits;
static void count(void) { hits++; }

static int f(int a[4]) {
  int b[2] = {1, 2};
  count();
  asm goto("jmp %l[y]" : : "r"(a), "r"(b) : : y);
  return 0;
y:
  return a[0] + b[1];
}

static int h(mask_t m) {
  count();
  asm goto("jmp %l[y]" : : "r"(m) : : y);
  return 0;
y:
  return m[0] + m[1];
}

int main(void) {
  int a[4] = {1, 0, 0, 0};
  mask_t m = {2, 3};
  int r = f(a), s = h(m);
  printf("%d %d %d\n", r, s, hits);
  return 0;
}
