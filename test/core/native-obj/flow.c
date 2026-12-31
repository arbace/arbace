/* Our own writing: a local whose value is known at the place it is asked, though not everywhere: a branch that value never takes isn't built. After a loop, a branch or a label
 * that may have written it, it is known no longer. A switch on a parameter with an assertion in an arm: the function stands where it is called from.
 * nobj-no-undef: nowhere gone
 * nobj-mutant: dead-flow:found
 * nobj-mutant: ask-error:found
 */
extern int nowhere(void) __attribute__((error("nobody has it"))); extern void gone(void) __attribute__((error("no"))); int count;
struct s { int f; };
/* a local that holds a known value where it is asked, though not everywhere */
int flows(struct s *p) { int r; r = 0; if (r) return nowhere(); r = p->f; if (r) count++; r &= 0; if (r) return nowhere(); return count; }
/* known at one place, not after a loop's, a branch's or a label's write */
int loops(int n) { int k = 0; if (k) nowhere(); for (int i = 0; i < n; i++) { if (k) count += 10; k = 1; } if (k) count += 100; return count; }
int joins(int n) { int k = 0; if (n > 2) k = 1; if (k) count += 1000; return count; }
int again(int n) { int k = 0; back: if (k) return count + 5; k = 1; if (n) goto back; return k; }
enum level { A, B, C };
static inline __attribute__((always_inline)) int at(enum level l, int n) { switch (l) { case A: return n + 1; case B: return n + 2; default: gone(); } return 0; }
int levels(int n) { return at(A, n) * at(B, n); }
/* what holds at a function's or a loop's end holds not at its beginning */
int stale(int p, int n) { if (p) count += 7; if (n) goto out; p = 0; count++; out: p = 0; return count + p; }
int into(int n) { int k = 0; goto in; while (n-- > 0) { if (k) count += 50; k = 5; if (n & 1) continue; in: k = 0; } return count; }
/* the condition itself: what a part names that isn't evaluated isn't built */
int parts(int *p, int *q) { _Bool x = p != q; x &= 0; if ((x || !count) && !count) return 7; if (x && nowhere() + *p) return 1; if ((x || 0) && !(nowhere() + *q)) return 3; return 2; }
/* a local whose initializer is itself has no known value */
int itself(int n) { int k = k; if (n >= 0) k = n; else k = -n; { int m = m; if (n > 1000) return m; } if (k) return k; return 9; }
