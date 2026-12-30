/* A counter that its loop's own first part declares (doc/core/SPEC.md §15.55): that part runs once, before any turn, so what a turn writes, `j++`, comes round to the condition, and the loop ends.
   c2r counted the declaration as the loop's inside, took j for its first number at each turn, and so what follows the loop for a place nobody comes to: an assertion there was dropped without
   a word, and one over `was`, which a turn hands on to the next. gcc keeps each of these calls (-O1 and -O2). Refused by name. Arbace's own, EPL-1.0. */
/* c2r-refused: behind: an assertion c2r cannot decide */
/* c2r-refused: falling: an assertion c2r cannot decide */
/* c2r-refused: pair: an assertion c2r cannot decide */
/* c2r-refused: moved: an assertion c2r cannot decide */
/* c2r-refused: next: an assertion c2r cannot decide */
/* c2r-printed: at_most_once */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-begun */
void past(void) __attribute__((__error__("past the end")));
int ask(int);
extern int seen;
int behind(int k) { for (int j = 0; j < 3; j++) seen = ask(j); if (__builtin_constant_p(8) && k > 30) past(); return k; }
int falling(int k) { for (int left = 6; left > 0; left--) seen = ask(k); if (!__builtin_constant_p(k)) past(); return k; }
int pair(int k) { for (int i = 0, j = 5; i < j; i++, j--) seen = ask(i); if (__builtin_constant_p(8) && k > 30) past(); return k; }
int moved(int k) { for (int j = 0; j < 3; ) { seen = ask(j); j = j + 2; } if (__builtin_constant_p(8) && k > 30) past(); return k; }
int next(int k) { for (int j = 0, was = 0; j < k; j++) { if (__builtin_constant_p(8) && was) past(); was = 1; } return k; }
int at_most_once(int k) { for (int n = 7; k > 0; k--) { if (__builtin_constant_p(n) && n > 30) past(); seen = n; } return k; }
