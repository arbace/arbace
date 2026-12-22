/* Item 480's fix round (the review of c2r-line-1222, N1): an outlined asm statement whose operand is an expression of a
   struct parameter's members, run. c2r-asm-refusals.c's by_value is outlined since K3-S7 (doc/core/SPEC.md §15.19 item 10:
   an operand that is an expression of names, the shim's to evaluate, each name `*c2r_pI`), but that program stays refused
   (typed), so its statement was printed and never run. Here by_value alone: no C shim holds it whole (a parameter of an
   aggregate type by value, the route's extern ABI, 817's M6), its statement outlined, p passed by address and its members
   read in the shim; the program translates and runs as ci runs it (`5.000 13.000`).
   c2r-run: equal
   c2r-shim: (*c2r_p1).x * (*c2r_p1).x + (*c2r_p1).y * (*c2r_p1).y
   Arbace's own, EPL-1.0. */
#include <stdio.h>

struct pt { double x, y; };

static double by_value(struct pt p) {
  double r;
  __asm__("fsqrt" : "=t"(r) : "0"(p.x * p.x + p.y * p.y));
  return r;
}

int main(void) {
  struct pt p = { 3.0, 4.0 }, q = { 5.0, 12.0 };
  printf("%.3f %.3f\n", by_value(p), by_value(q));
  return 0;
}
