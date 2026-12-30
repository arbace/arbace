/* A function has GNU's attribute error by any declaration of it (doc/core/SPEC.md §15.55): the one that the call sees, the last, may say something else alone. gcc 15.2 keeps
   the call at -O1, -O2 and -Os. Refused by name. Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-gcc-refuses: call to 'spilt' declared with attribute error: over the rim */
/* c2r-mutant: sites-redeclared */
void spilt(void) __attribute__((__error__("over the rim")));
void spilt(void) __attribute__((__noreturn__));
int ask(int);
long later(long n) { long rim = ask(1) ? 3 : 4; if (__builtin_constant_p(rim < 5) && rim < 5) spilt(); return n + rim; }
