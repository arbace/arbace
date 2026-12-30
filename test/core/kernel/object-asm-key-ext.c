/* K3 (doc/core/SPEC.md §15.34): an external function whose parameter is an address an asm immediate holds: a unit may call it with any address, so
   no copy stands for it. c2r refuses it by name, it is never left out in silence. Arbace's own, EPL-1.0. */
/* c2r-refused: an external function, a parameter of which is an address an asm immediate holds */
struct key { int on; int hits; };
static inline __attribute__((__always_inline__)) void hit(struct key *key) { asm("incl %c0(%%rip)" : : "i" (&key->hits) : "memory", "cc"); }
void any(struct key *key) { hit(key); }
