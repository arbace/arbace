/* As a64-inlined.c, of an object whose names alone would say too much (doc/core/SPEC.md §15.56): no `other` stands in it, for gcc 15.2 folded it into `first`, whose body is the same, and `three` calls the clone `first.constprop.0` twice, where `checked` is called: with 5 too.
   So a clone of a function with as many parameters stands against the proof, and the answer stays 0; but not against `beside`'s, which gives a pointer and which gcc folds into no such one. `kept` stands in the object and is called by `mixed`, with 3 too: 0. `single`, with one parameter as `kept`, has its own answer. Arbace's own, EPL-1.0. */
/* c2r-flags: -Os */
/* c2r-gcc-object: a64-inlined-folded.o */
/* c2r-text: single(5, true) */
/* c2r-text: other(5, 1) */
/* c2r-text: kept(3) */
/* c2r-text: beside(6, m, true) */
/* c2r-mutant: ck-clone */
/* c2r-mutant: ck-copy */
#define KNOWN(x) __builtin_constant_p(x)
void checked(int);
int ask(int);
#define ROW(n, m) ask(n * 3 + m); ask(n * 5 + m); ask(n * 7 + m); ask(n * 9 + m); ask(n * 11 + m * 3); ask(n * 13 + m); ask(n * 17 + m); ask(n * 19 + m)
static inline int first(int n, int m) { if (!KNOWN(n)) checked(n); ROW(n, m); ROW(m, n); return n + m; }
static inline int other(int n, int m) { if (!KNOWN(n)) checked(n); ROW(n, m); ROW(m, n); return n + m; }
static inline int single(int n) { if (!KNOWN(n)) checked(n); return ask(n); }
int two(int v) { return first(v, 1) + first(v + 1, 1); }
int three(int v) { return other(5, 1) + other(v, 1); }
static inline int kept(int n) { if (!KNOWN(n)) checked(n); ROW(n, 1); ROW(n + 1, 2); return n; }
int mixed(int n) { return kept(3) + kept(n) + kept(n + 1); }
static inline void *beside(int n, int m) { if (!KNOWN(n)) checked(n); return (void *)(long)(ask(n) + m); }
long far(int m) { return (long)beside(6, m); }
int one(void) { return single(5); }
