/* Item 481's fix round (the non-author review's F2, its probe rv481-cxorder.c): gcc's operand-order exception
   (fold-const.cc's tree_swap_operands_p, a variable last) as ci's builder's reads-late? (c-complex-1222): the left operand, a
   variable of the operation's own type under +, * or == of two complex operands, or a floating one added to a complex, read
   after the right one's call changed it; any other (gr * g) before. gcc 15.2 at -O0 and -O2 prints these lines (the queue's
   data/rv481-order). Control cx-late (left to right always: gz+g, gz*g, gz==g and gr+g differ).
   c2r-run: equal */
#include <stdio.h>

static double _Complex gz;
static double gr;
static double _Complex g(void) { __real__ gz = 10.0; __imag__ gz = 20.0; gr = 100.0; return 10.0 + 20.0i; }
static void show(const char *what, double _Complex z) { printf("%-8s %.17g %.17g\n", what, __real__ z, __imag__ z); }

int main(void) {
  __real__ gz = 1.0; __imag__ gz = 2.0;
  show("gz+g", gz + g());
  __real__ gz = 1.0; __imag__ gz = 2.0;
  show("gz*g", gz * g());
  __real__ gz = 1.0; __imag__ gz = 2.0;
  printf("gz==g %d\n", gz == g());
  gr = 1.0;
  show("gr+g", gr + g());
  gr = 1.0;
  show("gr*g", gr * g());
  return 0;
}
