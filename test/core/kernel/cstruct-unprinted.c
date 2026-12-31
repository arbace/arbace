/* A unit whose forms the C printer refuses by name: `cup cup, saucer;` is two objects of the type cup, which no two declarations of one
   declarator each say (c-reds-1230); it is printed as the one declaration (print-hidden-1231), but not where a later declarator has an
   attribute of its own. bin/core-kernel cstruct-sample judges it by all else, then counts it refused; the sum is there for the control, a
   lowering made wrong, which must fail it. */
typedef int cup;
static int sugar = 1;
static long stir (void) { sugar = 9; return 3; }

int table (void)
{
  cup cup, __attribute__ ((aligned (16))) saucer;
  cup = sugar + stir ();
  saucer = cup;
  return saucer;
}
