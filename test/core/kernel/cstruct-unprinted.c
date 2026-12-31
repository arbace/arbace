/* A unit whose forms the C printer refuses by name: `cup cup, saucer;` is two objects of the type cup, which no two declarations of one
   declarator each say (c-reds-1230). bin/core-kernel cstruct-sample judges it by all else, then counts it refused; the sum is there for
   the control, a lowering made wrong, which must fail it. */
typedef int cup;
static int sugar = 1;
static long stir (void) { sugar = 9; return 3; }

int table (void)
{
  cup cup, saucer;
  cup = sugar + stir ();
  saucer = cup;
  return saucer;
}
