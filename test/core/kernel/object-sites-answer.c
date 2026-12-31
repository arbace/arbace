/* Whether two numbers that gcc knows run over, as __builtin_add_overflow answers it, is a number it knows (doc/core/SPEC.md §15.55): gcc 15.2 keeps the call and refuses the unit, whatever else c2r may think of
   __builtin_constant_p. c2r reckons the answer too. `run_on` asks of one number the running program has: decided the other way, and printed.
   (Since a 0 has to be shown, "0 only where it is shown", `run_on` is left to C as well: whether a sum runs over is no number that c2r can show open.) Arbace's own, EPL-1.0. */
/* c2r-refused: answer: an assertion that fails for every answer of __builtin_constant_p */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
void past(void) __attribute__((__error__("past the end")));
int answer(int k) { int n, o = __builtin_add_overflow(20, 21, &n); if (__builtin_constant_p(o)) past(); return n + k; }
int run_on(int k) { int n, o = __builtin_add_overflow(20, k, &n); if (__builtin_constant_p(o)) past(); return n + k; }
