/* Our own writing: functions that call nothing which must not be there, nor ask __builtin_constant_p of what a call gives. The walk that finds what is known where it stands
 * (flow.c) isn't asked for them: whatever it would say, nonsense too, their object is the same, byte for byte.
 * nobj-mutant: walk-nonsense:nowhere
 * nobj-mutant: walk-unasked
 */
extern int out(int);
int known(int n) { int k = 0, r = n; if (k) r += 10; k = n; if (k) r += 20; return r; }
int turns(int n) { int k = 1, r = 0; for (int i = 0; i < n; i++) { if (k) r += out(i); else r--; k = !k; } while (n > 0) { if (n >= 1) r += 3; n--; } return r; }
int copy(int n) { int m = n; n = 5; if (m) return n; return m + 2; }
int ways(int n) { int k = 3; switch (n) { case 0: k = 0; case 1: if (k) return 7; break; default: k++; } if (k > 3) goto out; return 1; out: return k; }
static inline __attribute__((always_inline)) int laid(int a, int n) { if (a > 3) n += 5; return n * a; }
int lays(int n) { return laid(4, n) + laid(2, n); }
/* asked of a parameter nobody writes: known without the walk */
static inline __attribute__((always_inline)) int asks(int a, int n) { if (__builtin_constant_p(a)) return a + n; return out(a) - n; }
int asked(int n) { return asks(4, n) * 100 + asks(n, 1); }
