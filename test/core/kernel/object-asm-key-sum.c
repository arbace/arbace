/* A static address an asm immediate holds, its place a sum (doc/core/SPEC.md §15.34): an element at an enumerator (`&lamps[SHELF]`, the kernel's table of keys), at a sum of
   constants, and a pointer stepped, up, down and in a chain, beside a second number in the same statement; and an address and a number that go through a local.
   Every place is an element of its own or a byte in one, so a wrong one shows. Arbace's own, EPL-1.0. */
/* c2r-mutant: num-sum */
/* c2r-mutant-refused: an address no constant here */
struct lamp { int lit, hours; };
enum { DOOR, SHELF, DESK, LAMPS = 8 };
struct lamp lamps[LAMPS];
#define inline_ static inline __attribute__((__always_inline__))
inline_ void add(struct lamp *const lamp, const _Bool hours) { asm("addl $1, %c0 + 4 * %c1(%%rip)" : : "i" (lamp), "i" (hours) : "memory", "cc"); }
inline_ void use(struct lamp *lamp) { add(lamp, 1); }
inline_ void more(struct lamp *lamp) { use(lamp); use(lamp + 1); }
inline_ void byte(struct lamp *const lamp, const int at) { char *const place = (char *)lamp + at; asm("addb $1, %c0(%%rip)" : : "i" (place) : "memory", "cc"); }
void shelf(void) { use(&lamps[SHELF]); }
void sums(void) { add(&lamps[SHELF + DESK], 0); more(lamps + 4); add(lamps + 7 - 1, 1); add(1 + lamps, 0); add(&lamps[LAMPS] - 1, 1); }
void bytes(void) { byte(lamps, 1); byte(&lamps[DESK], 6); byte(lamps + 7, 0); }
