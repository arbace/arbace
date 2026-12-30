/* An answer turned round, and that again, as a macro that says which way is likely does it, with calls between: one comparison and one jump, or one answer. Our own writing: a night watch.
   nobj-with: --regs body --peep all
   nobj-mutant: peep-truth-turned
   nobj-no-line-arm64: cset.*, (eq|ne)$
   nobj-bytes: rounds 330
   nobj-bytes-arm64: rounds 208 */
#define seldom(x) __builtin_expect(!!(x), 0)
#define mostly(x) __builtin_expect(!!(x), 1)
extern _Bool lit(int door), shut(int door); extern long bell(int door);
long rounds(int doors) {
  long heard = 0;
  for (int door = 0; door < doors; door++) {
    if (seldom(!lit(door))) heard += bell(door);
    if (!mostly(!!shut(door))) heard ^= bell(door + 100);
    if (seldom(!(!lit(door + 1)))) heard += 7; }
  return heard; }
long less(long a, long b) { long r = 1; if (seldom(!(a < b))) r = bell(1); if (mostly(!!!((unsigned long) a > (unsigned long) b))) r += bell(2); return r; }
