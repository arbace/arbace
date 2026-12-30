/* Six calls, one handed on to the next, each of a function whose answer hangs on the size behind its argument (doc/core/SPEC.md §15.83): a fifth size asked for within others is not known, so either shelf may come of it, and the size is the larger's, 48, as in gcc 15.2, which makes the call at -O1, -O2 and
   -Os. The mutant takes the unknown there for gcc's own answer, has the small shelf of it, and loses the call without a word. Arbace's own, EPL-1.0. */
/* c2r-refused: sixth: an assertion that fails for every answer of __builtin_constant_p */
/* c2r-printed: keep second */
/* c2r-gcc-refuses: call to 'past' declared with attribute error */
/* c2r-mutant: os-round */
#define KNOWN(x) __builtin_constant_p(x)
#define ROOM(p) __builtin_object_size(p, 0)
void past(void) __attribute__((__error__("more than the shelf holds")));
extern char small[16], large[48];
static inline __attribute__((__always_inline__)) char *keep(char *p) { if (ROOM(p) == 48) return large; return small; }
int sixth(int n) { char *p = keep(keep(keep(keep(keep(keep(large)))))); if (KNOWN(ROOM(p) == 48) && ROOM(p) == 48) past(); return n + *p; }
int second(int n) { char *p = keep(keep(large)); if (KNOWN(ROOM(p) == 90) && ROOM(p) == 90) past(); return n + *p; }
