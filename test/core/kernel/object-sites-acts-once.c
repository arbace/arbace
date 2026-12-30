/* A question that gcc's front end answers 0 at once, because what it asks does something (doc/core/SPEC.md §15.55): a call, an asm statement, a volatile place. The text answers 0 as well, so what stands behind it runs in neither, or in both, and the condition does
   nothing that hangs on the answer: all are printed. gcc 15.2 leaves every call of `past` out. Under the mutant the answer counts as one the two may give otherwise. Arbace's own, EPL-1.0. */
/* c2r-printed: called stated watched */
/* c2r-mutant: text-once */
/* c2r-mutant-refused: an assertion c2r cannot decide: the condition of the call of past does something by an answer of __builtin_constant_p */
#define KNOWN(x) __builtin_constant_p(x)
void past(void) __attribute__((__error__("past the end")));
int ask(int);
extern volatile int port;
int called(int v) { if (KNOWN(ask(v)) ? ask(v) > 9 : 0) past(); return v; }
int stated(int v) { if (KNOWN(({ int q; __asm__("" : "=r"(q) : "0"(v)); q; })) && ask(v) > 9) past(); return v; }
int watched(int v) { if (!(!KNOWN(port) || port < 9)) past(); return v; }
