/* A member of a local structure that a function of the unit fills by a way c2r does not follow (doc/core/SPEC.md §15.55): from the structure around another member's address (`around`), by a
   structure assigned whole (`whole`), through a pointer that another structure holds (`kept`). gcc sees the 40 in each and makes the call of too_high (15.2, -O1 and -O2). c2r took the
   member for what its own function had stored there, the running program's number, and left the call out without a word. Refused by name. Arbace's own, EPL-1.0. */
/* c2r-refused: around: an assertion c2r cannot decide */
/* c2r-refused: whole: an assertion c2r cannot decide */
/* c2r-refused: kept: an assertion c2r cannot decide */
/* c2r-printed: back all through */
/* c2r-gcc-refuses: call to 'too_high' declared with attribute error: above the brim */
/* c2r-mutant: sites-part-lent */
void too_high(void) __attribute__((__error__("above the brim")));
int poured(int);
struct jug { int id, fill; };
struct shelf { struct jug *first; };
#define LEVEL(n) if (__builtin_constant_p(n) && (n) > 30) too_high()
static void back(int *p) { ((struct jug *) ((char *) p - __builtin_offsetof(struct jug, id)))->fill = 40; }
static void all(struct jug *j) { struct jug k = { 1, 40 }; *j = k; }
static void through(struct shelf *s) { s->first->fill = 40; }
int around(int k) { struct jug j; j.fill = poured(k); back(&j.id); LEVEL(j.fill); return j.fill; }
int whole(int k) { struct jug j; j.fill = poured(k); all(&j); LEVEL(j.fill); return j.fill; }
int kept(int k) { struct jug j; struct shelf s = { &j }; j.fill = poured(k); through(&s); LEVEL(j.fill); return j.fill; }
