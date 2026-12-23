/* Item 226's landing (main's finding on arch/x86/kernel/e820.c, a function's min(); doc/core/SPEC.md §15.20, K3-D27): the kernel's
   min() on a local written besides its initializer. min()'s check of its operands' signs asks __builtin_constant_p of x, a fresh
   copy of a written local, which no rule decides: the answer is the set {0, 1}. The condition is false for each member (both
   operands unsigned, each SIGN is 1 by its type's test, the __builtin_constant_p arm never taken; for two signed operands
   (2 + u) & (2 + v) is never 0 either), so the assertion holds whatever gcc folds and is folded away. Before, the
   function was refused by name ("the local e written besides its initializer"). object-assert-either.c is one whose answer
   depends on the member, refused by name. Arbace's own, EPL-1.0. */
/* c2r-no-undef: signs_differ */
/* c2r-no-text: signs_differ() */
#define SIGN(x) (((__typeof__(x))(-1)) < (__typeof__(x))1 ? (2 + (__builtin_constant_p((long long)(x) >= 0) && ((long long)(x) >= 0))) \
                                                         : (1 + 2 * (sizeof(x) < 4)))
#define MIN(a, b) ({ __auto_type x = (a); __auto_type y = (b); \
  do { extern void signs_differ(void) __attribute__((__error__("signedness"))); \
       if (!(!(!(SIGN(x) & SIGN(y))))) signs_differ(); } while (0); \
  x < y ? x : y; })
unsigned long long gap_end(unsigned long long start, unsigned long long end) {
  unsigned long long e = start;
  if (end > e) e = end;
  e = MIN(e, 0x100000000ULL);
  return e;
}
