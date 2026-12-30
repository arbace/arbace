/* An assertion over all that is left of an object (type 0) behind an address that a function gives back (doc/core/SPEC.md §15.56, §15.83): 24 bytes where gcc inlines that function, unknown where
   not. Both are asked, and as they decide otherwise the assertion is refused by name; `within`, which holds for either, is dropped. gcc 15.2 keeps the call at -O1 and -O2.
   The mutant takes it for the unknown. Arbace's own, EPL-1.0. */
/* c2r-refused: spill: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines beyond */
/* c2r-printed: beyond within same fill */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: os-sure */
typedef unsigned long size;
void past(void) __attribute__((__error__("past the end")));
void met(void *);
struct label { long id; char text[20]; int end; };
#define ASKS(name) static inline __attribute__((__always_inline__)) void name(const char *p, size n) { if (__builtin_constant_p(n) && n > __builtin_object_size(p, 0)) past(); }
ASKS(beyond) ASKS(within)
static inline struct label *same(struct label *l) { return l; }
int spill(void) { struct label k; met(&k); beyond(same(&k)->text, 30); return k.text[0]; }
int fill(void) { struct label k; met(&k); within(same(&k)->text, 24); return k.text[0]; }
