/* A block of a known size put into a structure's member, exchanged with what was there, and written through the member: gcc 15.2 has the block's size where it sees that the read finds that
   store, else the unknown (after a condition, a call, another structure's store). An assertion that every size the function puts there and the unknown answer alike is decided (doc/core/SPEC.md §15.83). A hive gets an empty tray for a full one, whose honey is weighed.
   Judged with object-sites-stored.main.c, against gcc's object; object-sites-stored-*.c are the ones that are refused.
  
   `asked_emptied` is left to C: gcc 15.2 has no number there either, but without its object c2r has to show that ("0 only where it is shown"), and does not for a size read back from a member after a store and a call, asked together with the length. `emptied` and the others are printed. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-left: asked_emptied */
/* c2r-mutant: os-stored */
/* c2r-no-undef: tray_too_small */
#define INTO static inline __attribute__((__always_inline__))
#define COMBS 64
void tray_too_small(void) __attribute__((__error__("more wax than the tray has room for")));
long *tray_of(unsigned long bytes) __attribute__((alloc_size(1), malloc));
void wax(long *tray, const long *with, unsigned long bytes);
void smoke(void);
struct hive { int bees; long *tray, *lid; };

/* (counted in combs) */
INTO void waxed(long *tray, const long *with, unsigned long bytes) { if (__builtin_constant_p(bytes) && bytes / sizeof *tray > __builtin_object_size(tray, 0) / sizeof *tray) tray_too_small(); wax(tray, with, bytes); }
INTO void waxed_asked(long *tray, const long *with, unsigned long bytes) {
  unsigned long room = __builtin_dynamic_object_size(tray, 0);
  if (__builtin_constant_p(bytes - room) && bytes > room) tray_too_small();
  wax(tray, with, bytes);
}
/* one tray in the other's place, by a third pointer */
#define CHANGE_PLACES(a, b) do { __typeof__(b) third = (b); (b) = (a); (a) = third; } while (0)
static long honey_in(const long *tray) { long sum = 0; for (int k = 0; k < COMBS; k++) sum += tray[k] * (k & 3); return sum; }

long emptied(struct hive *h, const long *with) {
  long *tray = tray_of(COMBS * sizeof *tray);
  CHANGE_PLACES(tray, h->tray);
  waxed(h->tray, with, COMBS * sizeof *tray);
  return honey_in(tray);
}
/* (asked by the other builtin, changed under a condition alone) */
long asked_emptied(const long *with, struct hive *h) {
  long *tray = tray_of(COMBS * sizeof *tray);
  if (h->bees > 0) {
    CHANGE_PLACES(h->tray, tray);
    waxed_asked(h->tray, with, COMBS * sizeof *tray);
  }
  return honey_in(tray) - h->bees;
}
long in_summer(struct hive *h, const long *with, int hot) { long *tray = tray_of(512); if (hot) h->tray = tray; waxed(h->tray, with, 504); return h->tray[1]; }
long smoked(struct hive *h, const long *with) { h->tray = tray_of(512); smoke(); waxed(h->tray, with, 512); return h->tray[2]; }
long one_of_two(struct hive *h, const long *with, int hot) { if (hot) h->tray = tray_of(512); else h->tray = tray_of(1000); waxed(h->tray, with, 512); return h->tray[3]; }
