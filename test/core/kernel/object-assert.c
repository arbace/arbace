/* K3-S7's road to the boot (doc/core/SPEC.md §15.20, K3-D27, ruled by the user 2026-12-22: "Inside a compile-time assertion's
   condition only, __builtin_constant_p of a never-written local is 1; K3-D4 (a) elsewhere."): a compile-time assertion that holds
   by a local's constant, the fold c2r's default since (the switch C2R_ASSERT_FOLD gone). Judged by core-kernel c2r-objects-judge
   against gcc's object of this file, linked with object-assert.main.c; without the fold the object names a function nothing
   defines. note's local, outside an assertion, is no constant (K3-D4 (a)): its arm left out of the text, where the mutant
   assert-fold-all, the fold applied outside an assertion's condition too, keeps it. Arbace's own, EPL-1.0. */
/* c2r-no-undef: no_mesh */
/* c2r-text: pub extern "C" fn note() */
/* c2r-no-text: (&raw mut kept).write */
/* c2r-mutant: assert-fold-all */
void no_mesh(void) __attribute__((__error__("these wheels do not mesh")));
/* how well a wheel is known: 3 of a number of teeth known to be even, 1 of any other, 5 of a wide one. Two mesh from 4 on, so `driven` has to be known, 48,
   for the unit to build at all, whatever `driver` is */
#define GRADE(wheel) (sizeof(wheel) > 4 ? 5 : 1 + 2 * (__builtin_constant_p(wheel) && (wheel) % 2 == 0))
unsigned ratio(unsigned teeth)
{
	unsigned driver = teeth, driven = 48;
	if (GRADE(driver) + GRADE(driven) < 4) no_mesh();
	return (driver < driven ? driven / driver : 100 + driver / driven) + (__builtin_constant_p(teeth) ? 1000 : 0);
}
/* outside an assertion's condition, K3-D4 (a): a local nothing writes is no constant to the checker (gcc -O1 folds it: the harness
   never calls note, so only the text tells) */
static int kept;
void note(void) { int k = 5; if (__builtin_constant_p(k)) kept = k + 2; }
