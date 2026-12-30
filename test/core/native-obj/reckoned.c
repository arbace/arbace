/* Our own writing (kclean3-1228), a bakery: assertions on what a function reckons in its own variables before it asks: the hours of a week added up a day at a
 * time, longer than the passes' rounds, and the fields of an oven that is const and whose initializer is constant. Their calls are no code. Those that do not
 * hold: refused-reckoned.
 * nobj-with: --place
 * nobj-no-undef: wrong
 * nobj-mutant: frame-kill
 * nobj-mutant: frame-call
 */
extern void wrong(void) __attribute__((error("not in this bakery")));
struct oven { unsigned heat; long lit; struct { unsigned flour; int door; short trays; }; char loaves[]; };
enum { EARLY = 6, LATE = 3, MARKET = 9 };
static void week(void) {
  unsigned long hours = EARLY;
  hours += LATE; hours += EARLY; hours += LATE * 2; hours += MARKET; hours -= 1; hours += LATE; hours += EARLY; hours += MARKET - LATE; hours += 2;
  do { if (hours > 48) wrong(); } while (0);
  if (hours != 46) wrong();
}
static void warm(void) { const struct oven o = { .heat = 230 }; do { if (o.heat <= 180) wrong(); } while (0); }
static void cold(void) { const struct oven o = { .trays = 6, .heat = 20 }; if (o.door || o.trays > 8) wrong(); if (o.flour > 50 || o.heat >= 40) wrong(); }
int opens(int k) { week(); return k * 2; }
int bakes(int k) { warm(); return k - 7; }
int rests(int k) { cold(); return 30 - k; }
/* what is written over, or may be, is asked: by a store beside or across, a call that has the address, an asm, a loop's turn */
void stoke(struct oven *o);
int over(int k) { struct oven o = { .heat = 9 }; o.flour = 4; o.flour = k; *(short *)((char *)&o.heat + 2) = 3; return o.flour * 50 + (int)(o.heat >> 12) + o.door; }
int stoked(int k) { struct oven o = { .heat = 9 }; stoke(&o); return o.heat - o.flour * k; }
int byasm(int k) { struct oven o = { .door = 6 }; __asm__("" : "+m"(o)); o.flour = k; __asm__("" : "=m"(o.door) : : ); return o.flour - o.trays; }
int turns(int k) { struct oven o = { .door = 0 }; int s = 2; stoke(&o); o.door = 3; while (k-- > 0) { s += o.door; o.door = s - 1; } return s * 7 - o.door; }
int narrow(int k) { struct { unsigned short c; signed char a; long l; unsigned char b; } s = { 64000, -7, -2, 251 }; void *volatile p = &s; return s.c * 5 - s.a + (int)s.l * k + s.b * 3 + (p == 0); }
/* a body done once, left early, and one that goes round by a jump of its own */
int once(int k) { struct oven o = { .door = 8 }; do { if (k == 1) break; o.door = 2; if (k == 4) continue; o.flour = 6; } while (0); return o.flour * 20 - o.door; }
int once_more(int k) { struct oven o = { .door = 2 }; do { more: k += o.door; o.door = 5; if (k < 30) goto more; } while (0); return k * 4 - o.door; }
/* an object of the caller's own is somewhere, whoever asks */
extern int knead(void *trough, unsigned long room);
static inline __attribute__((always_inline)) int kneaded(void *const trough, int turns) {
  if (trough == 0) wrong();
  while (turns-- > 1) knead(trough, 24);
  do { if (!trough) wrong(); } while (0);
  return knead(trough, 24);
}
int dough(int k) { long trough[3] = { k }; return kneaded(trough, 2) ? (int)(trough[0] - trough[2] * k) : 0; }
/* what so many slices of five leave of a loaf of 48, in a condition, with an assertion of its own inside */
#define SLICED(slices) ({ unsigned long left_ = 48 - 5 * (slices); short ends_ = 2; do { if (left_ > 40) wrong(); } while (0); left_ > 9 ? left_ - ends_ : 60; })
static inline __attribute__((always_inline)) unsigned long shelf(unsigned long loaf) { do { if (3 * SLICED(7) > 40) wrong(); } while (0); return loaf * 8 + 5; }
unsigned long shelves(unsigned long k) { return shelf(k) - 3; }
