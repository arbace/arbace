/* An internal function printed in Rust that a function left to the C shim calls (C2R_LEAVE=1, doc/core/SPEC.md §15.38), of long double by value: gcc
   passes it on the stack and takes it back in st0, a Rust function takes it in registers, so such a one is left to the C too, however the unit names it.
   musl's erfl gave nan for it (musl-objects-1). Judged against gcc's object of this file (object-left-callee.main.c). Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: a long double by value */
/* c2r-mutant: left-callee */
static const long double step = 0.25L;
static int calls;
/* printed, were it not called by the C: given and back, and given alone beside pointers */
static __attribute__((__noinline__)) long double part(long double x) { calls++; return x * step - 1; }
static __attribute__((__noinline__)) void split(long double *hi, long double *lo, long double x, int n) { *hi = x + n; *lo = x - *hi; }
/* external: its own value is C's */
long double whole(long double x) { return part(x) + part(-x) * 2; }
long double halves(long double x) { long double h, l; split(&h, &l, x, 3); return h * 16 + l; }
/* printed: no value of the kind crosses */
int counted(int n) { calls += n; return calls; }
double narrow(double x) { long double t = x; return t * step; }
