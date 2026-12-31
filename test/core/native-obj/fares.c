/* What is known behind a condition that is decided where it stands: what the arm taken leaves, and so what a block that is an expression gives, and a value that comes of two such;
   and a member of a const object that a function has for itself, the one nobody names too. Without the rules the unit is refused, unpaid reached. Our own writing: a tram's fares.
   nobj-no-undef: unpaid
   nobj-with: --walk-always
   nobj-mutant: part-next
   nobj-mutant: way-label
   nobj-mutant: way-label-seen:found */
extern void unpaid(void) __attribute__((error("a ride without a ticket")));
extern int ring(int);
enum { ZONES = 4, NIGHT = 0 };
int day_ticket(int stops) {
  const int price = ({ int p; if (ZONES > 3) { p = 5; if (NIGHT) p = 50; else p += 0, ring(stops); if (ZONES < 9) p = 6; } else p = 1; p * 2; });
  if (price != 12) unpaid();
  return stops * price; }
/* the least of three, two by two */
int cheapest(int stops) {
  const long least = ({ long day = 90; long other = ({ int zones = ZONES * 7; int flat = 31; flat < zones ? flat : zones; }); day < other ? day : other; });
  if (!__builtin_constant_p(least) || least > 28) unpaid();
  return stops > least ? (int)least : stops; }
struct tariff { int adult, child; struct { unsigned dog; signed char bags[2]; } more; };
int family(int adults, int children) {
  const struct tariff t = { .child = 3, .more = { ~0u, { 1, 2 } } };
  if (t.more.dog < 7) unpaid();
  if (t.adult) unpaid();
  if (t.child > 3) return -1;
  return adults * 5 + children * t.child + t.more.bags[children & 1]; }
/* the arm not taken has a door from below: behind it the fare is what was brought in there */
int through_the_door(int fare) {
  int paid = 2;
  if (NIGHT) { late: paid = fare; }
  if (paid == 2) paid += ring(paid);
  if (fare > 5) { fare = 4; goto late; }
  return paid; }
/* one more condition, decided by nobody, over the arms */
int maybe(int stops) { int p = 1; if (ZONES == 4) { if (stops > 2) p = 3; else ring(p); } if (p == 1) return ring(10); return p; }
