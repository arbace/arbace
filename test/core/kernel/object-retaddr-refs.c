/* The return address (doc/core/SPEC.md §15.36) under C2R_REFS=1 (§15.7.2), whose references would give a pointer and its length two registers
   more than the C's: a function with a wrapper keeps the C's parameters.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-retaddr-refs.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-also: C2R_REFS ra-refs */
extern void note(void *from);

static __attribute__((noinline)) void *sum(const int *p, int n, int *out) {
  int s = 0; for (int i = 0; i < n; i++) s += p[i]; *out = s; return n == 4 ? __builtin_return_address(0) : 0;
}
/* alone in its section, whose ends the harness knows */
__attribute__((section("userpart"))) int user(void) { int a[4] = { 1, 2, 3, 4 }, r = 0; void *p = sum(a, 4, &r); note(p); return r; }
