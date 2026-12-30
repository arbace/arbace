/* A read through a pointer, or a division, behind the question whether its own number is known (doc/core/SPEC.md §15.55): it could only fault, and the Rust, whose answer may be 0, comes to it by a 1 alone, where gcc comes too. So the condition does nothing by
   the answer that gcc's program doesn't do: all are printed. Where the read stands behind a 0, `reads` of object-sites-acts.c, it counts. gcc 15.2 leaves every call out. Arbace's own, EPL-1.0. */
/* c2r-printed: first both turned part */
/* c2r-mutant: text-dead */
/* c2r-mutant-refused: an assertion c2r cannot decide: the condition of the call of past does something by an answer of __builtin_constant_p */
#define KNOWN(x) __builtin_constant_p(x)
void past(void) __attribute__((__error__("past the end")));
struct cell { int used, left; };
int first(struct cell *c) { if (KNOWN(c->used) && c->used < 8) past(); return c->left; }
int both(struct cell *c) { if (KNOWN(c->used) && KNOWN(c->left) && c->used + c->left < 8) past(); return 1; }
int turned(struct cell *c) { if (!(!KNOWN(c->used) || c->used >= 8)) past(); return c->left; }
int part(int v, int n) { if (KNOWN(n) && v / n > 9) past(); return v; }
