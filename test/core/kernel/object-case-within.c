/* kernel-random-1226 (doc/core/SPEC.md §15.66): a switch whose cases stand inside a loop of it (Duff's device), itself in another
   switch's arm, a branch or a loop. Arbace's own, EPL-1.0. */
/* c2r-mutant: case-within */
extern void step(int what);
#define UNROLLED(n, turns) switch (n) { case 0: do { step(0); case 3: step(3); case 2: step(2); case 1: ; } while (--turns > 0); }
int in_arm(int n) {
  int turns = 2;
  switch (n) {
  case 5: step(50); break;
  default: UNROLLED(n & 3, turns)
  }
  return turns;
}
int in_branch(int n) {
  int turns = 2;
  if (n > 1) { UNROLLED(n & 3, turns) step(9); }
  return turns;
}
int in_loop(int n) {
  int i, sum = 0;
  for (i = 0; i < 3; i++) {
    int turns = 2;
    if (i == n) continue;
    UNROLLED((n + i) & 3, turns)
    sum += turns + i;
    if (sum > 3) break;
  }
  return sum;
}
