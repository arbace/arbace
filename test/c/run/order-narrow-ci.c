/* gcc's order of the operands of an operation computed in a narrower type (order-narrow.c), in forms c2r does not print yet, so in a file of their own:
   what _Generic and __builtin_choose_expr choose; an _Atomic variable is read by a call, in the source's order. gcc 15.2's lines at -O0 and -O2. */
#include <stdio.h>
static int g; static _Atomic int ag;
static long fl (void) { g = 100; return 3; }
static long fa (void) { ag = 100; return 3; }
#define V(T, ...) do { g = 1; ag = 1; T v_; v_ = __VA_ARGS__; printf ("%ld\n", (long) v_); } while (0)
int main (void)
{
  V (int, _Generic (1, int: g + fl (), long: 0)); V (int, _Generic (1, int: (long) g + fl ())); V (long, _Generic (1, int: g + fl (), long: 0));
  V (int, __builtin_choose_expr (1, g + fl (), 0)); V (int, __builtin_choose_expr (0, 0, g + fl ()));
  V (int, ag + fa ()); V (long, ag + fa ());
  return 0;
}
