/* A local that the function writes before it reads it is not loaded into its register first, and its place not written with the entry's zero; one that a path reads unwritten, or that a
   loop carries round, keeps its value. Our own writing. */
/* nobj-with: --regs body --peep none */
/* nobj-mutant: keep-unread */
/* nobj-mutant: unread-past */
/* nobj-bytes: carried 195 */
/* nobj-bytes-arm64: carried 280 */
/* nobj-opts: -ftrivial-auto-var-init=zero */
/* nobj-opts-arm64: -ftrivial-auto-var-init=zero */
int next(int); extern int seen;
int written(int n) { int a = next(n), b = next(a), c = next(b); seen += a; if (n > 1) seen += b; a += next(c); return a + b * 2 + c * 3 + next(a); }
int carried(int n) { int last, sum = 0; for (int i = 0; i < n; i++) { if (i) sum += last * next(i); last = next(sum); seen ^= last; } return sum; }
int paths(int n) { int x; if (n & 1) x = next(n); if (n & 2) { next(1); x += next(2); } next(3); if (n & 4) { x = 5; next(x); } return x * 3 + next(x); }
int jumps(int n) { int r = 0, k; switch (n) { int in; case 0: in = next(9); r = in + 1; next(r); r += in; break; case 1: in = 4; next(in); r = in; break; default: r = 2; } k = next(r); next(k); return k + r; }
long asked(long n) { long v, w = next(1); asm volatile("mov %1, %0" : "=r" (v) : "r" (n)); next(2); w += v; next(3); return v * w; }
long through(long *p, long n) { long *q, s = 0; for (long i = 0; i < n; i++) { q = p + next((int) i) % 4; s += *q; *q = next(3); s ^= q[0]; } return s; }
