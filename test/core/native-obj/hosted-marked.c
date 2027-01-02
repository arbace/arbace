/* Our own writing: under -fcf-protection=branch what a start's list of constructors names begins with endbr64, though nothing in the unit has its address, and so does the place behind a
 * call by a pointer that is setjmp's, where longjmp jumps to. The other side reads the bytes there. On AArch64 the marks are -mbranch-protection's: `bti c`, or `paciasp`, and `bti j`.
 * nobj-with: --hosted
 * nobj-opts: -O2 -fcf-protection=branch
 * nobj-opts-arm64: -mbranch-protection=pac-ret+bti
 * nobj-regs: body
 * nobj-mutant: mark-listed
 * nobj-mutant: mark-again
 * nobj-no-steps-arm64: its other side reads the code, where the marks are set
 * nobj-mutant-arm64: bti-none
 * nobj-mutant-arm64: bti-label
 */
typedef long jump[25];
extern int setjmp(long *);
extern void longjmp(long *, int) __attribute__((noreturn));
jump there;
static int (*const by)(long *) = setjmp;
static int order = 1;
static void __attribute__((constructor)) plain(void) { order = order * 10 + 4; }
static void __attribute__((constructor(300))) three(void) { order = order * 10 + 2; }
int asked(void) { return order; }
long again(long a, long b) {
  long x = a * 7 + b;
  if (by(there)) return x * 100 + b;
  longjmp(there, 1);
}
/* (what --regs makes other code of: the functions above are the same without) */
long weighed(const int *p, int n) { long s = 0, t = 1, u = 3; for (int i = 0; i < n; i++) { s += p[i] * t; t += s ^ i; u = u * 5 + (s & t); if (u & 8) t -= u >> 3; } return s * u + t; }
