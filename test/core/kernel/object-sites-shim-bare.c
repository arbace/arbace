/* An assertion that the C shim can't hold, and no other function would help (doc/core/SPEC.md §15.55): gcc 15.2 knows the number of `level`, which is const, in the whole unit, but an external object is the Rust's, and in the shim it is only
   declared: gcc would keep the call of `past` there. `outer` can't go into the Rust for its attribute, so with C2R_LEAVE the unit is refused by name as without it, its reason longer. Under the mutant it is printed, and gcc refuses the shim. Judged with
   object-sites-shim-bare.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-refused: outer: its attribute zero_call_used_regs */
/* c2r-also: C2R_LEAVE shim-asks */
#define KNOWN(x) __builtin_constant_p(x)
void past(void) __attribute__((__error__("past the end")));
const int level = 3;
__attribute__((__zero_call_used_regs__("used"))) int outer(int v) { int n = level; if (!KNOWN(n) || n > 9) past(); return v + n; }
int inner(int v) { return v * level; }
