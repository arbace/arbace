/* K3-S7's road to the boot (doc/core/SPEC.md §15.20, K3-D27, not ruled): a compile-time assertion that holds by a local's constant.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-assert.main.c, raised with the
   switch; without it the judge must refuse the unit, whose object names a function nothing defines.
   Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_ASSERT_FOLD */
/* c2r-no-undef: signs_differ */
/* min()'s check of its operands' signs: an int is an unsigned's match when it is known not to be negative */
#define SIGN(x) (((__typeof__(x))-1 < (__typeof__(x))1) ? 2 + (__builtin_constant_p((long long)(x) >= 0) && (long long)(x) >= 0) : 1)
#define MIN(a, b) ({ __auto_type xx = (a); __auto_type yy = (b); do { \
  __attribute__((__noreturn__)) extern void signs_differ(void) __attribute__((__error__("min: signedness"))); \
  if (!(!!(SIGN(xx) & SIGN(yy)))) signs_differ(); } while (0); xx < yy ? xx : yy; })
unsigned rate(unsigned lo) { return MIN(lo, 9600) + (__builtin_constant_p(lo) ? 1 : 0); }
