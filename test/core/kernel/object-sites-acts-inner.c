/* An assertion in the condition of another one (doc/core/SPEC.md §15.55). The call of `late` stands behind an answer of __builtin_constant_p, and the condition of `past` around it, but nobody makes it: it is an assertion itself and is judged where it stands,
   so the condition does nothing by the answer. The loop around it has one turn. The function is printed. Arbace's own, EPL-1.0. */
/* c2r-printed: within */
/* c2r-mutant: text-nested */
#define KNOWN(x) __builtin_constant_p(x)
void past(void) __attribute__((__error__("past the end")));
void late(void) __attribute__((__error__("too late")));
int within(int v) { int n = 3; if (({ do { if (!KNOWN(n)) late(); } while (0); n; }) > 9) past(); return v; }
