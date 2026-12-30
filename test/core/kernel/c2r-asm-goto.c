/* K3-S6's harder shims (queue 865; doc/core/SPEC.md §15.18): `asm goto`. Its statement outlined into the C shim
   (c2r_stmt_U_F_K) returns which label was taken (0 none, I the I-th) and the Rust branches on it (goto's tiers). A jump that
   is always taken to a label with two ways out, an empty template that falls through beside a goto of C's to the same label,
   and a label list of two; each function also calls one of the unit's, which the shim does not hold whole. ci runs an asm
   goto of an empty template or one `jmp` to its label (arbace.c.build's asm-goto-lowered). ci prints
   `36 -29 2 12 6 6 9`.
   c2r-run: equal
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static int hits;
static int key = 3;

static void count(void) { hits++; }

/* carts over a bridge: the toll is a coin a cart, or a number of coins for more than two */
static int bridge(int carts) {
  int coins = 12;
  count();
  asm goto("jmp %l[across]" : : "r"(carts) : : across);
  return coins + carts * 100;
across:
  if (carts > 2) return coins * carts;
  return coins - carts;
}

/* carts on a ferry, which takes no more than three */
static int ferry(int carts) {
  int left = carts;
  count();
  asm goto("" : : "r"(carts) : : ashore);
  left = carts * 5 + 1;
  if (carts > 3) goto ashore;
  return left;
ashore:
  return left - 50;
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
  int a = bridge(key);
  int b = ferry(key + 1);
  int c = pick(0) + 1;
  int d = bridge(0);
  int e = ferry(1);
  int f = s + pick(5);
  printf("%d %d %d %d %d %d %d\n", a, b, c, d, e, hits, f);
  return 0;
}
