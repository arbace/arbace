/* An always_inline function that is left to C, here for its attribute, and asks __builtin_constant_p of what its caller hands it (doc/core/SPEC.md §15.56).
   gcc inlines it and says 1 of a constant; compiled alone, in the C beside the Rust, it says 0, so an `if` went the other way with nothing said. The
   caller is refused by name, or goes to C with it, and so does whoever hands that caller a constant. Where what is handed over is the running
   program's, the question is never come to, or the callee's answer is its own, the call stays. Judged with object-const-p-left.main.c. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: its attribute zero_call_used_regs */
/* c2r-left: which narrow pointed outer own through a_number a_sum a_place inside a_chain either a_local */
/* c2r-mutant: cp-left */
#define ALWAYS static inline __attribute__((__always_inline__))
#define LEFT __attribute__((__zero_call_used_regs__("used"))) ALWAYS
int plain = 3;

LEFT int which(int n) { return __builtin_constant_p(n) ? 1 : 2; }
LEFT int narrow(long n, int m) { if (m > 3) return __builtin_constant_p(n + 1) ? 3 : 4; return m; }
LEFT int pointed(const int *p) { return __builtin_constant_p(*p) ? 5 : 6; }
ALWAYS int inner(int n) { return __builtin_constant_p(n) ? 7 : 8; }
LEFT int outer(int n) { return inner(n + 1); }
LEFT int own(int n) { return n + 10 * __builtin_constant_p(plain) + 20 * __builtin_constant_p(sizeof n); }
ALWAYS int through(int n) { return which(n); }

int a_number(void) { return which(5); }
int a_sum(void) { return narrow(5, 9); }
int a_place(void) { int five = 5; return pointed(&five); }
int inside(void) { return outer(5); }
int a_chain(void) { return through(5); }
int either(int m) { return which(m ? 3 : 4); }
int a_local(void) { int k = 9; return which(k); }

int running(int m) { return which(m) + 10 * through(m + 1) + 100 * which(plain) + 1000 * narrow(m, 5); }
int not_come_to(void) { return narrow(5, 2); }
int its_own(void) { return own(5); }
int (*volatile way)(int) = which;
int by_pointer(void) { return way(5); }
