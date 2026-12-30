/* A question in the middle of three conditions, and in the one before the last of `||` (doc/core/SPEC.md §15.55): what stands behind it, a store, hangs on its answer as if it came second. gcc 15.2 knows the number, so it never stores; the Rust, whose answer
   may be 0, would. Both are left to C by name. Under the mutant, which looks at the first condition alone, both are printed. Arbace's own, EPL-1.0. */
/* c2r-refused: middle: an assertion c2r cannot decide: the condition of the call of past does something by an answer of __builtin_constant_p or an object's size */
/* c2r-refused: either: an assertion c2r cannot decide: the condition of the call of past does something by an answer of __builtin_constant_p or an object's size */
/* c2r-mutant: text-arms */
#define KNOWN(x) __builtin_constant_p(x)
void past(void) __attribute__((__error__("past the end")));
int middle(int v) { int n = 3; if (v > 1 && (KNOWN(n) ? 0 : 1) && (v = 7) > 9) past(); return v; }
int either(int v) { int n = 3; if (!(v > 1 || (KNOWN(n) ? 1 : 0) || (v = 7) > 9)) past(); return v; }
