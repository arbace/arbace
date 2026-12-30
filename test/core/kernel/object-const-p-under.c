/* As object-const-p-left.c, where a condition around the call says the number (doc/core/SPEC.md §15.56): gcc, which inlines the function, knows it on that path; the function left
   to C for its attribute, compiled alone, does not. The callers are left to C with it, one that only copies the number too, and one further out; where the condition says nothing of
   what is handed over, or the number was written since, the call stays. Judged with object-const-p-under.main.c. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: its attribute zero_call_used_regs */
/* c2r-left: grade copied by_case early passes outward */
/* c2r-mutant: sites-left-under */
#define ALWAYS static inline __attribute__((__always_inline__))
ALWAYS __attribute__((__zero_call_used_regs__("used"))) int grade(long n) { return __builtin_constant_p(n) ? 10 : 20; }
int ask(void);

int copied(int n) { if (n == 4) { long m = n; return grade(m); } return 1; }
int by_case(int n) { switch (n) { case 7: return grade(n); } return 2; }
int early(int n) { if (n != 11) return 3; return grade(n); }
ALWAYS int passes(int n) { return grade(n) + 1; }
int outward(int n) { return n == 6 ? passes(n) : 4; }

int other(int n, int m) { return n == 4 ? grade(m) : 5; }
int written(int n) { if (n == 4) { n = ask(); return grade(n); } return 6; }
int unsaid(int n) { return n != 4 ? grade(n) : 7; }
