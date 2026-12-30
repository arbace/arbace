/* K3 (doc/core/SPEC.md §15.52, §15.37): a second name for a function the unit defines only inline, which has no symbol: refused by name, as gcc
   refuses the unit ("aliased to external symbol"), so no run and no mutant. Judged by core-kernel c2r-objects-judge. Arbace's own, EPL-1.0. */
/* c2r-refused: the alias second of only_inline, which the unit defines only inline */
inline int only_inline(int a) { return a + 1; }
extern int second(int) __attribute__((alias("only_inline")));
