/* K3 (doc/core/SPEC.md §15.51): an alias that is weak too is `.weak` in the object, so that another unit's strong definition of its name
   replaces it for every use, this unit's own as well. Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked
   with object-weak-alias.main.c, which defines `over` and `limit`. Arbace's own, EPL-1.0. */
/* c2r-mutant: alias-weak */
int base(void) { return 1; }
int over(void) __attribute__((weak, alias("base")));	/* the harness's own wins */
int kept(void) __attribute__((weak, alias("base")));	/* nobody else's */
int firm(void) __attribute__((alias("base")));		/* a strong one, as before */
int twice(void) __attribute__((weak));			/* weak by an earlier declaration */
int twice(void) __attribute__((alias("base")));
int floor_of = 5;
extern int limit __attribute__((weak, alias("floor_of")));	/* an object's: the harness's wins */
int ask(void) { return over() * 1000 + kept() * 100 + firm() * 10 + twice(); }
int ask_limit(void) { return limit; }
/* weak on a declaration that is inline says nothing: this one has no symbol, and is no weak function that lacks one */
__attribute__((weak, always_inline)) inline int inline_gone(int a) { return a + 9; }
int ask_gone(int a) { return inline_gone(a); }
