/* GNU's __sync_ operations (doc/core/SPEC.md §15.69): each a full barrier, on aarch64 by an instruction after the exchange (`dmb ish`), a failed one too; the lock's two are an
   acquire and a release alone, and __atomic_'s say their order. Tickets drawn at a counter. Judged by its values and, for the barrier, by its text. Arbace's own, EPL-1.0. */
/* c2r-text: core::sync::atomic::fence(core::sync::atomic::Ordering::SeqCst) */
/* c2r-mutant: sync-barrier */
/* c2r-machine: :sync-barrier */
long draw(long *next, long n) { return __sync_fetch_and_add(next, n); }
unsigned short give_back(unsigned short *next, unsigned short n) { return __sync_sub_and_fetch(next, n); }
unsigned int mark(unsigned int *set, unsigned int bits) { __sync_fetch_and_or(set, bits); return __sync_and_and_fetch(set, ~1u); }
unsigned char turned(unsigned char *set, unsigned char bits) { return __sync_nand_and_fetch(set, bits); }
_Bool taken(int *seat, int who) { return __sync_bool_compare_and_swap(seat, 0, who); }
int sitter(int *seat, int old, int who) { return __sync_val_compare_and_swap(seat, old, who); }
_Bool lit(_Bool *lamp) { return __sync_bool_compare_and_swap(lamp, 0, 1); }
_Bool was(_Bool *lamp, _Bool now) { return __sync_val_compare_and_swap(lamp, 1, now); }
char *step(char **at, long by) { return __sync_add_and_fetch(at, by); }
_Bool pointed(char **at, char *from, char *to) { return __sync_bool_compare_and_swap(at, from, to); }
