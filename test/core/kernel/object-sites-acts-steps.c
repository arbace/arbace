/* A condition of twenty questions, each in the first operand of the next one's `?:` (doc/core/SPEC.md §15.55). The walk that looks for what the condition does by an answer goes over an operation once for the questions before it, and says that it can't tell past a
   bound of its steps: here it is far below, and the function is printed. gcc 15.2 leaves the call out. Under the mutant the bound is eight steps, and the function is left to C by name. A condition that does nothing at all isn't walked, so this one stores first, before any question. Judged with object-sites-acts-steps.main.c. Arbace's own, EPL-1.0. */
/* c2r-printed: steps */
/* c2r-mutant: text-steps */
/* c2r-mutant-refused: is asked by more ways than c2r follows */
#define KNOWN(x) __builtin_constant_p(x)
#define OR(x, k) ((x) ?: KNOWN(v + k))
#define FIVE(x, k) OR(OR(OR(OR(OR(x, k), k + 1), k + 2), k + 3), k + 4)
void past(void) __attribute__((__error__("past the end")));
int last;
int steps(int v) { int n = 3; if ((last = v, !KNOWN(n)) && FIVE(FIVE(FIVE(FIVE(v / 4, 1), 6), 11), 16) > 9) past(); return v; }
