/* Calls of `past` that gcc 15.2 never makes, for it knows the number, while the Rust's own __builtin_constant_p of a local is 0 (K3-D4 (a)) and comes to their place (doc/core/SPEC.md §15.55): without the call it would give 12,
   without a word. The judge's 1 (K3-D27) is for the condition of the call's own `if` alone. `straight`, `either`, `chosen` and `broken` have the question before the call, `slow` where it is called: each is left to C by name.
   `own`, where nothing but the call hangs on the question, and `known`, a literal's, are printed. Under the mutant all are. Arbace's own, EPL-1.0. */
/* c2r-refused: straight: an assertion c2r cannot decide: the call of past, which the Rust comes to by its own answer of __builtin_constant_p */
/* c2r-refused: either: an assertion c2r cannot decide: the call of past, which the Rust comes to by its own answer of __builtin_constant_p */
/* c2r-refused: chosen: an assertion c2r cannot decide: the call of past, which the Rust comes to by its own answer of __builtin_constant_p */
/* c2r-refused: broken: an assertion c2r cannot decide: the call of past, which the Rust comes to by its own answer of __builtin_constant_p */
/* c2r-refused: slow: an assertion c2r cannot decide: the call of past, which the Rust comes to by its own answer of __builtin_constant_p in by_way */
/* c2r-printed: by_way own known */
/* c2r-mutant: text-answers */
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
void past(void) __attribute__((__error__("past the end")));
int straight(void) { long k = 3; if (KNOWN(k)) return 11; past(); return 12; }
int either(int n) { long k = 3; if (KNOWN(k)) n = 11; else past(); return n; }
int chosen(int n) { long k = 3; return KNOWN(k) ? 11 : (past(), n); }
int broken(int n) { long k = 3; do { if (KNOWN(k)) { n = 11; break; } past(); } while (0); return n; }
ALWAYS int slow(long n) { if (!KNOWN(n)) past(); return 12; }
int by_way(void) { long k = 3; if (KNOWN(k)) return 11; return slow(k); }
int own(void) { long k = 3; if (!KNOWN(k)) past(); return 11; }
int known(void) { if (KNOWN(3)) return 11; past(); return 12; }
