/* A function of GNU's attribute `warning` that this unit defines, called where gcc knows a number by its optimizer alone (doc/core/SPEC.md §15.55): the unit builds,
   gcc says so and calls it, and c2r, whose own answer of __builtin_constant_p is no, would leave the call out without a word. So of such a function c2r takes no no of
   its own: each caller below, and each inline function on the way, is refused by name and left to C, and the bell rings as often as gcc's. Where the question decides
   nothing, or the number is the text's own, the function stays Rust. Judged with object-sites-wary.main.c. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: an assertion c2r cannot decide: the call of ring under a condition that asks __builtin_constant_p */
/* c2r-statics: bells */
/* c2r-left: at_four settled sum low third pair between gap_of by_flag flagged chosen by_choice handed told whispered by_name known_four by_table one_more by_alias */
/* c2r-mutant: sites-wary */
/* c2r-mutant: sites-warned */
/* c2r-mutant: cp-left */
#define ALWAYS static inline __attribute__((__always_inline__))
int rung;
__attribute__((__warning__("the bell rings"), __noinline__)) void ring(int by) { rung = rung * 3 + by; }

ALWAYS int at_four(long n) { if (__builtin_constant_p(n) && n == 4) ring(1); return (int)n + 1; }
/* one more function between */
ALWAYS int settled(long n) { return at_four(n) * 2; }

int sum(int a, int b) { return a + b == 4 ? at_four(a + b) : a; }
int low(int a) { return (a & 7) == 4 ? settled(a & 7) : a; }
int third(const int *p) { return p[2] == 4 ? at_four(p[2]) : p[0]; }
struct pair { int first, rest[2]; };
int pair(const struct pair *p) { return p->rest[1] == 4 ? at_four(p->rest[1]) : p->first; }
int between(int a) { return a > 3 && a < 5 ? at_four(a) : a; }
int gap_of(const short *p) { return at_four((p + 4) - p); }

/* the answer kept in a local, asked by a switch, given by a function, handed to one */
ALWAYS int by_flag(int n) { int sure = 0; if (__builtin_constant_p(n)) sure = n; if (sure > 8) ring(2); return n; }
int flagged(int n) { return n == 9 ? by_flag(n) : 0; }
ALWAYS int chosen(int n) { switch (__builtin_constant_p(n)) { case 1: ring(1); break; default: n++; } return n; }
int by_choice(int n) { return n == 6 ? chosen(n) : 0; }
ALWAYS int tells(int n) { return __builtin_constant_p(n); }
int told(int n) { if (n == 5) { if (tells(n)) ring(2); } return n; }
ALWAYS int handed(int sure, int n) { if (sure) ring(1); return n; }
int whispered(int n) { return n == 3 ? handed(__builtin_constant_p(n), n) : n; }
int by_name(int n) { int (*way)(long) = at_four; return n == 4 ? way(n) : n; }
/* one call with the number itself; a table's; one under another name */
int known_four(void) { return at_four(4); }
static int (*const bells[2])(long) = { 0, at_four };
int by_table(int n) { return n == 4 ? bells[1](n) : n; }
int one_more(int n) { return settled(n) + 1; }
int renamed(int n) __attribute__((__alias__("one_more")));
int by_alias(void) { return renamed(4); }

/* these stay */
ALWAYS int past(int n) { if (__builtin_constant_p(n) && n > 40) ring(1); return n; }
int short_of(void) { return past(4); }
int plainly(int n) { if (n > 40) ring(2); return n; }
int beside(int n, int m) { int k = m; if (__builtin_constant_p(m)) k++; if (n > 40) ring(1); return n + k; }
