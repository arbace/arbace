/* A number that a loop's own condition gives (doc/core/SPEC.md §15.55): in each turn of `while (p->left == 5)` gcc has 5 for p->left until the body writes it, in the third part of a for too,
   and past `while (p->left != 5)` that nothing leaves. It makes the assertion's call in the first four (15.2, -O1 and -O2); c2r had no number there and dropped it without a word.
   Not once the turn has written it (`after`), nor past a break (`broken`), nor in a do's body, which runs first (`first`).
   These three are refused too: gcc 15.2 has no number there either, but without its object c2r has to show that ("0 only where it is shown"), and does not within a loop, nor past one. `ahead` asks before its loop, of any number that another unit left there: shown, and printed. Arbace's own, EPL-1.0. */
/* c2r-refused: body: an assertion c2r cannot decide */
/* c2r-refused: third: an assertion c2r cannot decide */
/* c2r-refused: past_it: an assertion c2r cannot decide */
/* c2r-refused: local: an assertion c2r cannot decide */
/* c2r-refused: after: an assertion c2r cannot decide */
/* c2r-refused: broken: an assertion c2r cannot decide */
/* c2r-refused: first: an assertion c2r cannot decide */
/* c2r-printed: ahead */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-turns */
struct job { int left; };
int ask(void);
void past(void) __attribute__((__error__("past the end")));
#define ASKS(x) if (__builtin_constant_p(x)) past()
int body(struct job *p, int n) { while (p->left == 5) { ASKS(p->left); p->left = n; } return n; }
int third(struct job *p, int n) { for (; p->left == 5; p->left = n) { ASKS(p->left); } return n; }
int past_it(struct job *p, int n) { while (p->left != 5) n += ask(); ASKS(p->left); return n; }
int local(int n) { while (n == 5) { ASKS(n); n = ask(); } return n; }
int after(struct job *p, int n) { while (p->left == 5) { p->left = ask(); ASKS(p->left); } return n; }
int broken(struct job *p, int n) { while (p->left != 5) { if (ask()) break; } ASKS(p->left); return n; }
int ahead(struct job *p, int n) { ASKS(p->left); while (p->left == 5) p->left = n; return n; }
int first(int n) { do { ASKS(n); n = ask(); } while (n == 5); return n; }
