/* An array size that does something, further in a type than the array a declarator writes or its pointer leads to: `char (**t)[f ()]`, `char (*const t)[n++]`, a typeof, what a pointer to a function gives, a sizeof's
   (doc/core/SPEC.md §15.25). C evaluates it where it stands (6.7.6.2), c2r printed the declaration and left it out without a word; now such a function stays in C, by name.
   The others are printed: a size in the declarator's own place, one without effect, and those C evaluates nothing of, an _Alignof's, a sizeof's of a constant size.
   Judged with object-vla-under.main.c. Arbace's own, EPL-1.0. */
/* c2r-refused: an effect in an array size within a type */
/* c2r-switch: C2R_LEAVE */
/* c2r-left: twice fixed listed given typed cast bytes turns */
/* c2r-mutant: vla-under */
int say(int);
int twice(int k) { char (**t)[say(k + 1)] = 0; return t == 0; }
int fixed(int k) { int n = 1; char (*const t)[(n = 5, k + 1)] = 0; return n * 10 + (t == 0); }
int listed(int k) { char (*t[2])[say(k + 1)]; t[0] = 0; return t[0] == 0; }
int given(int k) { char (*(*t)(void))[say(k + 1)] = 0; return t == 0; }
int typed(int k) { __typeof__(char (*)[say(k + 1)]) t = 0; return t == 0; }
int cast(int k) { void *w = 0; __typeof__(*(char (*)[say(k + 1)])w) *t = w; return t == 0; }
int bytes(int k) { return sizeof(char (*[k + 1])[say(k + 4)]); }
int turns(int k) { int n = 0; for (__typeof__(char (*)[n++ + 1]) t = 0; n < k;) n++; return n; }
int plain(int k) { char (*t)[say(k + 1)] = 0; char (**u)[k + 1] = 0; return (t == 0) + (u == 0); }
int unasked(int k) { int n = 1; return sizeof(char (*)[n++]) + _Alignof(char (*)[n++]) + n + k; }
