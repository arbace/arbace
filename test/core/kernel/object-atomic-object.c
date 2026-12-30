/* c-volatile-1222 (doc/core/SPEC.md §12.11, §15.77): each access of an _Atomic object is one sequentially consistent operation (C23
   6.2.6.1, 6.5.17.3); it was printed as a plain access at first, then refused by name. The atomic builtins on such an object are the same
   operations. Arbace's own, EPL-1.0. */
/* c2r-mutant: atomic-plain */
/* c2r-text: atomic::AtomicI32 */
/* c2r-text: atomic::AtomicI64 */
/* c2r-text: from_ptr(&raw const turns as *mut i32).load( */
/* c2r-no-text: turns = turns */
_Atomic int turns;
struct S { int k; _Atomic long m; };
int next(void) { return __atomic_fetch_add(&turns, 1, 5); }
int bump(void) { return turns++ + turns; }
long member(struct S *s, long v) { s->m = v; s->m += 2; return s->m + s->k; }
