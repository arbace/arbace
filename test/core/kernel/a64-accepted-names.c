/* An object that doesn't define what the unit does (doc/core/SPEC.md §15.55): a64-accepted-names.o is gcc 15.2's of this text with `counted` under the name `tallied`, its sums written as if it were this one's. The unit is refused by the
   name that is missing. Under the mutant it is taken. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-accepted-names.o */
/* c2r-gcc-made-of: int counted/int tallied */
/* c2r-gcc-sums-as-if */
/* c2r-refuses-unit: it defines no counted */
/* c2r-mutant: accepted-names */
void past(void) __attribute__((__error__("past the end")));
int ask(int);
int counted(int n) { int k = 0; while (ask(k) < n) k++; if (__builtin_constant_p(k) && k > 0) past(); return k; }
