/* Our own writing (khost-1226), a ticket desk: a function that is always_inline, with calls of its own and called more than once, stands in the place of each of its calls (gcc promises it).
 * There its constants are known, and what they leave out is no code.
 * nobj-with: --place
 * nobj-no-undef: missing
 * nobj-mutant: place-always
 */
extern int missing(int), price(int);
static inline __attribute__((__always_inline__)) int fare(int zones, int age, int coach) {
  int sum = 300;
  if (age < 12) sum -= price(age); else sum += price(zones) * 2;
  switch (coach) { case 1: sum += price(coach + zones); break; case 2: sum *= 2; break; case 5: return sum / 3; default: sum = missing(coach); }
  while (sum > 900) sum -= price(3);
  return sum;
}
int trip(int zones, int age) { return fare(zones, age, 1) + fare(zones + 1, age, 2); }
int family(int zones) { int sum = 0; for (int age = 5; age < 40; age += 15) sum += fare(zones, age, 5); return sum + fare(1, 70, 2); }
