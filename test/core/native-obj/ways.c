/* Our own writing (kclean-1227), a kitchen's measures: a switch over a parameter that each call gives a constant, one of whose ways calls what its declaration makes
 * an error. That way stands in the midst; the others give back, leave the switch, or run on into the next.
 * nobj-mutant: switch-first
 * nobj-no-undef: no_such_measure
 */
#define LAID static inline __attribute__((__always_inline__))
extern void no_such_measure(void) __attribute__((error("a measure this kitchen hasn't")));
enum measure { DROP = -1, SPOON = 3, GLASS = 9, JUG = 40 };
struct pantry { long milk; int washed; short jugs; signed char spilt; };

/* what TIMES measures of milk are; the jug is washed, the drop lost */
LAID long pour(struct pantry *p, long times, enum measure with) {
  long each = 1;
  switch (with) {
  case GLASS: each = 200; break;
  case JUG: p->jugs--; p->washed++; each = 1000; break;
  default: no_such_measure();
  case SPOON: if (times > 60) return -1; each = 15; break;
  case DROP: p->spilt++; return 0;
  }
  p->milk -= each * times;
  return each * times;
}
/* every way gives back, and nothing stands behind the switch */
LAID const char *called(enum measure m) {
  switch (m) { case DROP: return "drop"; case JUG: return "jug"; case GLASS: return "glass"; case SPOON: return "spoon"; default: no_such_measure(); }
}
/* the measure through a call more, and another made of it */
LAID long pour_both(struct pantry *p, enum measure small) { return pour(p, 2, small) * 10 + pour(p, 1, small * 3); }
/* ranges, and ways that run on */
LAID int minutes(int grams, int heat) {
  int m = grams / 25;
  switch (heat) {
  case 230 ... 260: m -= 7;
  case 200: m -= 5;
  case 180 ... 199: return m;
  case 0: m = 0; break;
  case 1 ... 99: no_such_measure();
  }
  return m + 1;
}

long breakfast(struct pantry *p, long guests) {
  long drunk = pour(p, guests, GLASS) + pour(p, 61, SPOON) * 7 + pour(p, 4, SPOON);
  while (p->milk > 2500) drunk += pour(p, 1, JUG);
  return drunk * 100 + pour(p, guests, DROP) + pour_both(p, SPOON);
}
const char *names(int which) { return which == 0 ? called(DROP) : which == 1 ? called(SPOON) : which == 2 ? called(GLASS) : called(JUG); }
int bread(int grams) { return ((minutes(grams, 245) * 100 + minutes(grams, 200)) * 100 + minutes(grams, 180)) * 100 + minutes(grams, 0) * 10 + minutes(grams, 300) % 10; }
