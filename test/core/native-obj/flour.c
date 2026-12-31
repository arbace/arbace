/* What a guard says of a local, asked in other ways than guards.c asks it: against a bound below 0, the bound on the left, of a copy that is written again later, and in the value
   that is assigned to the local itself. Without the rule the unit is refused, spilt reached. Our own writing: a miller's sacks.
   nobj-no-undef: spilt
   nobj-with: --walk-always
   nobj-mutant: guard-wide */
extern void spilt(void) __attribute__((error("a sack with less than nothing in it")));
extern int weigh(int);
/* the scales: a sack that surely isn't short is weighed, of any other nobody may ask */
#define SCALES(sack, short) ({ if (!__builtin_constant_p(short) || (short)) spilt(); weigh(sack); })
int mill(int sacks, int carts) {
  int flour = 0;
  if (sacks > 3) flour += SCALES(sacks, sacks <= -1);
  if (carts >= 0) flour += 3 * SCALES(carts, carts <= -1L);
  if (sacks > 0 && carts) flour += 5 * SCALES(sacks, 0 > (long)sacks);
  if (sacks >= 7) flour += 9 * SCALES(sacks, -2 == sacks);
  return flour; }
/* the copy is a sack of its own, filled again behind the scales */
int refill(int sacks, int rounds) {
  int flour = 0;
  while (sacks > 0 && rounds--) {
    int open = sacks;
    flour = flour * 3 + SCALES(open, open < 0);
    open = flour & 7;
    flour += open; sacks -= 2; }
  return flour; }
/* what the scales say goes back into the same name */
int sift(int sacks, int rounds) {
  if (sacks > 3) sacks = SCALES(sacks, sacks < 0) - rounds;
  /* and of that nobody knows whether it is short */
  if (__builtin_constant_p(sacks < 0)) sacks = 1000;
  return sacks; }
/* an unsigned count in a name that has a sign: it may be short */
int wrong_scales(unsigned count) { if (count > 0) { int sacks = count; if (sacks < 0) return -weigh(1); return weigh(sacks); } return 0; }
