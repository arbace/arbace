/* K3's c2r, asm on the ladder (queue 817, K3-S6, K3-D3 (a); doc/core/SPEC.md §15.12): a function holding an asm statement
   that runs an instruction is C's, printed by repr/c into a C shim TU beside the Rust (arbace.kernel.c2r's shim-text) and
   called through its external wrapper c2r_asm_NAME: counted as the C share (rung C, class c2r-asm), never a refusal. Its
   own asm (angle: x87's fpatan, two operands, so a wrapper passing them crossed is seen), a header's inline asm
   (c2r-asm-shim.h's shim_sqrt), callers in Rust (hyp, polar, main), a shimmed function calling another (norm: angle, in C within the shim). ci runs the
   asm by lower-asm's x87 rule; the judge links the shim with the Rust's lowered program. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include "c2r-asm-shim.h"

struct polar { double r; double a; };

static double angle(double y, double x) {
  double r;
  __asm__("fpatan" : "=t"(r) : "0"(x), "u"(y));
  return r;
}

static double norm(double x, double y) {
  double r;
  __asm__("fsqrt" : "=t"(r) : "0"(x * x + y * y));
  return r + 0.0 * angle(y, x);
}

static double hyp(double a, double b) { return shim_sqrt(a * a + b * b); }

static struct polar polar(double x, double y) {
  struct polar p = { norm(x, y), angle(y, x) };
  return p;
}

int main(void) {
  double s = 0;
  for (int i = 1; i <= 4; i++) s += hyp(3.0 * i, 4.0 * i);
  struct polar p = polar(1.0, 2.0);
  printf("hyp %.3f angle %.6f %.6f polar %.6f %.6f\n", s, angle(1.0, 2.0), angle(2.0, 1.0), p.r, p.a);
  return 0;
}
