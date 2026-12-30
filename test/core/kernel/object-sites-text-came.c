/* object-sites-text-away.c's other side: the text comes to a call by its own answer of __builtin_constant_p, and what is handed there doesn't keep it from the assertion (doc/core/SPEC.md §15.55). gcc 15.2 knows `k` and never comes to the call of `fits`; the Rust, whose answer of its own local is 0, does, and hands 24 bytes for 8,
   both known: the call of `spills` is come to. So `fits` is left to C by name. Under the mutant what the text hands isn't asked as it is printed, only with 0 to each question, and `short_of` would stop at a trap where gcc gives 6. Written from that idea alone. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-refused: fits: an assertion c2r cannot decide: the call of spills, which the Rust comes to by its own answer of __builtin_constant_p in short_of */
/* c2r-mutant: text-away-printed */
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
typedef unsigned long size;
void spills(void) __attribute__((__error__("more than the tray holds")));
void tray(void *, size);
ALWAYS void fits(size n, size room) { if (KNOWN(n - room) && n > room) spills(); }
int short_of(void) { char b[8]; long k = 6; if (KNOWN(k)) return 6; fits(24, sizeof b); tray(b, 24); return 7; }
int enough(void) { char b[32]; tray(b, 24); return 8; }
