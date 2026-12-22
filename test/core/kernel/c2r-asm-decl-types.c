/* K3-S6's harder shims, 865's fix round (doc/core/SPEC.md §15.18; the non-author review's F9): outlined operands whose type
   the shim cannot declare. The shim's file scope is the unit's (its directives and declarations): a file-scope object
   declared by typeof of another (`static __typeof__(gain) g2`: the shim's `__typeof__(gain) *c2r_p1` names gain, which the
   shim does not define, "'gain' undeclared") and a local of a type its function declares (a block-scope typedef, or a
   struct tagged or not: the shim's `real *c2r_p0`, unknown there) were outlined at 37575845e, the shim then refused by ci
   (run=refused, no class). Each is refused by name, as a local declared by typeof is. ci prints `4.000 3.000 5 1 4`.
   Expected: refused c2r-asm, each reason pinned.
   c2r-expect: f c2r-asm the asm operand g2 of a type naming the object gain: not yet outlined
   c2r-expect: k c2r-asm the asm operand r of a type its function declares, real: not yet outlined
   c2r-expect: s c2r-asm the asm operand w of a type its function declares, (struct wrap [x]): not yet outlined
   c2r-expect: u c2r-asm the asm operand b of a type its function declares, (struct [x]): not yet outlined
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static double gain = 2.0;
static __typeof__(gain) g2 = 16.0;
static int calls;
static double tick(double v) { calls++; return v; }

static double f(void) {
  double r;
  tick(0.0);
  __asm__("fsqrt" : "=t"(r) : "0"(g2));
  return r;
}

static double k(double v) {
  typedef double real;
  real r, in = tick(v);
  __asm__("fsqrt" : "=t"(r) : "0"(in));
  return r;
}

static int s(int v) {
  struct wrap { int x; } w = { v };
  tick(0.0);
  asm goto("jmp %l[y]" : : "m"(w) : : y);
  return 0;
y:
  return w.x;
}

static int u(int v) {
  struct { int x; } b = { v };
  tick(0.0);
  asm goto("jmp %l[y]" : : "m"(b) : : y);
  return 0;
y:
  return b.x;
}

int main(void) {
  double a = f(), b = k(9.0);
  int c = s(5), d = u(1);
  printf("%.3f %.3f %d %d %d\n", a, b, c, d, calls);
  return 0;
}
