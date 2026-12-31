/* What an operation holds may run, whichever it is (doc/core/SPEC.md §15.55). The size of an array of variable length writes `n` in `row`, that of a type that a block defines in `kind`, that of a parameter's array `m` in `by`, and that of a pointer's type in a cast `n` in `cast`. `kind` and `by` stay in C, each for its type, and `rows` and `kinds`, since 2026-12-28, for a question of a number that another function had before; what they give is asked where
   the Rust stands. gcc keeps the calls of `tell`, and the program makes them. Before 2026-12-28 no reading of a function's runs saw these writes: n was 1, m what was handed, and the four calls were left out of the Rust's text. Each mutant reads so again, and the harness counts fewer calls: sites-range-held the array's, sites-range-void the cast's, sites-typedef-size the other two.
   Written from that idea alone. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: a type of variable size defined in a block, its sizes evaluated there */
/* c2r-refused: an effect in the array size of parameter in */
/* c2r-printed: row bys cast */
/* c2r-left: rows kind kinds by */
/* c2r-mutant: sites-range-held */
/* c2r-mutant: sites-range-void */
/* c2r-mutant: sites-typedef-size */
#define KNOWN(x) __builtin_constant_p(x)
#define APART static __attribute__((__noinline__))
extern void tell(int) __attribute__((__warning__("more than five")));
extern int use(int *);
APART int row(int m) { int n = 1; int a[(n = m) + 1]; a[0] = m; use(a); return n; }
APART int kind(int m) { int n = 1; typedef int some[(n = m) + 1]; return n; }
APART int by(int m, int in[(m = m + 4)]) { return m; }
int rows(int m) { int n = row(m); if (!KNOWN(m) && n > 5) tell(n); return n; }
int kinds(int m) { int n = kind(m); if (!KNOWN(m) && n > 5) tell(n); return n; }
int bys(int m, int *in) { int n = by(2, in); if (!KNOWN(m) && n > 5) tell(n); return n + m; }
int cast(int m, void *in) { int n = 1; int *q = *(int (*)[(n = m) + 1])in; if (!KNOWN(m) && n > 5) tell(n); return *q + n; }
