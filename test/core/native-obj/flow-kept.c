/* Our own writing: what a condition may know of a name: nothing of one with linkage, which any call may write, and of a local nothing that a declarator's type has written over, one with
 * an initializer too.
 * nobj-with: --walk-always
 * nobj-mutant: flow-outside
 * nobj-mutant: flow-type
 */
int seen, held = 1; extern int far; unsigned char few; static int own;
extern int out(int); static int inner(int n) { own = n; return 1; }
int plain(int n) { seen = 0; out(n); if (seen) return 1; return 2; }
int other(int n) { far = 0; out(n); if (far) return 1; return 2; }
int unit(int n) { own = 0; inner(n); if (own) return 1; return 2; }
int loop(int n) { few = 0; out(n); while (few) { few--; n += 10; } return n; }
int after(int n) { seen = 0; int r = out(n); if (seen) r += 100; return r; }
int block(int n) { extern int seen; seen = 0; out(n); if (seen == 0) return 2; return 1; }
int again(int n) { held = 0; out(n); if (held) return 1; return 2; }
int row(int n) { int k = 0; int (*p)[(k = n)] = 0; if (k) return k; return -1; }
int two(int n) { int k = 0; int (*p)[(k = n)] = 0, z = 1; k++; if (k == 1) return -5; return k + z; }
int bare(int n) { int k = 0; int (*p)[(k = n)]; if (k) return k; return -1; }
int known(int n) { int k = 0; out(n); if (k) return 1; return 2; }
