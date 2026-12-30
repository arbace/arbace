/* An operand that a constant decides after an effect, beside another effect: gcc's order, by arbace.c.reorder (doc/c/SPEC.md §13.3), as ci has it
   (test/c/judge/decided-operand-run.c). Judged with object-order-decided.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: order-model */
extern int s (int k);
extern int g;
int d0 (int a) { return s (1) + (s (2) || 3); }
int d1 (int a) { return s (1) - (s (2) && 0); }
int d2 (int a) { return s (1) + (s (2) || 0 || 3); }
int d3 (int a) { return s (1) + (1 && (s (2) || 3)); }
int d4 (int a) { return s (1) - -(s (2) || 3); }
int d5 (int a) { return s (1) >> (s (2) || 3); }
int d6 (int a) { return s (1) + ((unsigned char) s (2) <= 255); }
int d7 (int a) { return s (1) + ({ s (2) || 3; }); }
int d8 (int a) { return s (1) + ({ s (2); 3; }); }
int d9 (int a) { return s (1) + (s (2) || 3 || s (3)); }
int d10 (int a) { return s (1) + ((s (2) || 3) ? 4 : 5); }
int d11 (int a) { return g - (s (100) || 3); }
int d12 (int a) { return g - ({ s (100); 3; }); }
