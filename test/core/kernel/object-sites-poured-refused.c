/* What gcc knows of an argument and c2r does not (doc/core/SPEC.md §15.55, LIMITS.md). `pour` shares a jug among cups, what each gets and what is left; their number is not below 0, as `fill` asks before it calls: gcc 15.2 and 16.2 carry that range into a static function, inlined or not, at -O2 and -Os (at -O1 only into one they inline, and refuse this text), so `below` is called nowhere. In `settle`
   a call leaves 3 in the mark on one way and nothing on the other, so no number is known there, and `dry` is called nowhere. Both are refused by name, never printed. Arbace's own, EPL-1.0. */
/* c2r-refused: pour: an assertion that fails for every answer of __builtin_constant_p: the call of below */
/* c2r-refused: settle: an assertion c2r cannot decide: its condition depends on __builtin_constant_p's answer */
/* c2r-printed: fill level */
#define KNOWN(x) __builtin_constant_p(x)
void below(void) __attribute__((__error__("fewer cups than none")));
void dry(void) __attribute__((__error__("the mark is under the floor")));
int asked(void);
static __attribute__((__noinline__)) unsigned long pour(int cups, unsigned long jug) { if (!(KNOWN(cups >= 0) && cups >= 0)) below(); return jug / cups * 100 + jug % cups; }
unsigned long fill(int cups, unsigned long jug) { if (cups > 0) jug = pour(cups, jug); return jug + 1; }
static void level(long *mark) { if (asked()) *mark = 3; }
long settle(long height, long *mark) { level(mark); if (KNOWN(5 > *mark) && 5 > *mark) dry(); return height + *mark; }
