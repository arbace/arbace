/* Our own writing (khost-1226), a beekeeper's year: what is known of a function's calls holds for its own code, not for its body in a caller.
 * swarm stands in spring's place of the call and stays a call in autumn, whose frame is too large with it: only autumn's calls are left, all with no mite,
 * and spring's mites must come out as they are. comb is called from both, once through swarm: another value from each, so nothing is known of it there.
 * fed answers 0 to autumn's own calls alone; brood hands spring's value on by two steps.
 * nobj-with: --known-calls --place-always
 * nobj-no-undef: burn_hive
 * nobj-mutant: known-placed
 */
extern void weigh(unsigned char *, int);
extern int seen(int);
extern void burn_hive(int);
static int fed(int mites, int hive) { return mites ? seen(hive) : 0; }
static int comb(int mites, int hive) { int wax = hive * 3; for (int i = 0; i < 3; i++) wax += seen(i + mites); return mites > 1 ? wax - 7 : wax; }
static inline __attribute__((__always_inline__)) int swarm(int mites, int hive) {
  unsigned char box[640];
  weigh(box, hive);
  return (mites ? 500 * mites + hive : hive) + box[hive & 31] + comb(mites, hive) + fed(mites, hive);
}
static inline __attribute__((__always_inline__)) int brood(int hive, int mites) { return swarm(mites + 1, hive) - hive; }
static int never(int mites) { return mites; }
int autumn(int hive) {
  unsigned char shed[1600];
  weigh(shed, hive);
  if (never(0)) burn_hive(hive);
  return swarm(0, hive) + shed[5] + swarm(0, hive + 1);
}
int spring(int hive) { return swarm(1, hive); }
int summer(int hive) { return brood(hive, 1); }
