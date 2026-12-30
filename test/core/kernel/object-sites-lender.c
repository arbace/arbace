/* The address of a local that goes on by a way of its own (doc/core/SPEC.md §15.55): a builtin gives it back, an array in a structure holds it, a number does, a statement expression ends in its name. What is written through it gcc knows,
   and it keeps each of these calls (-O1 and -O2). c2r had a list of the uses that hand an address on and took every other for harmless, so the local held its first number alone, and the
   assertions were dropped without a word. Refused by name. `asked` compares the address and reads through it, `lined` leaves it to another unit, `between`
   measures from one of its bytes to another: they stay decided. Arbace's own, EPL-1.0. */
/* c2r-refused: returned: an assertion c2r cannot decide */
/* c2r-refused: beside: an assertion c2r cannot decide */
/* c2r-refused: kept: an assertion c2r cannot decide */
/* c2r-refused: listed: an assertion c2r cannot decide */
/* c2r-refused: member: an assertion c2r cannot decide */
/* c2r-refused: named: an assertion c2r cannot decide */
/* c2r-refused: indexed: an assertion c2r cannot decide */
/* c2r-refused: expected: an assertion c2r cannot decide */
/* c2r-refused: measured: an assertion c2r cannot decide */
/* c2r-printed: asked lined between */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-lender */
void past(void) __attribute__((__error__("past the end")));
void tell(const int *);
struct pins { int *at[2]; };
struct row { int id, len; };
int returned(int k) { int n = 5; int *q = __builtin_memset(&n, 0, sizeof n); *q = 41; if (__builtin_constant_p(n) && n > 30) past(); return n + k; }
int beside(int k) { int n = 5; int *q = __builtin_memset(&n, 0, sizeof n); *q = 41; if (__builtin_constant_p(8) && n > 30) past(); return n + k; }
int kept(int k) { int n = 5; struct pins h = { { &n, 0 } }; *h.at[0] = 41; if (__builtin_constant_p(n) && n > 30) past(); return n + k; }
int listed(int k) { int n = 5, o = k; int *t[2] = { &o, &n }; *t[1] = 41; if (__builtin_constant_p(n) && n > 30) past(); return n + o; }
int member(struct row *r) { struct pins h = { { &r->id, &r->len } }; *h.at[1] = 41; if (__builtin_constant_p(r->len) && r->len > 30) past(); return r->id; }
int asked(int *p) { int n = 5; if (p == &n || *(const int *)&n == 6) return 1; if (__builtin_constant_p(n) && n > 30) past(); return *p + n; }
int lined(int k) { int n = 5; if (__builtin_constant_p(n) && n > 30) past(); tell(&n); return n + k; }
int named(int k) { int n = 5; int *q = ({ int *t = &n; t; }); *q = 41; if (__builtin_constant_p(n) && n > 30) past(); return n + k; }
int indexed(int k) { long n = 5; ((int *)&n)[1] = 41; if (__builtin_constant_p(n) && n > 30) past(); return n + k; }
int expected(int k) { int n = 5; int *q = (int *)__builtin_expect((long)&n, 0); *q = 41; if (__builtin_constant_p(n) && n > 30) past(); return n + k; }
int measured(int k) { int n = 5; unsigned long d = (char *)&n - (char *)0; *(int *)d = 41; if (__builtin_constant_p(n) && n > 30) past(); return n + k; }
int between(int k) { long n = 5; long d = ((char *)&n + 4) - (char *)&n; if (__builtin_constant_p(n) && n > 30) past(); return (int)n + (int)d + k; }
