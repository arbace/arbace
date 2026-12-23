/* K3-S7's road to the boot (doc/core/SPEC.md §15.20, K3-D27, ruled by the user 2026-12-22: "Inside a compile-time assertion's
   condition only, __builtin_constant_p of a never-written local is 1; K3-D4 (a) elsewhere."): a compile-time assertion that holds
   by a local's constant, the fold c2r's default since (the switch C2R_ASSERT_FOLD gone). Judged by core-kernel c2r-objects-judge
   against gcc's object of this file, linked with object-assert.main.c; without the fold the object names a function nothing
   defines. note's local, outside an assertion, is no constant (K3-D4 (a)): its arm left out of the text, where the mutant
   assert-fold-all, the fold applied outside an assertion's condition too, keeps it. Arbace's own, EPL-1.0. */
/* c2r-no-undef: signs_differ */
/* c2r-text: pub extern "C" fn note() */
/* c2r-no-text: (&raw mut kept).write */
/* c2r-mutant: assert-fold-all */
/* min()'s check of its operands' signs: an int is an unsigned's match when it is known not to be negative */
#define SIGN(x) (((__typeof__(x))-1 < (__typeof__(x))1) ? 2 + (__builtin_constant_p((long long)(x) >= 0) && (long long)(x) >= 0) : 1)
#define MIN(a, b) ({ __auto_type xx = (a); __auto_type yy = (b); do { \
  __attribute__((__noreturn__)) extern void signs_differ(void) __attribute__((__error__("min: signedness"))); \
  if (!(!!(SIGN(xx) & SIGN(yy)))) signs_differ(); } while (0); xx < yy ? xx : yy; })
unsigned rate(unsigned lo) { return MIN(lo, 9600) + (__builtin_constant_p(lo) ? 1 : 0); }
/* outside an assertion's condition, K3-D4 (a): a local nothing writes is no constant to the checker (gcc -O1 folds it: the harness
   never calls note, so only the text tells) */
static int kept;
void note(void) { int k = 5; if (__builtin_constant_p(k)) kept = k + 2; }
