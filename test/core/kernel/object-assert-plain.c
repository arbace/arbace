/* Item 226's fix round (F7; doc/core/SPEC.md §15.20, K3-D27): an if whose one statement calls a plain function, with no GNU's error
   attribute, is no compile-time assertion. __builtin_constant_p of its never-written local keeps K3-D4 (a)'s 0 and the call stays,
   as gcc -O1 does when the local is no constant to it. The harness defines plain and counts its calls. The mutant
   assert-fold-any-call, which takes any such call for an assertion's, folds the call away (the if and its call gone from the
   text; an if on a constant is printed as its branch, SPEC §15.48). Arbace's own, EPL-1.0. */
/* c2r-text:         plain() */
/* c2r-mutant: assert-fold-any-call */
extern void plain(void);
int plaincall(void) { int k = 5; if (!__builtin_constant_p(k)) plain(); return k; }
