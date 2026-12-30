/* gcc's object of a sibling text (doc/core/SPEC.md §15.55): a64-accepted-other.o is gcc 15.2's of this text but for one bound, `k > 0` where this has `k > 1`, and defines the same functions. What gcc accepted there says nothing of
   this unit: refused, by the sums written beside the object. Under the mutant it is taken, and the call left out on another text's word. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-accepted-other.o */
/* c2r-gcc-made-of: k > 1/k > 0 */
/* c2r-refuses-unit: another text by its sums */
/* c2r-mutant: accepted-sums */
void past(void) __attribute__((__error__("past the end")));
int ask(int);
int counted(int n) { int k = 0; while (ask(k) < n) k++; if (__builtin_constant_p(k) && k > 1) past(); return k; }
