/* One walk of a function's readings stands for a second program's, in which __builtin_constant_p's no is no certain one (arbace.kernel.c2r.sites, `readings`: ONE WALK FOR TWO PROGRAMS), but not past an answer that this one has
   otherwise. In `within` the call of `below` stands under a parameter that `whispered` hands such an answer: c2r's own reading never comes there and hands `below` nothing, the second one does, so the assertion is one that c2r's own reading leaves out and gcc's object of the unit, which names no `past`, as well: counted (doc/core/SPEC.md §15.55).
   `through` asks nothing on the way, and its two calls' readings are the same in both. The mutant takes the first walk for the second's everywhere, and counts `under`'s alone. Arbace's own. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-read-shared.o */
/* c2r-agreed: 2 */
/* c2r-mutant: sites-alike */
#define ALWAYS static inline __attribute__((__always_inline__))
void past(void) __attribute__((__error__("past the end")));
void over(void) __attribute__((__error__("over the end")));
int ask(int);
ALWAYS int below(int n) { if (!__builtin_constant_p(n) && n > 3) past(); return n; }
ALWAYS int within(int sure, int n) { if (sure) return below(n); return n; }
int whispered(void) { int n = ask(1); return within(__builtin_constant_p(n), n); }
ALWAYS int under(int n) { if (__builtin_constant_p(n) && n > 3) over(); return n; }
ALWAYS int through(int n, int m) { return under(n) + m; }
int small(void) { return through(2, ask(2)) + through(ask(3), 1); }
