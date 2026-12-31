/* What an inline function gives, asked again where the number handed to it has another of its values (doc/core/SPEC.md §15.55): `whole (n)` is n for each value n may
   have, so no value makes the call. The mutant keeps the answer for the first value and gives it for the next. Judged against gcc's object with
   object-sites-kept.main.c.
   `either` is left to C: gcc 15.2 has no number there either, but without its object c2r has to show that ("0 only where it is shown"), and does not for a number that two ways give. `least` and `asked` are printed. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-left: either */
/* c2r-no-undef: apart */
/* c2r-mutant: sites-kept */
typedef unsigned long size;
void apart(void) __attribute__((__error__("not the same")));
int ask(void);
static inline __attribute__((__always_inline__)) size whole(size n) { return n; }
static inline __attribute__((__always_inline__)) void same(size n) { if (__builtin_constant_p(n) && whole(n) != n) apart(); }
int either(int k) { size n = 3; if (k) n = 5; same(n); return (int)n; }
int least(size n) { n = n < 7 ? n : 7; same(n); return (int)n; }
int asked(int k) { size n = 4; if (k) n = ask(); same(n); return (int)n; }
