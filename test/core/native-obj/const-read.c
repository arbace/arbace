/* A const object's value read where the unit defines it (khost-1226): an assertion that asks it goes, as gcc -O2 has it; a volatile one is read (so is a weak one, which another
   definition may replace; gcc 15.2 -O2 takes its value from here all the same, so none is in this file).
   nobj-mutant: const-read
   Arbace's own, EPL-1.0. */
static const _Bool conditional = 1;
static const unsigned char small = 300 & 0xff;
extern const int shared;
const int shared = -7;
static const volatile int read_twice = 11;
extern void never(void) __attribute__((error("the flag is not set")));
int guarded(int x) { do { if (!conditional) never(); } while (0); return x + small + shared; }
int volatile_one(void) { return read_twice + read_twice; }
const int *where(void) { return &shared; }
/* one of a function's own: a bakery's day, its tray asked by an assertion, read, and its address given away; the oven's heat is read each time */
extern void crumbs(void) __attribute__((error("a tray smaller than a box")));
const unsigned *bake(unsigned loaves, unsigned *trays) {
  static const unsigned tray = 24;
  static const volatile unsigned heat = 230;
  if (tray < 6) crumbs();
  *trays = (loaves + tray - 1) / tray;
  if (heat < 200) *trays = 0;
  return &tray;
}
