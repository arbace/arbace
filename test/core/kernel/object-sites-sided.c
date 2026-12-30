/* __builtin_constant_p of an operand that does more than give a value (doc/core/SPEC.md §15.55): gcc answers 0 at once, before it looks at the value, for a statement expression
   that declares, a call before a comma, a call, a volatile read, and for a pointer that is no constant itself; so each assertion here that wants a constant fails (15.2, -O1 and
   -O2). c2r took the value it could follow for known, and dropped the call without a word. Not of `({ 5; })`, nor of an arm that a constant leaves out (`plain`). Arbace's own, EPL-1.0. */
/* c2r-refused: declares: an assertion that fails */
/* c2r-refused: comma: an assertion that fails */
/* c2r-refused: calls: an assertion that fails */
/* c2r-refused: watched: an assertion that fails */
/* c2r-refused: chosen: an assertion that fails */
/* c2r-refused: points: an assertion that fails */
/* c2r-printed: five plain */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-sided */
void past(void) __attribute__((__error__("past the end")));
void note(int);
static inline __attribute__((__always_inline__)) int five(void) { return 5; }
#define WANTS(x) if (!__builtin_constant_p(x)) past()
int declares(int n) { WANTS(({ int y = 5; y; })); return n; }
int comma(int n) { WANTS((note(1), 5)); return n; }
int calls(int n) { WANTS(five()); return n; }
int watched(int n) { volatile int v = 5; WANTS((v, 5)); return n; }
int chosen(int n) { WANTS(1 ? ({ int y = 5; y; }) : 5); return n; }
int points(int n) { int *p = 0; WANTS(p); return n; }
int plain(int n) { WANTS(({ 5; })); WANTS(0 ? ({ int y = 5; y; }) : 5); int x = five(); WANTS(x); return n; }
