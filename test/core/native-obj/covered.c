/* Our own writing (knative-1226): a switch over a masked value that has a case for each it can be: nothing enters its default, and what the default asserts is no failure.
 * nobj-no-undef: wrong
 * nobj-mutant: cased-any
 */
extern void wrong(void) __attribute__((error("a value without a case")));
/* a walker's step, to and fro */
int pace(int at, unsigned short turn) { switch (turn & (1 << 0)) { case 0: return at + 3; case 1: return at - 2; default: wrong(); } return 7; }
/* bits apart (gcc 15.2 keeps this default, which nothing enters), a range, the mask before the value */
int apart(int x) { int r = 0; switch (x & 10) { case 0: r = 1; break; case 2: r = 2; break; case 8: r = 3; break; case 10: r = 4; break; default: r = 5; } return r + 10; }
int range(long x) { switch (7 & x) { case 0 ... 2: return 1; case 3 ... 7: return 2; default: wrong(); } return 9; }
/* no value has gone: one is left without a case, and the default is its way */
int left(int x) { switch (x & 3) { case 0: return 5; case 1: return 6; case 2: return 7; default: return 8; } }
int behind(int x) { switch (x & 3) { case 0: return 5; case 1: return 6; case 3: return 7; } return 9; }
/* a goto enters the default */
int entered(int x) { if (x > 50) goto in; switch (x & 1) { case 0: return 1; case 1: return 2; default: in: x += 1000; } return x; }
/* no case is outside a negative one's mask */
int below(int x) { switch (x & 4) { case 4: return -x; case 0: return x; default: wrong(); } return 0; }
