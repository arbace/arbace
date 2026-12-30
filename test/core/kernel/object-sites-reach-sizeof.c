/* What a `sizeof` holds runs where the size is no constant (doc/core/SPEC.md §15.83): `sizeof (char[(at = wide, n)])` moves the pointer, and the size behind it is the wide object's, 64, as gcc says; `sizeof *(at = wide)` moves nothing, and it is 4. Before 2026-12-28 the reading of what a pointer holds passed over both, and `moved` was 4 too:
   a number that is too small, by which a check of a right copy fails. The mutant reads so again. Written from that idea alone. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-mutant: reach-sizeof */
static char low[4], wide[64];
extern unsigned long put(char *at, unsigned long room);
unsigned long moved(int n) { char *at = low; unsigned long z = sizeof(char[(at = wide, n)]); return put(at, __builtin_object_size(at, 0)) + z; }
unsigned long stays(int n) { char *at = low; unsigned long z = sizeof *(at = wide); return put(at, __builtin_object_size(at, 0)) + z * n; }
