/* A member of a local structure that a function of the unit fills with a number gcc knows (doc/core/SPEC.md §15.55), beside object-sites-members.c. gcc sees the 40 and makes the call of
   too_high (15.2, -O1 and -O2) where the member is written through a pointer to it (`into`) or by a cast that takes const away (`forced`), and where of two callers one has it
   so (`both`). Stores that c2r cannot follow are in object-sites-part-lent.c. Refused by name. Arbace's own, EPL-1.0. */
/* c2r-refused: into: an assertion c2r cannot decide */
/* c2r-refused: forced: an assertion c2r cannot decide */
/* c2r-refused: level: an assertion c2r cannot decide */
/* c2r-printed: set strip both */
/* c2r-gcc-refuses: call to 'too_high' declared with attribute error: above the brim */
/* c2r-mutant: sites-drop */
void too_high(void) __attribute__((__error__("above the brim")));
int poured(int);
struct jug { int id, fill; };
#define LEVEL(n) if (__builtin_constant_p(n) && (n) > 30) too_high()
static void set(int *p) { *p = 40; }
static void strip(const int *p) { *(int *) p = 40; }
int into(int k) { struct jug j; j.fill = poured(k); set(&j.fill); LEVEL(j.fill); return j.fill; }
int forced(int k) { struct jug j; j.fill = poured(k); strip(&j.fill); LEVEL(j.fill); return j.fill; }
static int level(const struct jug *j) { LEVEL(j->fill); return j->fill; }
int both(int k) { struct jug a = { .fill = 20 }, b = { .fill = 40 }; return k ? level(&a) : level(&b); }
