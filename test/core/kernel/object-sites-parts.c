/* A local set again in a part of the function that need not have run when the other is read (doc/core/SPEC.md §15.55): a loop's body left by a break, and the turns
   of a loop: what stands before it is not what its condition or its body's top reads the next time. (Parts that a second check refuses too are in object-sites-parts-apart.c.) gcc
   keeps every one of these calls (15.2, -O1 and -O2), as the local may still hold what was asked for. Refused by name: two parts whose conditions c2r does not read are two parts. Arbace's own, EPL-1.0. */
/* c2r-refused: left: an assertion c2r cannot decide */
/* c2r-refused: again: an assertion c2r cannot decide */
/* c2r-refused: top: an assertion c2r cannot decide */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-parts */
void past(void) __attribute__((__error__("past the end")));
int ask(int);
int left(int n) { int x = ask(1); while (n--) { x = 5; if (ask(n)) break; } if (!__builtin_constant_p(x)) past(); return x; }
int again(int n) { int x = 5; while (({ if (!__builtin_constant_p(x)) past(); n--; })) x = ask(n); return x; }
int top(int n) { int x = 5; do { if (!__builtin_constant_p(x)) past(); x = ask(n); } while (n--); return x; }
