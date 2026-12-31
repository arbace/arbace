/* Our own writing: a test that stands behind a write in the same full expression, in a loop's head or step, or behind a jump: what was known before the statement is known there no
 * longer, whatever part of it writes. And two literals are compared as strings, up to the first NUL.
 * nobj-with: --hosted --walk-always
 * nobj-regs: body
 * nobj-mutant: flow-head
 * nobj-mutant: flow-head-seen:found
 * nobj-mutant: flow-type-seen:found
 * nobj-mutant: flow-ends
 * nobj-mutant: compare-whole
 * nobj-mutant: init-again
 * nobj-mutant: least-sign
 * nobj-mutant: way-back
 * nobj-mutant: bits-sign
 * nobj-mutant: written-real
 * nobj-mutant: bits-names
 * nobj-mutant-arm64: flow-head
 * nobj-mutant-arm64: flow-head-seen:found
 * nobj-mutant-arm64: flow-type-seen:found
 * nobj-mutant-arm64: flow-ends
 * nobj-mutant-arm64: compare-whole
 * nobj-mutant-arm64: init-again
 * nobj-mutant-arm64: least-sign
 * nobj-mutant-arm64: way-back
 * nobj-mutant-arm64: bits-sign
 * nobj-mutant-arm64: written-real
 * nobj-mutant-arm64: bits-names
 */
extern int ext (int); extern void put (int *, int); extern int seen;
#ifdef __aarch64__
#define MOVE "mov %w0, %w1"
#define MOVE_JUMP "mov %w0, %w1; cbnz %w1, %l2"
#define JUMP "cbnz %w0, %l1"
#else
#define MOVE "movl %1, %0"
#define MOVE_JUMP "movl %1, %0; testl %1, %1; jne %l2"
#define JUMP "testl %0, %0; jne %l1"
#endif
#define ASK(yes, no) ({ int q; if (k) q = yes; else q = no; q; })
/* the head of a for: an expression, a declaration, a call's argument; the condition; the step, by a continue too */
int head (int n) { int k = 0, r = 0, g = 3; for (k = n; g--; ) { if (k) r += 5; else r += 1; } return r; }
int declared (int n) { int k = 0, r = 0; for (int g = (k = n, 2); g--; ) { if (k) r += 5; else r += 1; } return r; }
int argument (int n) { int k = 0, r = 0; for (put (&seen, k = n); r < 9; ) { if (k) r += 5; else r += 1; } return r; }
int middle (int n) { int k = 0, r = 0; for (int i = 0; i < 3 && ((k = n) || 1); i++) { if (k) r += 5; else r += 1; } if (k) r += 100; return r; }
int step (int n) { int k = 0, r = 0; for (int i = 0; i < 3; i += ASK (1, 2)) { k = 1; r += 10; if (n > i) continue; k = 0; r++; } if (k) r += 100; return r; }
int step_writes (int n) { int k = 0, r = 0; for (int i = 0; i < 3; k = n, i++) { if (k) r += 7; else r += 1; if (n == 3) continue; r += 20; } return r; }
int leaves (int n) { int k = 0, r = 0; for (int i = 0; i < 4; i++) { if (i == n) { k = 1; break; } r++; } if (k) r += 100; return r; }
/* a while's and a do's condition */
int whiles (int n) { int k = 0, r = 0; while (n-- > 0 && ((k = n & 1) || 1)) { if (k) r += 5; else r += 1; } if (k) r += 100; return r; }
int dos (int n) { int k = 0, r = 0; do { if (k) r += 5; else r += 1; if (r > 40) break; } while ((k = n) && r < 20); if (k) r += 100; return r; }
int asks (int n) { int k = 0, r = 0; do { if (r > 40) break; r += 3; } while ((k = n) && ASK (1, 0)); return r; }
int goes_on (int n) { int k = 0, r = 0; do { r += 3; k = 1; if (r < n) continue; k = 0; } while (ASK (1, 0)); return r; }
int guarded (int n, int m) { int r = 0; while (n > 0 && ({ int q; if (m >= 1) q = 1; else q = 0; q; })) { if (m > 0) r += m; r++; if (r > 9) break; } return r; }
/* the condition may be asked first where nothing holds that holds in the body */
int outside (int n, int left) { int r = 0; while (({ if (n >= 1) r += 100; else r += 7; n > 0; })) { if (n >= 1) r++; if (!left--) break; } return r; }
/* a statement expression behind a store in the same condition, chain, index, return, argument, initializer, subscript, operand */
int both (int n) { int k = 0, r = 0; if ((k = n) && ({ if (k) r = 7; else r = 9; 1; })) r++; return r; }
int either (int n) { int k = 1, r = 0; if (!(k = n) || ({ if (k == 1) r = 7; else r = 9; 1; })) r++; if (k) r += 50; return r; }
int chain (int n) { int k = 0, r = 0; if (n > 90) r = 1; else if ((k = n) && ({ if (k) r = 7; else r = 9; 1; })) r++; else if (k) r += 30; return r; }
int index_of (int n) { int k = 0, r = 0; switch (k = n, ({ if (k) r = 7; else r = 9; k; })) { case 0: r++; break; case 3: r += 2; default: if (k) r += 60; } return r; }
int choice (int n) { int k = 0; return (k = n, 1) ? ASK (3, 4) : 5; }
int two (int n) { int k = 0; return ({ k = n; 10; }) && ASK (3, 0) ? 1 : 2; }
int inner (int n) { int k = 0, r = ({ (k = n) || 1 ? ASK (3, 4) : 9; }); return r + (k ? 10 : 20); }
int given (int n) { int k = 0; return (ext (k = n), ASK (3, 4)); }
int declares (int n) { int k = 0, a = (k = n), b = ASK (30, 40); return a + b; }
int place (int n) { int k = 0, t[3] = { 1, 2, 3 }; t[(k = n) && 1] += 10; if (k) return t[1]; return t[0]; }
int sized (int n) { int k = 0; int t[(k = n) + 5]; t[0] = 2; if (k) return sizeof t; return t[0]; }
int typed (int n) { int k = 0; int (*p)[(k = n) + 5] = 0; if (k) return 1; return p ? 3 : 2; }
int machine (int n) { int k = 0, r = 0; __asm__ (MOVE : "=" "r" (k) : "r" (n)); if (k) r = 1; else r = 2; return r; }
int jumps (int n) { int k = 0; __asm__ goto (MOVE_JUMP : "=r" (k) : "r" (n) : "cc" : out); return 5; out: if (k) return 1; return 2; }
/* arms that jump, one decided, one that never runs, and labels in them */
int leaving (int n) { int k = 0; if (n > 1) { k = 1; goto out; } if (1) { k = n; goto out; } k = 9; out: if (k) return k; return 7; }
int entered (int n) { int k = 0, r = 0; if (n) goto in; if (0) { in: k = n; r++; } if (k) r += 10; return r; }
int cases (int n) { int k = 0, r = 0; for (int i = 0; i < 3; i++) switch (n + i) { k = 5; case 0: if (k) r += 10; k = 1; break; case 1 ... 3: if (k) r += 100; k = 0; r++; default: if (k) r += 1000; } return r; }
/* what still is known: nobody comes to the call */
extern void never (void) __attribute__ ((error ("reached")));
int stays (int n) { int k = 0, r = 0; for (r = n; r < 5; r++) if (k) never (); if ((r = n) > 3 && ({ if (k) never (); 1; })) r++; if (k) never (); return r; }
/* literals */
int literals (int n) { int r = 0; if (__builtin_strcmp ("a\0b", "a")) r += 1; if (__builtin_strcmp ("a", "a\0b")) r += 2; if (__builtin_strcmp ("a\0b", "a\0c")) r += 4; if (__builtin_strcmp ("\200", "a") > 0) r += 8; if (__builtin_strcmp ("", "\0a")) r += 16; return r + n; }
/* a copy holds what the other name was when it was made, a const one too; in a loop, a switch, behind a label, in a function laid into its caller */
int copy (int n) { int m = n; n = 5; if (m) return 1; return 2; }
int fixed (int n) { const int m = n; n = 0; if (m) return 1; return 2; }
int sum (int n) { int m = n + 1; { n = -1; if (m) return 1; } return 2; }
int mask (int n) { int a = 1, m = a & n; n = 0; if (m) return 1; n = 1; if (m) return 3; return 2; }
int turn (int n) { int r = 0; for (int i = 0; i < 3; i++) { int m = n; n = 0; if (m) r += 1; else r += 10; } return r; }
int behind (int n) { int a = 0; int m = a; if (n > 100) goto on; seen++; on: a = 1; if (m) return 1; return a + 1; }
int of_a_block (int n) { int m = ({ int q = n; n = 1; q; }); if (m) return 1; return 2; }
int choose (int n) { int m = n; n = 0; switch (m) { case 0: return 1; case 3: return 2; } return 3; }
int under (int n) { int m = n; if (n > 0) { n = 0; if (m >= 1) return 1; return 5; } return m; }
static inline __attribute__ ((always_inline)) int laid (int a) { int m = a; a = 0; if (m) return 11; return 12; }
int lays (int n) { return laid (n) * 100 + laid (5) + laid (0); }
/* what a guard says of an unsigned number is not so of a signed one, nor of a truth; of so many bits a sign may come */
int sign (int n) { unsigned u = n; if (u > 5) { if ((int) u > 0) return 1; return 2; } return 3; }
int minus (int n) { unsigned u = n; if (u > 5) { if ((int) u == -2) return 1; return 2; } return 3; }
int truth (int n) { signed char c = n; if (c > 2) { if ((_Bool) c > 2) return 1; return 2; } return 3; }
int unsigned_guard (int n) { if (n > 0u) { if (n > 0) return 1; return 2; } return 3; }
static inline __attribute__ ((always_inline)) int low (unsigned a) { if ((signed char) a > 255u) return 1; return 2; }
int lows (int n) { return low (n & 0xff); }
static inline __attribute__ ((always_inline)) int byte (unsigned a) { signed char c = a; if (c > 255u) return 1; return 2; }
int bytes (int n) { return byte (n & 0xff); }
/* back to a label before the condition, from an arm of it: by a goto, an asm's, a computed one, a switch's case in a loop of gotos */
int back (int n) { int k = 0, r = 0; again: if (({ if (k) r += 10; else r++; k == 0; })) { k = 1; if (n) goto again; } return r; }
int back_asm (int n) { int k = 0, r = 0; again: if (({ if (k) r += 10; else r++; k == 0; })) { k = 1; __asm__ goto (JUMP : : "r" (n) : "cc" : again); } return r; }
int back_computed (int n) { static void *to[] = { &&out, &&again }; int k = 0, r = 0; again: if (({ if (k) r += 10; else r++; k == 0; })) { k = 1; goto *to[n != 0]; } out: return r; }
int back_case (int n) { int k = 0, r = 0, w = 0; more: switch (w) { k = 7; case 0: if (({ if (k) r += 10; else r++; k == 0; })) { k = 1; w = n == 3; if (n) goto more; } break; case 1: if (k) r += 100; } return r; }
/* the bits a call hands over, a sign made of the topmost: the arm runs, its own assertion holds */
extern void many (void) __attribute__ ((error ("too many")));
#define LAID static inline __attribute__ ((always_inline)) int
LAID eight (unsigned a) { int r = 0; if ((signed char) a > 255u) { r = 1; if (a > 300) many (); } return r; }
LAID eight_else (unsigned a) { int r = 0; if ((signed char) a <= 255u) r = 2; else { r = 1; if (a > 300) many (); } return r; }
LAID sixteen (unsigned a) { int r = 0; short s = a; if (s > 65535u) { r = 1; if (a > 70000) many (); } return r; }
int bits_eight (int n) { return eight (n > 2 ? 200 : 7) * 10 + eight_else (n > 2 ? 200 : 7); }
int bits_sixteen (int n) { return sixteen (n > 2 ? 40000 : 7); }
/* an int is its own real part, a place that is written */
int real_set (int n) { int k = 0, r = 0; __real__ k = n; if (k) r = 1; else r = 2; return r; }
int real_step (int n) { int k = 0; (__real__ k)++; --__real__ k; __real__ (__real__ k) += n; if (k) return 1; return 2; }
int real_asm (int n) { int k = 0; __asm__ (MOVE : "=r" (__real__ k) : "r" (n)); if (k) return 1; return 2; }
int real_asserted (int n) { int k = 0, r = 0; const int no = 0; __real__ k = n; if (k) { r = 1; if (no) many (); } else r = 2; return r; }
/* two locals of one name, one inside the other: the bits of each are its own */
LAID wide_one (int a) { int r = 0; if (a > 255) { r = 1; if (a > 100000) many (); } return r; }
LAID small_one (int a) { int r = 0; if (a < 2) r = 5; else { r = 1; if (a > 100000) many (); } return r; }
int same_name (int n) { int k = 300; int j = k; { int k = 1; if (n) k = j; return wide_one (k) * 10 + small_one (k); } }
int same_name_or (int n) { int k = 300; int j = k; { int k = 1; if (n) k |= j; return wide_one (k); } }
int same_name_choice (int n) { int a = n ? 300 : 1; { int r = a; int a = 0; if (n > 1) a = r; return wide_one (a); } }
int own_name (int n) { int k = 1; if (n) k = k | 300; if (n > 2) k = k ^ 7; return wide_one (k); }
