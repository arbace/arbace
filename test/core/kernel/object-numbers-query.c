/* A call in a `sizeof` whose size is no constant is a call (doc/core/SPEC.md §15.55): `width` measures an array of `need (n)` bytes, so `need` runs there with any number, and gcc keeps its call of `tell`. Before 2026-12-28 the callers of a function were told without that one: every call of `need` handed 1, no run came to `tell`,
   and the Rust's text had it left out. The mutant reads so again: the harness counts none. `still` measures what `need` gives, a constant size: nothing is called there. Without gcc's object a call of a `warning` is left to C where the answer isn't shown to be no: so is `need`, which `width` hands 1 too. `reach` is only ever handed numbers that nobody knows, by `wide` in the `sizeof` and by `near`, which hands none above three: its answer is no at every call, and the Rust makes the call that gcc makes.
   Written from that idea alone. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: an assertion c2r cannot decide: the call of tell under a condition that asks __builtin_constant_p */
/* c2r-left: need */
/* c2r-text: tell(n) */
/* c2r-mutant: sites-query-call */
/* c2r-mutant: warned-shown */
extern void tell(int) __attribute__((__warning__("more than five")));
static __attribute__((__noinline__)) int need(int n) { if (!__builtin_constant_p(n) && n > 5) tell(n); return n; }
unsigned long width(int n) { return need(1) * 100 + sizeof(char[need(n)]); }
static __attribute__((__noinline__)) int reach(int n) { if (!__builtin_constant_p(n) && n > 5) tell(n); return n; }
unsigned long wide(int n) { return sizeof(char[reach(n)]); }
unsigned long near(int n) { return reach(n & 3); }
unsigned long still(void) { return need(1) * 100 + sizeof(need(9)); }
