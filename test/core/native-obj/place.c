/* Our own writing (khost-1226): static functions put in the place of their calls: small ones, and any that one call names.
 * nobj-opts: -ftrivial-auto-var-init=zero
 * nobj-opts-arm64: -ftrivial-auto-var-init=zero
 * nobj-with: --place --peep none
 * nobj-absent: once_
 * nobj-section: .text.own AX
 * nobj-symbol: stays
 * nobj-mutant: place-section
 * nobj-mutant: place-noinline
 * nobj-mutant: place-statics
 * nobj-mutant: once-frame
 * nobj-mutant: keep-zeros
 * nobj-mutant: once-cases
 * nobj-bytes: deep 1290
 * nobj-bytes-arm64: deep 1258
 */
int seen[8], at;
void look(int *p, int n);
static inline int add(int a, int b) { return a + b; }
static int note(int k) { seen[at++ & 7] = k; return k; }
static long both(int a, long b) { return add(a, 1) * b; }
static void put(int *p, int v) { *p = v; }
static int most(int a, int b) { if (a > b) return a; return b; }
static unsigned char low(int v) { return v; }
static int fills(int n) { int zero = 0; if (n > 3) zero = 7; return zero + n; }
static __attribute__((section(".text.own"))) int own(int a) { return a - 5; }
static __attribute__((noinline)) int stays(int a) { return a ^ 21; }
static int counts(void) { static int n = 41; return ++n; }
/* returns from within loops and conditions, labels, calls, a frame of its own; one in another */
static int once_deep(int n, int *q) { int a[4]; int i; for (i = 0; i < 4; i++) { a[i] = n + i; if (a[i] == 9) return i - 100; } look(a, 4); if (*q > n) goto out; for (;;) { if (a[0]++ > 20) return a[0]; look(a, 1); } out: a[1] += *q; return a[1] * 2; }
static long once_outer(int n) { int b[3]; b[0] = n; b[1] = b[2] = 5; look(b, 3); if (n == 77) return -1; n = once_deep(n, b + 1); look(b, 3); return n * 10L + b[2]; }
static void once_void(int n) { if (!n) return; if (n < 0) { note(-n); return; } note(n); }
static unsigned char once_low(int v) { switch (v & 3) { case 0: return v; case 1: return v + 300; default: break; } return v >> 1; }
static void once_twice(int *p) { look(p, 2); }
int f(int x) { return add(x, 3) * 2; }
int order(int x) { return add(note(x), note(x + 1)); }
long nested(int x) { return both(add(x, 2), 1L << 33); }
void store(int *p, int n) { for (int i = 0; i < n; i++) put(p + i, most(i * i, 10)); }
int narrow(int v) { return low(v) + low(v >> 8); }
int turns(int n) { int s = 0; for (int i = 0; i < n; i++) s = s * 3 + fills(i); return s; }
int kept(int a) { return own(a) + counts() * 100 + stays(a); }
long deep(int n) { int c[2]; long r; c[0] = 1; c[1] = 2; look(c, 2); once_twice(c); once_twice(seen + 2); if (n > 1000) goto out; r = 1 + once_outer(n) * 3; look(c, 2); if (r < 0) goto out; return r + c[1]; out: return -7 - c[0]; }
void voids(int n) { for (int i = -1; i < n; i++) once_void(i); }
int bytes(int v) { int s = 0; for (int i = 0; i < 6; i++) { if (i == 4) continue; s = s * 5 + once_low(v + i); } return s; }
/* a switch in a caller that has labels already, its own and another copy's */
static int once_ways(int v) { switch (v) { case 2: return 20; case 5 ... 7: v++; case 9: return v * 2; default: return -v; } }
static int ways(int v) { switch (v) { case 1: return 7; case 3: return 8; } return 9; }
int again(int n) { int s = 0; for (int i = 0; i < n; i++) { switch (i & 3) { case 1: s += ways(i); break; case 2: s ^= once_ways(i); break; default: s += ways(i + 1) * 3; } } return s; }
