/* K3-S6's harder shims (queue 865; doc/core/SPEC.md §15.18): `asm goto`. Its statement outlined into the C shim
   (c2r_stmt_U_F_K) returns which label was taken (0 none, I the I-th) and the Rust branches on it (goto's tiers). The
   kernel's shapes: arch_static_branch (a nop: its template empty here, falling through) and arch_static_branch_jump (`jmp
   %l[l_yes]`), and a label list of two; each function also calls one of the unit's, which the shim does not hold whole. ci
   runs an asm goto of an empty template or one `jmp` to its label (arbace.c.build's asm-goto-lowered). ci prints
   `1 0 2 1 0 6 9`.
   c2r-run: equal
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static int hits;
static int key = 3;

static void count(void) { hits++; }

static int branch_jump(int k) {
  count();
  asm goto("jmp %l[l_yes]" : : "r"(k) : : l_yes);
  return 0;
l_yes:
  return 1;
}

static int branch_nop(int k) {
  count();
  asm goto("" : : "r"(k) : : l_yes);
  return 0;
l_yes:
  return 1;
}

static int pick(int v) {
  int r = v;
  count();
  __asm__ goto("jmp %l3" : : "r"(v), "r"(key), "r"(r) : "memory" : one, two);
  return 0;
one:
  return 1 + r;
two:
  return 2 + r;
}

int main(void) {
  int s = 0;
  for (int i = 0; i < 3; i++) {
    asm goto("jmp %l[skip]" : : "r"(i) : : skip);
    s += 100;
  skip:
    s += i;
  }
  int a = branch_jump(key);
  int b = branch_nop(key);
  int c = pick(0) + 1;
  int d = branch_jump(0);
  int e = branch_nop(1);
  int f = s + pick(5);
  printf("%d %d %d %d %d %d %d\n", a, b, c, d, e, hits, f);
  return 0;
}
