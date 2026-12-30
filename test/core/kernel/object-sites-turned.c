/* What a condition on a number's arithmetic says of the number itself (doc/core/SPEC.md §15.55): gcc 15.2 reckons back from the bits of a small number, and from two numbers told equal of
   which one is found later. It knows n to be 9 behind each, keeps the call of `past` and refuses the unit. The Rust's own __builtin_constant_p is 0 there. So each is left to C by its name.
   `apart` says of n only that its low bit is set: nobody knows n, the call is never made. The mutant takes a number for unknown wherever the condition isn't on the number alone. Arbace's own, EPL-1.0. */
/* c2r-refused: low: an assertion */
/* c2r-refused: tied: an assertion */
/* c2r-printed: no_nine two apart */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-runs-turned */
#define ALWAYS static inline __attribute__((__always_inline__))
void past(void) __attribute__((__error__("past the end")));
ALWAYS int no_nine(int n) { if (__builtin_constant_p(n) && n == 9) past(); return n; }
int two(void) { return no_nine(2); }
int low(int n) { if (n >= 0 && n < 16 && (n & 15) == 9) return no_nine(n); return 0; }
int tied(int n, int m) { if (n == m && m == 9) return no_nine(n); return 0; }
int apart(int n) { if (n & 1) return no_nine(n); return 0; }
