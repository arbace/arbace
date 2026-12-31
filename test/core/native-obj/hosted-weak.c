/* Our own writing: names made weak by a declaration in a block alone, which nothing may define, or another unit, or this one.
 * nobj-with: --hosted
 * nobj-regs: body
 * nobj-mutant: block-weak
 * nobj-mutant-arm64: block-weak
 */
extern int near(int); int away(int); extern int far_off; extern int never(int); int both(int);
int one(int x) { extern int away(int) __attribute__((weak)); if (away != (void *) 0) return away(x); return near(x); }
int two(void) { extern int far_off __attribute__((weak)); return &far_off ? far_off : -1; }
int three(int x) { { int never(int) __attribute__((weak)); if (!never) return x; } return never(x); }
int before(int x) { return both ? both(x) : -x; }
int four(int x) { extern int both(int) __attribute__((weak)); return both ? both(x + 1) : x; }
int alone(int x) { extern int unseen(int) __attribute__((weak)); return unseen ? unseen(x) : x * 2; }
int here(int x) { return x + 1; }
int five(int x) { extern int here(int) __attribute__((weak)); return here(x); }
int six(void) { extern const int given __attribute__((weak)); return &given ? given : -2; }
