/* Where the call of an assertion is left out and its place is in the text, one trapping instruction stands (doc/core/SPEC.md §15.55): in `whole` and `within` of the unit, whose callers hand them the answer. `least` has a caller whose number gcc 15.2
   counts out of a loop and c2r doesn't: gcc's object says that nobody makes the call, and the text's own condition comes to its place all the same. Nothing hangs on it but the call, so its place is `empty`: a trap would stop a run that
   is right. Each is a line of the unit's table. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-traps.o */
/* c2r-accepted: least past left counted - */
/* c2r-place: whole past trap */
/* c2r-place: within past trap */
/* c2r-place: least past empty */
/* c2r-text: asm!("brk #0x800", options(noreturn)) */
/* c2r-mutant: trap-none */
/* c2r-mutant: trap-call */
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
void past(void) __attribute__((__error__("past the end")));
int ask(int);
ALWAYS int whole(int n) { if (!KNOWN(n)) past(); return ask(n); }
/* the fingers of so many hands, summed by steps where their number is known, and then a number of whole hands */
ALWAYS int within(int n, int top) { int sum = top; if (KNOWN(n)) { for (int i = 1; i < n; i++) sum += i * top; if (n % 5) past(); } else sum -= ask(n); return sum; }
ALWAYS int least(int n) { if (!KNOWN(n)) past(); return ask(n); }
int first(void) { return whole(4); }
int second(int top) { return within(5, top) + within(top, 9); }
int counted(void) { int k = 0; for (int i = 0; i < 3; i++) k++; return least(k); }
