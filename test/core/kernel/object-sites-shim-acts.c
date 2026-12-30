/* As object-sites-shim-bare.c, of an assertion whose call nobody makes in the shim either, but whose own condition does something there (doc/core/SPEC.md §15.55): in the whole unit gcc 15.2 knows `level` and never stores in `v`; in the shim `level` is only declared, for the Rust
   holds it, and `v` would be 7. No function gives it its number, so nothing left to C beside `outer` helps, and the unit is refused by name. Under the mutant it is not. Judged with object-sites-shim-acts.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-refused: outer: its attribute zero_call_used_regs */
/* c2r-also: C2R_LEAVE shim-acts */
#define KNOWN(x) __builtin_constant_p(x)
void past(void) __attribute__((__error__("past the end")));
const int level = 3;
__attribute__((__zero_call_used_regs__("used"))) int outer(int v) { int n = level; if (!KNOWN(n) && (v = 7) > 9) past(); return v + n; }
int inner(int v) { return v * level; }
