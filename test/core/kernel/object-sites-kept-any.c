/* An assertion under more questions than c2r answers together (doc/core/SPEC.md §15.55): it is left out only when it is false whatever a call gives, and what `left`
   gives gcc knows once `all` has written it. A call was read before, where that is the running program's: the mutant takes the answer kept from there, and drops the
   assertion without a word, where gcc keeps the call (15.2, -O1 and -O2). (Asked of a local that holds it: of the call itself gcc answers 0 at once.) Arbace's own, EPL-1.0. */
/* c2r-refused: need: an assertion c2r cannot decide */
/* c2r-gcc-refuses: call to 'too_long' declared with attribute error: too long */
/* c2r-mutant: sites-kept-any */
struct queue { int n, m; };
extern struct queue now;
void too_long(void) __attribute__((__error__("too long")));
#define KNOWN(k) (__builtin_constant_p(k) && __builtin_constant_p(k + 1) && __builtin_constant_p(k + 2) && __builtin_constant_p(k + 3))
static inline __attribute__((__always_inline__)) int left(void) { return now.n; }
static inline __attribute__((__always_inline__)) void need(int k) { int l = left(); if (KNOWN(k) && __builtin_constant_p(l)) { if (k > 3) too_long(); } }
void all(void) { need(left()); now.n = 2; need(7); }
