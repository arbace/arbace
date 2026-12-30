/* Our own writing (khost-1226), a potter's kiln: what a call tells of the function it calls, and a function of its caller.
 * lid and damper do nothing and return a constant: a call of one is that constant, and what stands behind it is no code (the argument's own work stays).
 * fired has the same gas from every call, once as damper's answer; stacked has two heights, and glazed is also called through its address: those are not known.
 * nobj-with: --known-calls
 * nobj-no-undef: lift_lid open_gas
 * nobj-mutant: constant-none
 * nobj-mutant: known-one
 * nobj-mutant: known-held
 * nobj-mutant: known-other
 */
extern void lift_lid(int), open_gas(int);
extern int noted(int);
struct pot { int height, width; };
static __inline__ struct pot *lid(int side) { return 0; }
static __inline__ int damper(void) { return 0; }
static void lifted(int side) { lift_lid(side); }
static int fired(int cone, int gas, int hours) {
  int heat = cone * 11;
  for (int h = 0; h < hours; h++) heat += noted(h);
  if (gas) open_gas(cone);
  return heat + hours * 100;
}
static int stacked(int pots, int tall) { return tall == 1 ? noted(pots) : pots * tall + noted(tall); }
static int glazed(int pots, int coats) { return coats ? noted(pots) + coats : pots; }
int (*const by_hand)(int, int) = glazed;
int firing(int cone) {
  int sum = fired(cone, 0, 4);
  if (lid(noted(cone))) { lifted(cone); sum = 1; }
  return sum + fired(cone + 1, damper(), 4);
}
int shelf(int pots) { return stacked(pots, 1) * 1000 + stacked(pots + 2, 3) + glazed(pots, 0) + glazed(pots * 2, 0); }
