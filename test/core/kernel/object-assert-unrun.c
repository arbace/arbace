/* An assertion in the operand of a sizeof (doc/core/SPEC.md §15.55): C never evaluates it where the type has a size of its own, so gcc makes no code of it and it is no assertion of the unit's. `quiet` has one in what is
   left of a report that is configured off, `nested` one inside another assertion's condition, `beside` both: each is printed, without a call of `unlike` or `torn`. The mutant takes the unevaluated one for the unit's and leaves the function to C.
   Arbace's own, EPL-1.0. */
/* c2r-no-undef: unlike */
/* c2r-no-undef: torn */
/* c2r-mutant: assert-unrun */
void unlike(void) __attribute__((__error__("two cloths unlike")));
void torn(void) __attribute__((__error__("the cloth is torn")));
/* the seam of two cloths, one of which at least must be known to have a length */
#define LENGTH(x) (__builtin_constant_p((x) > 0) ? (x) > 0 : 0)
#define SEAM(a, b) ({ __auto_type front = (a); __auto_type back = (b); if (LENGTH(front) + LENGTH(back) == 0) unlike(); front * back % 10; })
int quiet(int n) { do { if (0) (void) n; (void) sizeof(SEAM(12, 3) + n); } while (0); return n + 5; }
int nested(int n) { if (SEAM(12, 3) != 6) torn(); return -n; }
int beside(int n) { if (SEAM(4, 7) != 2 * sizeof(SEAM(6, 6) - n)) torn(); return SEAM(8, 2) * n; }
