/* Item 226's landing, the review of c8b6d83ef (its MEDIUM; the review's rv-sets.c, cmpu): a conversion wraps each member to its
   type. __builtin_constant_p(k) * 240 - 120 is {-120, 120}; converted to unsigned for the comparison with 70u, it is {4294967176,
   120}, never below 70. So the condition is false for every member, gcc compiles the unit, and c2r folds the
   assertion away. This needs a set of two members: all numbers between them (`span`) say nothing. Mutants: assert-set-nowrap (the conversion's
   wrap dropped: -120 < 70, true for one member, refused) and assert-set-cap (at most one member: any, refused). Arbace's own, EPL-1.0. */
/* c2r-no-undef: bad */
/* c2r-mutant: assert-set-nowrap */
/* c2r-mutant: assert-set-cap */
void bad(void) __attribute__((__error__("bad")));
int cmpu(int a) { int k = 5; if (a > 3) k = a; if (__builtin_constant_p(k) * 240 - 120 < 70u) bad(); return k; }
