/* K3 (doc/core/SPEC.md §15.34): a key reached through a pointer, no constant address: gcc's asm takes none ("impossible constraint"), and c2r
   refuses the call by name, it never guesses one. Arbace's own, EPL-1.0. */
/* c2r-refused: its argument 0 an asm immediate, an address no constant here */
#define inline_ static inline __attribute__((__always_inline__))
struct key { int on; int hits; };
inline_ void hit(struct key *key) { asm("incl %c0(%%rip)" : : "i" (&key->hits) : "memory", "cc"); }
static struct key one, two;
struct user { struct key *key; };
void fixed(void) { hit(&one); hit(&two); }
void chosen(struct user *u) { hit(u->key); }
