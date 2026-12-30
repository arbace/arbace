/* An _Atomic object an expression statement names is loaded (C23 6.2.6.1), as a volatile one is (doc/core/SPEC.md §15.63, §15.77); the load was left
   out without a word at first. Arbace's own, EPL-1.0. */
/* c2r-mutant: atomic-dropped */
/* c2r-one-access: names mov|movl */
/* c2r-one-access: casts mov|movl */
void names(_Atomic int *p) { *p; }
void casts(_Atomic int *p) { (void)*p; }
