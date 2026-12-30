/* A local set again in a part of the function that need not have run when the other is read (doc/core/SPEC.md §15.55): the right side of `n ?: (x = 5)`, a for's
   third part, an operand never evaluated, a block a label enters. (Two checks refuse each of them, so sites-parts alone lets none through; object-sites-parts.c has those it does.) gcc
   keeps every one of these calls (15.2, -O1 and -O2), as the local may still hold what was asked for. Refused by name: two parts whose conditions c2r does not read are two parts. Arbace's own, EPL-1.0. */
/* c2r-refused: answered: an assertion c2r cannot decide */
/* c2r-refused: stepped: an assertion c2r cannot decide */
/* c2r-refused: unrun: an assertion c2r cannot decide */
/* c2r-refused: jumped: an assertion c2r cannot decide */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-drop */
void past(void) __attribute__((__error__("past the end")));
int ask(int);
void note(unsigned long);
int answered(int n) { int x = ask(1); n ?: (x = 5); if (!__builtin_constant_p(x)) past(); return x; }
int stepped(int n) { int x = ask(1); for (int i = 0; i < n; i++, x = 5) { if (!__builtin_constant_p(x)) past(); } return x; }
int unrun(int n) { int x = ask(1); note(__builtin_constant_p((x = 5))); if (!__builtin_constant_p(x)) past(); return x + n; }
int jumped(int n) { int x = 5; if (n & 1) goto in; if (n & 2) { note(1); in: x = ask(2); } if (!__builtin_constant_p(x)) past(); return x; }
