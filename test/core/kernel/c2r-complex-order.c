/* Item 481's fix round (the non-author review's F2, its probe rv481-cxorder.c): gcc's operand-order exception
   (fold-const.cc's tree_swap_operands_p, a variable last) as ci's builder's reads-late? (c-complex-1222): the left operand, a
   variable of the operation's own type under +, *, == or != of two complex operands of its part type, or a floating one of
   the part type added to a complex, read after the right one's call changed it; any other before: a real one under *
   (gr*g), - and / (gz-g, gz/g), a member (gs.z+g), a real of another type (gfr+h), an integer real (gn+ig). gcc 15.2 at -O0
   prints ci's lines, all of them (2026-12-23), the first five at -O2 too (the queue's data/rv481-order). gz+gf, a complex
   of another part type on the right, is read late with them, 14 22: until c-order-1222 ci's rule asked the right operand's
   part type too (build.ae's reads-late?, the re-check's finding 6) and ci and c2r printed 5 4.
   Controls cx-late (left to right always:
   gz+g, gz*g, gz==g, gr+g), cx-late-ne (gz!=g), cx-late-subdiv (gz-g, gz/g), cx-late-any (gs.z+g), cx-late-two (no
   variable late under two complex operands: gz+g, gz+gf; it replaces cx-late-parts, a part-type test that decided nothing),
   cx-late-real (gfr+h); cx-late-int (the real operand's rule for integer parts) is not seen: c2r's integer real operand is
   converted to the complex type before cplx-bin (num.conv keeps :real-op for floating parts alone), never a variable's own
   read there, so the rule's integer test is redundant in c2r (equivalent).
   c2r-run: equal */
#include <stdio.h>

static double _Complex gz;
static double gr;
static struct { int a; double _Complex z; } gs;
static float gfr;
static int gn;
static double _Complex g(void) { __real__ gz = 10.0; __imag__ gz = 20.0; gr = 100.0; return 10.0 + 20.0i; }
static float _Complex gf(void) { __real__ gz = 10.0; __imag__ gz = 20.0; return 4.0f + 2.0fi; }
static double _Complex h(void) { gfr = 100.0f; __real__ gs.z = 10.0; __imag__ gs.z = 20.0; return 10.0 + 20.0i; }
static int _Complex ig(void) { gn = 100; return 10 + 20i; }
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
  __real__ gz = 1.0; __imag__ gz = 2.0;
  printf("gz!=g %d\n", gz != g());
  __real__ gz = 1.0; __imag__ gz = 2.0;
  show("gz-g", gz - g());
  __real__ gz = 1.0; __imag__ gz = 2.0;
  show("gz/g", gz / g());
  __real__ gs.z = 1.0; __imag__ gs.z = 2.0;
  show("gs.z+g", gs.z + h());
  __real__ gz = 1.0; __imag__ gz = 2.0;
  show("gz+gf", gz + gf());
  gfr = 1.0f;
  show("gfr+h", gfr + h());
  gn = 1;
  _Complex int ni = gn + ig();
  printf("gn+ig %d %d\n", __real__ ni, __imag__ ni);
  return 0;
}
