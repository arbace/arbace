/* An assertion that c2r leaves out because it reads that gcc doesn't know a number (doc/core/SPEC.md §15.55): gcc's optimizer may know more than any reading, so without gcc's object each such one is a line of the table, `read`,
   and counted in the unit's last line; nothing is left out without a word. `asked` and `below`'s in `given` are such, and `under`'s, asked of the two that `small` hands it. `never`, whose condition is false whatever it is
   given, and `bounded`, whose call no run comes to, have a line that says so, `dead`. The mutant says none of the first. Arbace's own, EPL-1.0. */
/* c2r-accepted: asked past read - - */
/* c2r-accepted: below past read - - */
/* c2r-accepted: bounded over dead - - */
/* c2r-accepted: never over dead - - */
/* c2r-accepted: under over read - - */
/* c2r-mutant: read-silent */
#define ALWAYS static inline __attribute__((__always_inline__))
void past(void) __attribute__((__error__("past the end")));
void over(void) __attribute__((__error__("over the end")));
int ask(int);
ALWAYS int below(int n) { if (__builtin_constant_p(n) && n > 3) past(); return n; }
ALWAYS int under(int n) { if (__builtin_constant_p(n) && n > 3) over(); return n; }
int asked(void) { int n = ask(1); if (__builtin_constant_p(n) && n > 3) past(); return n; }
int given(int n) { return below(n); }
int small(void) { return under(2); }
int never(int n) { if (__builtin_constant_p(n) && sizeof(n) == 9) over(); return n; }
int bounded(int n) { if (n > 3) return 0; if (__builtin_constant_p(n) && n > 3) over(); return n; }
