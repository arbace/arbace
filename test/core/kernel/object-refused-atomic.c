/* What c2r refuses by name of _Atomic objects and the atomic builtins, a line a reason: each stays met (doc/core/SPEC.md §15.63, §15.77). Arbace's own, EPL-1.0. */
/* c2r-refused: of 12 bytes, for which gcc calls libatomic */
/* c2r-refused: of 16 bytes, for which gcc calls libatomic */
/* c2r-refused: an access of an _Atomic object of type pad */
/* c2r-refused: __atomic_load on an object of libatomic's size */
struct three { int a, b, c; };
struct pad { char a; int b; };
_Atomic struct three wide;
_Atomic struct pad holed;
_Atomic __int128 long_one;
struct three reads(void) { return wide; }
void writes(struct pad p) { holed = p; }
void steps(void) { long_one++; }
struct three whole(struct three *p) { struct three r; __atomic_load(p, &r, __ATOMIC_SEQ_CST); return r; }
__int128 sixteen(__int128 *p) { return __atomic_load_n(p, __ATOMIC_SEQ_CST); }
int swaps(__int128 *p, __int128 a, __int128 b) { return __sync_bool_compare_and_swap(p, a, b); }
