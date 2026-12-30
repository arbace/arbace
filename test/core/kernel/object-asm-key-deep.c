/* K3 (doc/core/SPEC.md §15.34): a function that calls itself with the next address, an asm immediate: a copy for each would have no last. c2r
   refuses it by name. Arbace's own, EPL-1.0. */
/* c2r-refused: a new one at each of 64 levels of calls */
struct key { int on; int hits; };
static struct key keys[8];
static inline void each(struct key *key, int n) {
  asm("incl %c0(%%rip)" : : "i" (&key->hits) : "memory", "cc");
  if (n) each(&key[1], n - 1);
}
void all(int n) { each(keys, n); }
