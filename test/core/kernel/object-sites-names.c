/* One place under two names (doc/core/SPEC.md §15.55): a union's other member, a pointer cast to another type or set to the member's address, a structure written whole, memset, what a builtin
   writes through an address, an array of no elements in front of a member. gcc follows the
   bytes, knows the number and keeps each of these calls (-O1 and -O2). c2r asked only for stores to a member of the same name, took the place for the running program's, and dropped the
   assertions without a word. Refused by name. `apart` and `other` write another member, or behind another pointer: they stay decided. (`counted` gives its local a number first: with the builtin's alone c2r has it, §15.83.)
   Decided means here that no constant is found: gcc 15.2 has no number there either, but without its object c2r has to show that ("0 only where it is shown"), and does not for a member read after a store, so `apart` and `other` are left to C as well. `before` asks where nobody has written the member: shown, and printed. Arbace's own, EPL-1.0. */
/* c2r-refused: halves: an assertion c2r cannot decide */
/* c2r-refused: bytes: an assertion c2r cannot decide */
/* c2r-refused: calls: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines behind */
/* c2r-refused: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines given */
/* c2r-refused: recast: an assertion c2r cannot decide */
/* c2r-refused: aimed: an assertion c2r cannot decide */
/* c2r-refused: copied: an assertion c2r cannot decide */
/* c2r-refused: filled: an assertion c2r cannot decide */
/* c2r-refused: shared: an assertion c2r cannot decide */
/* c2r-refused: itself: an assertion c2r cannot decide */
/* c2r-refused: counted: an assertion c2r cannot decide */
/* c2r-refused: marked: an assertion c2r cannot decide */
/* c2r-refused: apart: an assertion c2r cannot decide */
/* c2r-refused: other: an assertion c2r cannot decide */
/* c2r-printed: behind given before */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-names */
#define ALWAYS static inline __attribute__((__always_inline__))
#define SMALL(v) do { if (__builtin_constant_p(v) && (v) > 0) past(); } while (0)
void past(void) __attribute__((__error__("past the end")));
int ask(int);
union word { int all; short half; unsigned char byte[4]; };
struct row { int id, len; union word w; };
extern int shared_count;
int halves(int k) { union word x; x.all = 31; SMALL(x.half); return x.all + k; }
int bytes(struct row *r) { r->w.all = 31; SMALL(r->w.byte[0]); return r->id; }
ALWAYS int behind(union word *x) { SMALL(x->half); return x->all; }
ALWAYS int given(union word x) { SMALL(x.half); return x.all; }
int calls(int k) { union word x; x.all = 31; return behind(&x) + given(x) + k; }
int recast(struct row *r) { *(unsigned *)&r->len = 31; SMALL(r->len); return r->id; }
int aimed(struct row *r) { int *p = &r->len; *p = 31; SMALL(r->len); return r->id; }
int copied(struct row *r) { struct row n = { 1, 31 }; *r = n; SMALL(r->len); return r->id; }
int filled(struct row *r) { __builtin_memset(r, 1, sizeof *r); SMALL(r->len); return r->id; }
int shared(int k) { int *p = &shared_count; *p = 31; SMALL(shared_count); return k; }
int itself(int k) { long both; *(int *)&both = 31; ((int *)&both)[1] = 0; SMALL(both); return k; }
int before(struct row *r) { if (__builtin_constant_p(r->len)) past(); return r->id; }
int apart(struct row *r) { union word *w = &r->w; r->id = 31; w->all = 31; SMALL(r->len); return r->id; }
int other(struct row *r, int *p) { struct row n = { 1, 31 }; p[0] = n.len; __builtin_memset(p + 1, 1, 8); SMALL(r->len); return r->id; }
int counted(int k) { int n = k; __builtin_mul_overflow(6, 7, &n); SMALL(n); return n + k; }
struct tail { int mark[0]; int first; };
int marked(struct tail *t) { t->mark[0] = 31; SMALL(t->first); return t->first; }
