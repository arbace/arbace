/* A call in a `sizeof` whose size is no constant is a call (doc/core/SPEC.md §15.55): `width` measures an array of `need (n)` bytes, so `need` runs there with any number, and gcc keeps its call of `tell`. Before 2026-12-28 the callers of a function were told without that one: every call of `need` handed 1, no run came to `tell`,
   and the Rust's text had it left out. The mutant reads so again: the harness counts none. `still` measures what `need` gives, a constant size: nothing is called there. Written from that idea alone. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-text: tell(n) */
/* c2r-mutant: sites-query-call */
extern void tell(int) __attribute__((__warning__("more than five")));
static __attribute__((__noinline__)) int need(int n) { if (!__builtin_constant_p(n) && n > 5) tell(n); return n; }
unsigned long width(int n) { return need(1) * 100 + sizeof(char[need(n)]); }
unsigned long still(void) { return need(1) * 100 + sizeof(need(9)); }
