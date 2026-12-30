/* The sign of a float's bits, a NaN's too (doc/core/SPEC.md §15.23, item (d)): read from the float itself. Widened to double first, a negative
   NaN constant's sign was lost where rustc folded the conversion (its -O, opt-level 3), which no run of rust-front's shows: so the text is
   held too. Judged against gcc's object of this file, linked with object-signbit.main.c. Arbace's own, EPL-1.0. */
/* c2r-opt: 3 */
/* c2r-text: c2r_x1.to_bits() >> 31u32 != 0u32 */
/* c2r-text: c2r_x2.to_bits() >> 31u32 != 0u32 */
/* c2r-mutant: signbitf-wide */
int of_constants(void) { return !!__builtin_signbitf(-__builtin_nanf("")) + 2 * !!__builtin_signbit(-__builtin_nanf("")) + 4 * !!__builtin_signbitf(__builtin_nanf("")); }
int of_value(float f) { return !!__builtin_signbitf(f) + 2 * !!__builtin_signbit(f); }
int of_local(void) { float f = -__builtin_nanf(""); return of_value(f) * 10 + of_value(-f); }
