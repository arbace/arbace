/* More questions of __builtin_constant_p that a range decides (doc/core/SPEC.md §15.56, "A range as proof"): a ferry, and whether a load is known to be light. Each answer is told by another number. Of a function's own numbers: a byte of a word, the counter of a loop, a number chosen by a switch or by a case of several, one that `+=`, `<<=`,
   `>>=` and `|=` made, a bit-field of a record in memory, what a static function that stays a function of its own gives, a number that a condition fixed (`== 12`). And an always_inline function that one call hands a constant, one a range and one any number.
   0: where the loop turns once too often, and where the condition is one of an `||`.
   Judged with object-const-p-range-own.main.c. Arbace's own. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-gcc-object */
/* c2r-mutant: ck-range */
/* c2r-mutant: ck-range-wide */
typedef unsigned u32;
#define KNOWN(say) (__builtin_constant_p(say) ? 100 : 200)
struct crate { u32 kind : 3, heavy : 5; signed char tilt; };

int byte_of(u32 word) { return KNOWN((unsigned char) word > 255) + KNOWN((unsigned char) word < 255); }
int counted(u32 word) { int n = 0; for (u32 k = 0; k < 12; k++) n += KNOWN(k <= 12) + (word >> k & 1); return n; }
int once_more(u32 word) { int n = 0; for (u32 k = 0; k < 14; k++) n += KNOWN(k <= 12) + (word >> k & 1); return n; }
int chosen(int deck) { u32 load; switch (deck) { case 1: load = 9; break; case 2 ... 5: load = deck * 8; break; default: load = 3; } return KNOWN(load <= 40) + (int) load; }
int made(unsigned char part) { u32 load = part; load >>= 3; load += 2; load <<= 1; load |= 64; return KNOWN(load < 128) + (int) load; }
int field(const struct crate *c) { return KNOWN(c->heavy < 32) + KNOWN(c->tilt < 128) + c->heavy; }
static __attribute__((__noinline__)) u32 weighed(u32 load) { __asm__ volatile("" : : : "memory"); return load % 40; }
int asked_scale(u32 load) { u32 w = weighed(load); return KNOWN(w < 40) + (int) w; }
int fixed(u32 load) { if (load != 12) return -1; return KNOWN(load > 11) + (int) load; }
int either(u32 load, u32 deck) { if (load > 40 || deck > 3) return -1; return KNOWN(load <= 40) + (int) load; }
int neither(u32 load, u32 deck) { if (load > 40 && deck > 3) return -1; return KNOWN(load <= 40) + (int) load; }

static inline __attribute__((__always_inline__)) int aboard(u32 load) { return KNOWN(load <= 40) + (load <= 40); }
int a_bicycle(void) { return aboard(15); }
int a_cart(u32 load) { return aboard(load & 31); }
int a_lorry(u32 load) { return aboard(load); }
