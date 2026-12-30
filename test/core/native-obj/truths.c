/* Our own writing (knative-1226): truths asked for their truth: != 0, !, !!, == 0, by int, long and unsigned, of compares, of && and ||, in a condition and as a value.
 * nobj-regs: body
 * nobj-mutant: truth-turned
 */
typedef unsigned long ul;
int less(int a, int b) { return !(a < b); } int most(int a, int b) { return !!(a > b); } int twice(int a, int b) { return !!!(a <= b); }
long wide(long a, long b) { return (long)(a == b) != 0; } int narrow(long a, long b) { return (unsigned char)(a != b) == 0; } ul sign(int a, unsigned b) { return (ul)((unsigned)a >= b) == 0ul; }
int both(int a, int b) { return (a < b && b > 3) != 0; } int none(int a, int b) { return !(a < b && b > 3); } int any(int a, int b) { return !!(a < b || b > 3); } int nor(int a, int b) { return (a < b || b > 3) == 0; }
int ways(int a, int b, const char *p) { int r = 0; if (!(a < b)) r += 1; if (!!(a == b)) r += 2; if (__builtin_expect(!!(a > 5), 0)) r += 4; if (!p) r += 8; if (!!p && !(b & 4)) r += 16; if (!(!p || a == 3)) r += 32; while (!(r > 40)) r += 9; return r; }
/* what is no truth: 2 is not 1 */
int two(int a) { return (a & 6) != 0; } int full(int a) { return !!a; } int same(int a) { return (a != 0) == 1; } int below(int a) { return (a < 3) < 1; } int bits(ul a) { return !(int)a; }
_Bool kept(_Bool a, int b) { return !(a == b); } int cond(int a, int b) { return (a < b ? 1 : 2) != 0; } int zero(int a, int b) { return 0 == (a < b); }
