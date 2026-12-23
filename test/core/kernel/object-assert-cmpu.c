/* Item 226's landing, the review of c8b6d83ef (its MEDIUM; the review's rv-sets.c, cmpu): a conversion wraps each member to its
   type. __builtin_constant_p(k) - 2 is {-2, -1}; converted to unsigned for the comparison with 9600u, it is {4294967294,
   4294967295}, never below 9600. So the condition is false for every member, gcc compiles the unit, and c2r folds the
   assertion away. This needs a set of two members. Mutants: assert-set-nowrap (the conversion's wrap dropped: {-2, -1} < 9600,
   true for every member, refused) and assert-set-cap (at most one member: any, refused). Arbace's own, EPL-1.0. */
/* c2r-no-undef: bad */
/* c2r-mutant: assert-set-nowrap */
/* c2r-mutant: assert-set-cap */
#define ASSERT_NOT(c) do { extern void bad(void) __attribute__((__error__("bad"))); if (c) bad(); } while (0)
int cmpu(int a) { int k = 5; k = a; ASSERT_NOT((__builtin_constant_p(k) - 2) < 9600u); return k; }
