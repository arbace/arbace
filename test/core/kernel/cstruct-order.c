/* cstruct-sample's row of C's operand order (c-order-core-1222's review: M2, LOW 1): the raised unit's text kept
   (cstruct-order.core), so that the order operator! raises a step's operands in is held, not its :c.late mark alone. late:
   the call raised before g's load (`g + f ()`, gcc's 103); early: g first (`-` is not swapped); vol: a volatile read is an
   effect (ci's builder's effects?, the one rule), `g + *vp` raised *vp first; cplx: `gd () + z` reads z first (gcc's 4). */
int g; volatile int *vp;
double _Complex z;
int f(void) { g = 100; return 3; }
double gd(void) { z = 100; return 3; }
int late(void) { return g + f(); }
int early(void) { return g - f(); }
int vol(void) { return g + *vp; }
double cplx(void) { return __real__ (gd() + z); }
