/* Our own writing (kclean-1227), a post office's prices: an arm behind __builtin_constant_p whose statement asks a constant (a price printed into the code),
 * beside one that counts it. A call that gives no constant never takes the first, so nobody has to give what its statement asks.
 * nobj-mutant: asm-never
 */
#define LAID static inline __attribute__((__always_inline__))
struct parcel { int grams, zone; struct parcel *next; };

LAID int printed(int zone) { int cents; asm("movl %1, %0" : "=r"(cents) : "i"(80 + 35 * zone)); return cents; }
static int counted(int zone) { int cents = 80; while (zone-- > 0) cents += 35; return cents; }

/* the arm of a conditional, in the midst of a sum */
LAID int letter(int grams, int zone) { return grams / 20 + (__builtin_constant_p(zone) ? printed(zone) : counted(zone)); }
/* of an if with an else, which asks more than that */
LAID int express(int zone) {
  int cents = 500;
  if (__builtin_constant_p(zone) && zone > 2) cents += printed(zone);
  else cents += counted(zone);
  return cents;
}
/* of an if alone; the zone comes through a call more */
LAID int insured(int worth, int zone) {
  int cents = counted(zone);
  if (__builtin_constant_p(zone)) cents = printed(zone);
  return cents + worth / 100;
}
LAID int registered(int zone) { return insured(5000, zone) + 210; }

int sack(const struct parcel *p) {
  int sum = 0;
  for (; p; p = p->next) sum = sum * 3 + letter(p->grams, p->zone) + express(p->zone) + registered(p->zone);
  return sum;
}
int overseas(int grams) { return letter(grams, 9) + express(4) + express(1) + registered(7); }
/* the zone of the next letter: asked once, and moved on once */
int next_zone(int *zone) { return letter(400, (*zone)++); }
/* a number written there is a constant: this arm runs, and the other would say something else */
int counter(void) { return __builtin_constant_p(6) ? printed(6) + 1000 : counted(6); }
