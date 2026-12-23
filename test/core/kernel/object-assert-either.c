/* Item 226's landing (doc/core/SPEC.md §15.20, K3-D27; the companion of object-assert-min.c): min() of a written signed local and
   an unsigned constant. SIGN(x) is 2 + ({0, 1} && any), so {2, 3}; SIGN(y) is 1; their & is {0, 1}: the assertion's answer
   depends on the member gcc folds (at -O1, with x unknown, gcc's is 0 and it refuses the unit). Refused by name. Arbace's own,
   EPL-1.0. */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-no-undef: signs_differ */
/* c2r-mutant: assert-undecided */
#define SIGN(x) (((__typeof__(x))(-1)) < (__typeof__(x))1 ? (2 + (__builtin_constant_p((long long)(x) >= 0) && ((long long)(x) >= 0))) \
                                                         : (1 + 2 * (sizeof(x) < 4)))
#define MIN(a, b) ({ __auto_type x = (a); __auto_type y = (b); \
  do { extern void signs_differ(void) __attribute__((__error__("signedness"))); \
       if (!(!(!(SIGN(x) & SIGN(y))))) signs_differ(); } while (0); \
  x < y ? x : y; })
int either(int start, int end) {
  int e = start;
  if (end > e) e = end;
  e = MIN(e, 9600u);
  return e;
}
