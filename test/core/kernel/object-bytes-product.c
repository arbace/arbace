/* The bytes of a block whose size is a product, rows by the bytes of each, reckoned so that one too large is found: __builtin_mul_overflow leaves the number in a local (doc/core/SPEC.md §15.83). gcc 15.2 has that number, 72 for a cloth woven here, and __builtin_object_size of a member goes by it, so the threads that are too many for the cloth are turned away.
   c2r had no number for what a builtin leaves through an address, and as the static question of an allocation was never said to be lost, the check went without a word. `measured` has its size from a function that writes it through a pointer: that one c2r does not know, and the row `lost` says so. Of `ordered`'s, a parameter, gcc knows nothing either.
   The assertion `never_so_wide` is come to nowhere, whether the C shim or the Rust hands the member's bytes: the number or none. Judged with object-bytes-product.main.c.
   `measured` is left to C by that same unknown size: gcc 15.2 has no number there either, but without its object c2r has to show that ("0 only where it is shown"), and does not for a size that another function wrote; and since 2026-12-28 `far_too_large` and `ordered`, whose blocks are as large as a number says that a condition might. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-left: far_too_large measured ordered */
/* c2r-flags: -O2 */
/* c2r-text: unsafe fn threaded( */
/* c2r-lost: measured */
/* c2r-rows: lost measured */
/* c2r-mutant: sites-product */
/* c2r-mutant: os-lost-made */
/* c2r-mutant: os-hidden */
#define LOOM static inline __attribute__((__always_inline__))
typedef unsigned long size;
#define WIDEST (~0ul)
struct cloth { int dye; long warp[7]; struct { char name[6]; } hem; };
void *from_roll(int roll, size bytes) __attribute__((__alloc_size__(2)));
extern int rolls[5];
void *woven(size bytes) __attribute__((__alloc_size__(1)));
void never_so_wide(void) __attribute__((__error__("a constant width, and the cloth is narrower")));
void turned_away(size bytes, size room), thread(void *cloth, const void *yarn, size bytes);

/* the bytes that OP reckons of A and B, or more than anybody weaves: OP is asked where the cloth is made, `or_widest` has its answer */
LOOM size or_widest(int torn, size bytes) { if (torn) return WIDEST; return bytes; }
#define CUT(op, a, b) ({ size all_; const int torn_ = op(a, b, &all_); or_widest(torn_, all_); })
LOOM __attribute__((__alloc_size__(1))) void *weave(size bytes) { if (!__builtin_constant_p(bytes)) return woven(bytes); if (bytes < 600) return from_roll(rolls[bytes % 5], bytes); return woven(bytes); }

/* as much is threaded as the cloth takes, and what is left over reported; a width known when the pattern is drawn must fit */
LOOM size threaded(void *cloth, const void *yarn, size bytes) {
  const size room = __builtin_object_size(cloth, 0);
  size threads = bytes;
  if (bytes > room) { if (__builtin_constant_p(bytes)) never_so_wide(); else threads = room; }
  thread(cloth, yarn, threads);
  if (threads < bytes) turned_away(bytes - threads, room);
  return bytes - threads;
}

struct cloth *flag(const char *yarn, size bytes) {
  struct cloth *c = ({ const size bytes_ = CUT(__builtin_mul_overflow, 9, sizeof *c / 9); (struct cloth *)weave(bytes_); });
  if (c && threaded(&c->hem, yarn, sizeof c->hem) + threaded(c->warp, yarn, bytes)) c = 0;
  return c;
}
int plain(const char *yarn, size bytes) { struct cloth *c = woven(sizeof *c); return threaded(c->warp, yarn, bytes); }
int seamed(const char *yarn, size bytes) { struct cloth *c = woven(CUT(__builtin_add_overflow, 16, sizeof *c)); return threaded(c->warp, yarn, bytes); }
int far_too_large(const char *yarn, size bytes) { char *c = woven(CUT(__builtin_mul_overflow, 1ul << 40, 1ul << 24)); return threaded(c, yarn, bytes); }
int ordered(const char *yarn, size bytes, size by_letter) { struct cloth *c = woven(by_letter); return threaded(c->warp, yarn, bytes); }
LOOM void measure(size *into, size cloth) { *into = cloth; }
int measured(const char *yarn, size bytes) { size by_rod; struct cloth *c; measure(&by_rod, sizeof *c); c = woven(by_rod); return threaded(c->warp, yarn, bytes); }
