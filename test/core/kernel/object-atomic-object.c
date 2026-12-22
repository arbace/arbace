/* c-volatile-1222 (doc/core/SPEC.md §12.11): each access of an _Atomic object is one sequentially consistent operation (C23
   6.2.6.1, 6.5.17.3), which c2r does not print yet: it refuses the unit by name, where it printed a plain access before; the
   object's address and the atomic builtins on it are no such access (next, the unit's own). */
/* c2r-refused: an access of an _Atomic object */
/* c2r-mutant: atomic-plain */
/* c2r-text: atomic::AtomicI32 */
/* c2r-text: .load(core::sync::atomic */
_Atomic int turns;
struct S { int k; _Atomic long m; };
int next(void) { return __atomic_fetch_add(&turns, 1, 5); }
int bump(void) { return turns++ + turns; }
long member(struct S *s, long v) { s->m = v; s->m += 2; return s->m + s->k; }
